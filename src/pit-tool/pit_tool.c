// SPDX-License-Identifier: Apache-2.0
//
// pit-tool: PIT/GPT layout planner and rewriter for Samsung Exynos7870 devices.
//
// Built as a static arm64 binary for use inside recovery (TWRP / LineageOS
// recovery) by the PIT-aware universal7870 repartitioner, and also buildable
// for the host for testing (image files are supported alongside block devices).
//
// Modes of operation:
//   info       Print parsed PIT entries.
//   gpt-info   Print parsed GPT partitions.
//   probe      Inspect disk GPT + PIT and write a property file + summary.
//   plan       Compute and print a repartition plan without writing anything.
//   apply      Compute plan, back up old PIT/GPT, write new GPT (+ PIT).
//   scan-aroma Emit Aroma script selecting a .pit file from storage.
//
// The default ("preset") plan treats the PIT as the authoritative device
// layout: raw (pre-GPT) entries and GPT partitions before SYSTEM are kept in
// place; the partitions from SYSTEM onwards are reflowed (SYSTEM, VENDOR,
// CACHE, ODM/OMR, CARRIER, CP_DEBUG, NAD_FW, NAD_REFER, metadata, MISC,
// USERDATA), HIDDEN is dropped, and a matching new PIT is generated with GPT
// partition numbers equal to the PIT identifiers.
//
// The "pit" plan applies an exact PIT file layout to the GPT.

#define _GNU_SOURCE
#define _FILE_OFFSET_BITS 64

#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#ifdef __linux__
#include <linux/fs.h>
#endif

#define SECTOR_SIZE          512ull
#define PIT_MAGIC            0x12349876u
#define PIT_HEADER_SIZE      28u
#define PIT_ENTRY_SIZE       132u
#define PIT_AREA_LBA         34ull
#define PIT_AREA_SECTORS     16ull
#define PIT_AREA_BYTES       (PIT_AREA_SECTORS * SECTOR_SIZE)

#define GPT_SIGNATURE        "EFI PART"
#define GPT_REVISION         0x00010000u
#define GPT_HEADER_SIZE      92u
#define GPT_NUM_ENTRIES      128u
#define GPT_ENTRY_SIZE       128u
#define GPT_ENTRY_SECTORS    32ull
#define GPT_ALIGN            1024ull
#define FIRST_PART_LBA       8192ull
#define GPT_RESERVED_SECTORS 34ull

#define MIN_USERDATA_SECTORS (128ull * 2048ull)  // 128 MiB

static const uint8_t BASIC_DATA_GUID[16] = {
    0xa2, 0xa0, 0xd0, 0xeb, 0xe5, 0xb9, 0x33, 0x44,
    0x87, 0xc0, 0x68, 0xb6, 0xb7, 0x26, 0x99, 0xc7,
};

// ---------------------------------------------------------------------------
// Small utilities
// ---------------------------------------------------------------------------

static void err_set(char *err, size_t errlen, const char *fmt, ...) {
    if (err == NULL || errlen == 0) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(err, errlen, fmt, ap);
    va_end(ap);
}

static uint32_t rd32le(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint64_t rd64le(const uint8_t *p) {
    return (uint64_t)rd32le(p) | ((uint64_t)rd32le(p + 4) << 32);
}

static void wr32le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xff);
    p[1] = (uint8_t)((v >> 8) & 0xff);
    p[2] = (uint8_t)((v >> 16) & 0xff);
    p[3] = (uint8_t)((v >> 24) & 0xff);
}

static void wr64le(uint8_t *p, uint64_t v) {
    wr32le(p, (uint32_t)(v & 0xffffffffu));
    wr32le(p + 4, (uint32_t)(v >> 32));
}

static uint64_t align_up(uint64_t v, uint64_t a) {
    uint64_t rem = v % a;
    if (rem == 0) return v;
    return v + (a - rem);
}

static uint32_t crc32_buf(const void *data, size_t len) {
    static uint32_t table[256];
    static int init = 0;
    if (!init) {
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++)
                c = (c & 1) ? (0xedb88320u ^ (c >> 1)) : (c >> 1);
            table[i] = c;
        }
        init = 1;
    }
    const uint8_t *p = (const uint8_t *)data;
    uint32_t crc = 0xffffffffu;
    for (size_t i = 0; i < len; i++)
        crc = table[(crc ^ p[i]) & 0xff] ^ (crc >> 8);
    return crc ^ 0xffffffffu;
}

static void guid_random(uint8_t *g) {
    int fd = open("/dev/urandom", O_RDONLY | O_CLOEXEC);
    if (fd >= 0) {
        ssize_t r = read(fd, g, 16);
        close(fd);
        if (r == 16) {
            g[7] = (uint8_t)((g[7] & 0x0f) | 0x40);  // version 4
            g[8] = (uint8_t)((g[8] & 0x3f) | 0x80);  // RFC 4122 variant
            return;
        }
    }
    // Fallback PRNG (should never be needed on Linux).
    static uint32_t seed = 0x12345678u;
    for (int i = 0; i < 16; i++) {
        seed = seed * 1103515245u + 12345u;
        g[i] = (uint8_t)(seed >> 16);
    }
    g[7] = (uint8_t)((g[7] & 0x0f) | 0x40);
    g[8] = (uint8_t)((g[8] & 0x3f) | 0x80);
}

static void guid_to_str(const uint8_t *g, char *out, size_t outsz) {
    snprintf(out, outsz,
             "%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
             rd32le(g), (unsigned)(g[4] | (g[5] << 8)),
             (unsigned)(g[6] | (g[7] << 8)),
             g[8], g[9], g[10], g[11], g[12], g[13], g[14], g[15]);
}

static void fmt_size(uint64_t sectors, char *out, size_t outsz) {
    uint64_t bytes = sectors * SECTOR_SIZE;
    if (bytes % (1024ull * 1024ull) == 0)
        snprintf(out, outsz, "%llu MiB", (unsigned long long)(bytes / (1024ull * 1024ull)));
    else if (bytes >= 1024ull * 1024ull)
        snprintf(out, outsz, "%.1f MiB", (double)bytes / (1024.0 * 1024.0));
    else if (bytes >= 1024ull)
        snprintf(out, outsz, "%llu KiB", (unsigned long long)(bytes / 1024ull));
    else
        snprintf(out, outsz, "%llu B", (unsigned long long)bytes);
}

// Make a string safe to show inside Aroma markup / property values.
static void safe_display(const char *in, char *out, size_t outsz) {
    if (outsz == 0) return;
    size_t j = 0;
    for (const unsigned char *p = (const unsigned char *)(in ? in : ""); *p && j + 1 < outsz; p++) {
        unsigned char c = *p;
        if (c == '<') c = '(';
        else if (c == '>') c = ')';
        else if (c < 0x20) c = ' ';
        out[j++] = (char)c;
    }
    out[j] = '\0';
}

static int mkdir_p(const char *path) {
    char tmp[512];
    size_t len = strlen(path);
    if (len == 0 || len >= sizeof(tmp)) return -1;
    memcpy(tmp, path, len + 1);
    while (len > 1 && tmp[len - 1] == '/') tmp[--len] = '\0';
    for (char *p = tmp + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            if (mkdir(tmp, 0755) != 0 && errno != EEXIST) return -1;
            *p = '/';
        }
    }
    if (mkdir(tmp, 0755) != 0 && errno != EEXIST) return -1;
    return 0;
}

static int write_file_all(const char *path, const void *data, size_t len) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
    if (fd < 0) return -1;
    const uint8_t *p = (const uint8_t *)data;
    size_t done = 0;
    while (done < len) {
        ssize_t w = write(fd, p + done, len - done);
        if (w < 0) {
            if (errno == EINTR) continue;
            int e = errno;
            close(fd);
            errno = e;
            return -1;
        }
        done += (size_t)w;
    }
    if (close(fd) != 0) return -1;
    return 0;
}

// Result file for the EDM updater: simple key=value lines.
static void write_result_file(const char *path, int ok, const char *err) {
    if (path == NULL) return;
    char buf[768];
    int n;
    if (ok) {
        n = snprintf(buf, sizeof(buf), "status=ok\n");
    } else {
        char msg[512];
        safe_display(err && err[0] ? err : "unknown error", msg, sizeof(msg));
        n = snprintf(buf, sizeof(buf), "status=fail\nerror=%s\n", msg);
    }
    if (n < 0) return;
    if ((size_t)n >= sizeof(buf)) n = (int)sizeof(buf) - 1;
    (void)write_file_all(path, buf, (size_t)n);
}

// ---------------------------------------------------------------------------
// Disk access
// ---------------------------------------------------------------------------

typedef struct {
    int fd;
    int is_blk;
    uint64_t bytes;
    uint64_t sectors;
} Disk;

static int disk_open(const char *path, int rw, Disk *d, char *err, size_t errlen) {
    memset(d, 0, sizeof(*d));
    d->fd = -1;
    int flags = (rw ? O_RDWR : O_RDONLY) | O_CLOEXEC;
    int fd = open(path, flags);
    if (fd < 0) {
        err_set(err, errlen, "cannot open %s: %s", path, strerror(errno));
        return -1;
    }
    struct stat st;
    if (fstat(fd, &st) != 0) {
        err_set(err, errlen, "cannot stat %s: %s", path, strerror(errno));
        close(fd);
        return -1;
    }
    uint64_t bytes = 0;
    if (S_ISBLK(st.st_mode)) {
        d->is_blk = 1;
#ifdef BLKGETSIZE64
        if (ioctl(fd, BLKGETSIZE64, &bytes) != 0) {
            err_set(err, errlen, "BLKGETSIZE64 on %s failed: %s", path, strerror(errno));
            close(fd);
            return -1;
        }
#else
        err_set(err, errlen, "block device ioctls unavailable");
        close(fd);
        return -1;
#endif
#ifdef BLKSSZGET
        int ssz = 0;
        if (ioctl(fd, BLKSSZGET, &ssz) == 0 && ssz != (int)SECTOR_SIZE) {
            err_set(err, errlen, "%s has logical sector size %d; only 512 is supported",
                    path, ssz);
            close(fd);
            return -1;
        }
#endif
    } else if (S_ISREG(st.st_mode)) {
        d->is_blk = 0;
        bytes = (uint64_t)st.st_size;
    } else {
        err_set(err, errlen, "%s is neither a block device nor a regular file", path);
        close(fd);
        return -1;
    }
    d->bytes = bytes;
    d->sectors = bytes / SECTOR_SIZE;
    if (d->sectors < 1024) {
        err_set(err, errlen, "%s is too small (%llu sectors)", path,
                (unsigned long long)d->sectors);
        close(fd);
        return -1;
    }
    d->fd = fd;
    return 0;
}

static void disk_close(Disk *d) {
    if (d->fd >= 0) close(d->fd);
    d->fd = -1;
}

static int disk_pread(Disk *d, uint64_t off, void *buf, size_t len, char *err, size_t errlen) {
    uint8_t *p = (uint8_t *)buf;
    size_t done = 0;
    while (done < len) {
        ssize_t r = pread(d->fd, p + done, len - done, (off_t)(off + done));
        if (r < 0) {
            if (errno == EINTR) continue;
            err_set(err, errlen, "read at offset %llu failed: %s",
                    (unsigned long long)(off + done), strerror(errno));
            return -1;
        }
        if (r == 0) {
            err_set(err, errlen, "unexpected end of file at offset %llu",
                    (unsigned long long)(off + done));
            return -1;
        }
        done += (size_t)r;
    }
    return 0;
}

static int disk_pwrite(Disk *d, uint64_t off, const void *buf, size_t len, char *err, size_t errlen) {
    const uint8_t *p = (const uint8_t *)buf;
    size_t done = 0;
    while (done < len) {
        ssize_t w = pwrite(d->fd, p + done, len - done, (off_t)(off + done));
        if (w < 0) {
            if (errno == EINTR) continue;
            err_set(err, errlen, "write at offset %llu failed: %s",
                    (unsigned long long)(off + done), strerror(errno));
            return -1;
        }
        done += (size_t)w;
    }
    return 0;
}

static int disk_sync(Disk *d, char *err, size_t errlen) {
    if (fsync(d->fd) != 0) {
        err_set(err, errlen, "fsync failed: %s", strerror(errno));
        return -1;
    }
    return 0;
}

static int disk_reread(Disk *d) {
    if (!d->is_blk) return 0;
#ifdef BLKRRPART
    return ioctl(d->fd, BLKRRPART, 0);
#else
    return -1;
#endif
}

// ---------------------------------------------------------------------------
// PIT parsing / serialization
// ---------------------------------------------------------------------------

typedef struct {
    uint8_t raw[PIT_ENTRY_SIZE];
    uint32_t bt, dt, id, attr, uattr, off, cnt, fo, fs;
    char name[33];
    char flash[33];
    char fota[33];
} PitEntry;

typedef struct {
    uint8_t hdr[PIT_HEADER_SIZE];
    uint32_t n;
    PitEntry *e;
} Pit;

static void pit_free(Pit *pit) {
    free(pit->e);
    pit->e = NULL;
    pit->n = 0;
}

static void copy_field(char *dst, const uint8_t *src, size_t n) {
    size_t i = 0;
    for (; i < n && src[i] != 0; i++) dst[i] = (char)src[i];
    dst[i] = '\0';
}

static int pit_parse_buf(const uint8_t *buf, size_t len, Pit *pit, char *err, size_t errlen) {
    memset(pit, 0, sizeof(*pit));
    if (len < PIT_HEADER_SIZE) {
        err_set(err, errlen, "PIT too short (%zu bytes)", len);
        return -1;
    }
    uint32_t magic = rd32le(buf);
    if (magic != PIT_MAGIC) {
        err_set(err, errlen, "bad PIT magic 0x%08x (expected 0x%08x)", magic, PIT_MAGIC);
        return -1;
    }
    uint32_t n = rd32le(buf + 4);
    if (n < 1 || n > 256) {
        err_set(err, errlen, "bad PIT entry count %u", n);
        return -1;
    }
    size_t need = PIT_HEADER_SIZE + (size_t)n * PIT_ENTRY_SIZE;
    if (len < need) {
        err_set(err, errlen, "PIT truncated: need %zu bytes, have %zu", need, len);
        return -1;
    }
    memcpy(pit->hdr, buf, PIT_HEADER_SIZE);
    pit->n = n;
    pit->e = calloc(n, sizeof(PitEntry));
    if (pit->e == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    for (uint32_t i = 0; i < n; i++) {
        const uint8_t *p = buf + PIT_HEADER_SIZE + (size_t)i * PIT_ENTRY_SIZE;
        PitEntry *e = &pit->e[i];
        memcpy(e->raw, p, PIT_ENTRY_SIZE);
        e->bt = rd32le(p + 0);
        e->dt = rd32le(p + 4);
        e->id = rd32le(p + 8);
        e->attr = rd32le(p + 12);
        e->uattr = rd32le(p + 16);
        e->off = rd32le(p + 20);
        e->cnt = rd32le(p + 24);
        e->fo = rd32le(p + 28);
        e->fs = rd32le(p + 32);
        copy_field(e->name, p + 36, 32);
        copy_field(e->flash, p + 68, 32);
        copy_field(e->fota, p + 100, 32);
    }
    return 0;
}

static int pit_read_file(const char *path, Pit *pit, char *err, size_t errlen) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        err_set(err, errlen, "cannot open PIT %s: %s", path, strerror(errno));
        return -1;
    }
    struct stat st;
    if (fstat(fd, &st) != 0) {
        err_set(err, errlen, "cannot stat PIT %s: %s", path, strerror(errno));
        close(fd);
        return -1;
    }
    if (st.st_size < (off_t)PIT_HEADER_SIZE || st.st_size > 65536) {
        err_set(err, errlen, "implausible PIT size %lld for %s", (long long)st.st_size, path);
        close(fd);
        return -1;
    }
    uint8_t *buf = malloc((size_t)st.st_size);
    if (buf == NULL) {
        err_set(err, errlen, "out of memory");
        close(fd);
        return -1;
    }
    ssize_t r = read(fd, buf, (size_t)st.st_size);
    close(fd);
    if (r != st.st_size) {
        err_set(err, errlen, "short read on %s", path);
        free(buf);
        return -1;
    }
    int rc = pit_parse_buf(buf, (size_t)st.st_size, pit, err, errlen);
    free(buf);
    return rc;
}

static int pit_read_device(Disk *d, Pit *pit, uint8_t raw_out[PIT_AREA_BYTES],
                           char *err, size_t errlen) {
    if (d->sectors < PIT_AREA_LBA + PIT_AREA_SECTORS) {
        err_set(err, errlen, "disk too small to contain a PIT area");
        return -1;
    }
    uint8_t *buf = raw_out ? raw_out : (uint8_t *)malloc(PIT_AREA_BYTES);
    if (buf == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    if (disk_pread(d, PIT_AREA_LBA * SECTOR_SIZE, buf, PIT_AREA_BYTES, err, errlen) != 0) {
        if (!raw_out) free(buf);
        return -1;
    }
    int rc = pit_parse_buf(buf, PIT_AREA_BYTES, pit, err, errlen);
    if (!raw_out) free(buf);
    return rc;
}

static int pit_tag_ok(const Pit *pit) {
    return memcmp(pit->hdr + 16, "LSI7870", 7) == 0 ||
           memcmp(pit->hdr + 16, "LSI7880", 7) == 0;
}

// The 12-byte PIT tag at header offset 16 identifies the platform family.
// This installer only targets the universal7870 (Exynos 7870) family, whose
// stock PITs are tagged "LSI7870". The 2017 A-series devices (a3y17lte,
// a5y17lte, a7y17lte) are built on the same universal7870 board but their
// stock PITs are tagged "LSI7880" (Samsung reused the 7880 PIT template),
// so that tag is accepted as well. Anything else (a PIT from another SoC
// family, e.g. LSI7580 or MSM8916) is refused.
static const char *pit_tag_name(const Pit *pit) {
    if (memcmp(pit->hdr + 16, "LSI7870", 7) == 0) return "LSI7870";
    if (memcmp(pit->hdr + 16, "LSI7880", 7) == 0) return "LSI7880";
    return "";
}

static int pit_build(const Pit *src_hdr_from, const PitEntry *entries, uint32_t n,
                     uint8_t **out, size_t *outlen, char *err, size_t errlen) {
    if (n == 0) {
        err_set(err, errlen, "cannot build empty PIT");
        return -1;
    }
    size_t data = PIT_HEADER_SIZE + (size_t)n * PIT_ENTRY_SIZE;
    size_t padded = align_up(data, 4096);
    if (padded > PIT_AREA_BYTES) {
        err_set(err, errlen,
                "new PIT has %u entries (%zu bytes padded); PIT area holds at most 61 entries (8192 bytes)",
                n, padded);
        return -1;
    }
    uint8_t *buf = calloc(1, padded);
    if (buf == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    memcpy(buf, src_hdr_from->hdr, PIT_HEADER_SIZE);
    wr32le(buf + 4, n);
    for (uint32_t i = 0; i < n; i++) {
        uint8_t *p = buf + PIT_HEADER_SIZE + (size_t)i * PIT_ENTRY_SIZE;
        memcpy(p, entries[i].raw, PIT_ENTRY_SIZE);
    }
    *out = buf;
    *outlen = padded;
    return 0;
}

// ---------------------------------------------------------------------------
// GPT parsing
// ---------------------------------------------------------------------------

typedef struct {
    uint32_t num;
    uint64_t start;
    uint64_t end;
    uint8_t type_guid[16];
    uint8_t uniq_guid[16];
    uint64_t attrs;
    char name[37];
} GptPart;

typedef struct {
    int valid;
    int primary_valid;
    int backup_valid;
    uint64_t total_sectors;
    uint8_t disk_guid[16];
    GptPart parts[128];
    int nparts;
} GptInfo;

typedef struct {
    uint64_t current_lba;
    uint64_t backup_lba;
    uint64_t first_usable;
    uint64_t last_usable;
    uint64_t entries_lba;
    uint8_t disk_guid[16];
    uint32_t num_entries;
    uint32_t entry_size;
    uint32_t entries_crc;
} GptHdr;

static void utf16_to_name(const uint8_t *raw, char *out, size_t outsz) {
    size_t j = 0;
    for (int i = 0; i < 36; i++) {
        uint16_t c = (uint16_t)(raw[i * 2] | ((uint16_t)raw[i * 2 + 1] << 8));
        if (c == 0) break;
        if (j + 1 >= outsz) break;
        if (c >= 0x20 && c < 0x7f)
            out[j++] = (char)c;
        else
            out[j++] = '?';
    }
    out[j] = '\0';
}

static int name_is_printable_ascii(const char *name) {
    if (name[0] == '\0') return 0;
    size_t len = strlen(name);
    if (len > 36) return 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)name[i];
        if (c < 0x20 || c >= 0x7f) return 0;
    }
    return 1;
}

static void name_to_utf16(const char *name, uint8_t raw[72]) {
    memset(raw, 0, 72);
    size_t n = strlen(name);
    if (n > 36) n = 36;
    for (size_t i = 0; i < n; i++) {
        raw[i * 2] = (uint8_t)name[i];
        raw[i * 2 + 1] = 0;
    }
}

static int parse_gpt_header(const uint8_t *sec, uint64_t total_sectors,
                            uint64_t expected_cur, uint64_t expected_alt,
                            GptHdr *h, char *err, size_t errlen) {
    if (memcmp(sec, GPT_SIGNATURE, 8) != 0) {
        err_set(err, errlen, "missing GPT signature");
        return -1;
    }
    uint32_t rev = rd32le(sec + 8);
    if (rev != GPT_REVISION) {
        err_set(err, errlen, "unsupported GPT revision 0x%08x", rev);
        return -1;
    }
    uint32_t hsz = rd32le(sec + 12);
    if (hsz < GPT_HEADER_SIZE || hsz > SECTOR_SIZE) {
        err_set(err, errlen, "bad GPT header size %u", hsz);
        return -1;
    }
    uint32_t stored_crc = rd32le(sec + 16);
    uint8_t tmp[512];
    memcpy(tmp, sec, hsz);
    memset(tmp + 16, 0, 4);
    uint32_t calc_crc = crc32_buf(tmp, hsz);
    if (calc_crc != stored_crc) {
        err_set(err, errlen, "GPT header CRC mismatch (stored 0x%08x calc 0x%08x)",
                stored_crc, calc_crc);
        return -1;
    }
    if (rd32le(sec + 20) != 0) {
        err_set(err, errlen, "GPT header reserved field nonzero");
        return -1;
    }
    uint64_t cur = rd64le(sec + 24);
    uint64_t alt = rd64le(sec + 32);
    uint64_t first = rd64le(sec + 40);
    uint64_t last = rd64le(sec + 48);
    uint64_t ent_lba = rd64le(sec + 72);
    uint32_t nent = rd32le(sec + 80);
    uint32_t esz = rd32le(sec + 84);
    if (cur != expected_cur) {
        err_set(err, errlen, "GPT current LBA %llu != %llu",
                (unsigned long long)cur, (unsigned long long)expected_cur);
        return -1;
    }
    if (alt != expected_alt) {
        err_set(err, errlen, "GPT alternate LBA %llu != %llu",
                (unsigned long long)alt, (unsigned long long)expected_alt);
        return -1;
    }
    if (first < 1 || last <= first || last >= total_sectors) {
        err_set(err, errlen, "GPT usable range [%llu..%llu] invalid for %llu sectors",
                (unsigned long long)first, (unsigned long long)last,
                (unsigned long long)total_sectors);
        return -1;
    }
    if (nent != GPT_NUM_ENTRIES || esz != GPT_ENTRY_SIZE) {
        err_set(err, errlen, "unsupported GPT entry geometry (%u x %u)", nent, esz);
        return -1;
    }
    if (ent_lba < 2 || ent_lba + GPT_ENTRY_SECTORS > total_sectors - 1) {
        err_set(err, errlen, "GPT entry array LBA %llu out of range",
                (unsigned long long)ent_lba);
        return -1;
    }
    h->current_lba = cur;
    h->backup_lba = alt;
    h->first_usable = first;
    h->last_usable = last;
    h->entries_lba = ent_lba;
    memcpy(h->disk_guid, sec + 56, 16);
    h->num_entries = nent;
    h->entry_size = esz;
    h->entries_crc = rd32le(sec + 88);
    return 0;
}

static int read_entries_at(Disk *d, uint64_t lba, uint32_t expected_crc,
                           uint8_t entries[128 * 128], char *err, size_t errlen) {
    uint8_t *buf = malloc(GPT_NUM_ENTRIES * GPT_ENTRY_SIZE);
    if (buf == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    if (disk_pread(d, lba * SECTOR_SIZE, buf, GPT_NUM_ENTRIES * GPT_ENTRY_SIZE, err, errlen) != 0) {
        free(buf);
        return -1;
    }
    uint32_t crc = crc32_buf(buf, GPT_NUM_ENTRIES * GPT_ENTRY_SIZE);
    if (crc != expected_crc) {
        err_set(err, errlen, "GPT entry array CRC mismatch (stored 0x%08x calc 0x%08x)",
                expected_crc, crc);
        free(buf);
        return -1;
    }
    memcpy(entries, buf, GPT_NUM_ENTRIES * GPT_ENTRY_SIZE);
    free(buf);
    return 0;
}

static void gpt_fill_parts(const uint8_t entries[128 * 128], GptInfo *g) {
    g->nparts = 0;
    int zero_type = 1;
    for (int i = 0; i < 16; i++)
        if (entries[i] != 0) { zero_type = 0; break; }
    (void)zero_type;
    for (uint32_t i = 0; i < GPT_NUM_ENTRIES; i++) {
        const uint8_t *e = entries + (size_t)i * GPT_ENTRY_SIZE;
        int empty = 1;
        for (int k = 0; k < 16; k++)
            if (e[k] != 0) { empty = 0; break; }
        if (empty) continue;
        GptPart *p = &g->parts[g->nparts++];
        memset(p, 0, sizeof(*p));
        p->num = i + 1;
        memcpy(p->type_guid, e, 16);
        memcpy(p->uniq_guid, e + 16, 16);
        p->start = rd64le(e + 32);
        p->end = rd64le(e + 40);
        p->attrs = rd64le(e + 48);
        utf16_to_name(e + 56, p->name, sizeof(p->name));
    }
}

static int read_gpt_info(Disk *d, GptInfo *g, char *err, size_t errlen) {
    memset(g, 0, sizeof(*g));
    g->total_sectors = d->sectors;
    uint8_t sec[512];
    uint8_t *entries = malloc(GPT_NUM_ENTRIES * GPT_ENTRY_SIZE);
    if (entries == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    char e1[256] = "", e2[256] = "";
    GptHdr hp, hb;

    // Primary GPT
    g->primary_valid = 0;
    if (disk_pread(d, 1 * SECTOR_SIZE, sec, 512, e1, sizeof(e1)) == 0 &&
        parse_gpt_header(sec, d->sectors, 1, d->sectors - 1, &hp, e1, sizeof(e1)) == 0 &&
        read_entries_at(d, hp.entries_lba, hp.entries_crc, entries, e1, sizeof(e1)) == 0) {
        g->primary_valid = 1;
        g->valid = 1;
        memcpy(g->disk_guid, hp.disk_guid, 16);
        gpt_fill_parts(entries, g);
    } else {
        err_set(e1, sizeof(e1), "%s", e1[0] ? e1 : "primary GPT unreadable");
    }

    // Backup GPT
    g->backup_valid = 0;
    if (disk_pread(d, (d->sectors - 1) * SECTOR_SIZE, sec, 512, e2, sizeof(e2)) == 0 &&
        parse_gpt_header(sec, d->sectors, d->sectors - 1, 1, &hb, e2, sizeof(e2)) == 0 &&
        read_entries_at(d, hb.entries_lba, hb.entries_crc, entries, e2, sizeof(e2)) == 0) {
        g->backup_valid = 1;
        if (!g->valid) {
            g->valid = 1;
            memcpy(g->disk_guid, hb.disk_guid, 16);
            gpt_fill_parts(entries, g);
        }
    } else {
        err_set(e2, sizeof(e2), "%s", e2[0] ? e2 : "backup GPT unreadable");
    }

    free(entries);
    if (!g->valid) {
        err_set(err, errlen, "no valid GPT found (primary: %s; backup: %s)", e1, e2);
        return -1;
    }
    if (!g->primary_valid) {
        // Backup was used; keep going, caller prints warning.
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Plan structures
// ---------------------------------------------------------------------------

typedef struct {
    int is_raw;
    uint32_t id;  // PIT identifier; for GPT entries this equals the GPT partition number
    char name[37];
    uint64_t start;
    uint64_t count;
    uint32_t bt, dt, attr, uattr;
    char flash[33];
    char fota[33];
    uint8_t type_guid[16];
    uint8_t uniq_guid[16];
    uint8_t raw[PIT_ENTRY_SIZE];  // raw bytes for pre-GPT PIT entries
    int existed_pit;
    int existed_gpt;
    uint64_t old_start;
    uint64_t old_count;
    int pit_count_zero;  // write blockCount=0 ("remained") in PIT
} PlanEntry;

typedef struct {
    PlanEntry *raw;
    int nraw;
    PlanEntry *gpt;
    int ngpt;
    uint64_t total_sectors;
    uint64_t first_usable;
    uint64_t last_usable;
    uint8_t disk_guid[16];
    int pit_from_file;
    char pit_source[512];
    char pit_tag[16];
    int had_hidden;
    uint64_t hidden_mib;
} Plan;

typedef struct {
    uint64_t system_mib, vendor_mib, cache_mib, metadata_mib, misc_mib, odm_mib;
} Sizes;

static Sizes default_sizes(void) {
    Sizes s;
    s.system_mib = 4096;
    s.vendor_mib = 512;
    s.cache_mib = 64;
    s.metadata_mib = 64;
    s.misc_mib = 8;
    s.odm_mib = 128;
    return s;
}

static void plan_free(Plan *p) {
    free(p->raw);
    free(p->gpt);
    memset(p, 0, sizeof(*p));
}

static int name_in(const char *name, const char *const *list, int n) {
    for (int i = 0; i < n; i++)
        if (strcasecmp(name, list[i]) == 0) return 1;
    return 0;
}

static const char *const REFLOW_NAMES[] = {
    "SYSTEM", "VENDOR", "CACHE", "ODM", "OMR", "CP_DEBUG", "NAD_FW",
    "NAD_REFER", "METADATA", "MISC", "USERDATA",
};
#define N_REFLOW_NAMES ((int)(sizeof(REFLOW_NAMES) / sizeof(REFLOW_NAMES[0])))

static PitEntry *pit_find_gpt(const Pit *pit, const char *name) {
    for (uint32_t i = 0; i < pit->n; i++) {
        if (pit->e[i].off < FIRST_PART_LBA) continue;
        if (strcasecmp(pit->e[i].name, name) == 0) return &pit->e[i];
    }
    return NULL;
}

static int gpt_name_count(const GptInfo *g, const char *name) {
    int cnt = 0;
    for (int i = 0; i < g->nparts; i++)
        if (strcasecmp(g->parts[i].name, name) == 0) cnt++;
    return cnt;
}

static const GptPart *gpt_unique_part(const GptInfo *g, const char *name) {
    const GptPart *found = NULL;
    int cnt = 0;
    for (int i = 0; i < g->nparts; i++) {
        if (strcasecmp(g->parts[i].name, name) == 0) {
            found = &g->parts[i];
            cnt++;
        }
    }
    return cnt == 1 ? found : NULL;
}

static void plan_entry_defaults(PlanEntry *e) {
    e->bt = 0;
    e->dt = 2;
    e->attr = 5;
    e->uattr = 5;
    strcpy(e->flash, "-");
    e->fota[0] = '\0';
    memcpy(e->type_guid, BASIC_DATA_GUID, 16);
    guid_random(e->uniq_guid);
}

static void plan_entry_from_pit(PlanEntry *e, const PitEntry *src) {
    e->existed_pit = 1;
    e->bt = src->bt;
    e->dt = src->dt;
    e->attr = src->attr;
    e->uattr = src->uattr;
    snprintf(e->flash, sizeof(e->flash), "%s", src->flash);
    snprintf(e->fota, sizeof(e->fota), "%s", src->fota);
}

static void plan_entry_guids_from_gpt(PlanEntry *e, const GptInfo *g) {
    const GptPart *old = gpt_unique_part(g, e->name);
    if (old != NULL) {
        memcpy(e->type_guid, old->type_guid, 16);
        memcpy(e->uniq_guid, old->uniq_guid, 16);
        e->existed_gpt = 1;
        e->old_start = old->start;
        e->old_count = old->end - old->start + 1;
    } else {
        memcpy(e->type_guid, BASIC_DATA_GUID, 16);
        guid_random(e->uniq_guid);
        e->existed_gpt = 0;
        e->old_start = 0;
        e->old_count = 0;
    }
}

static int cmp_entry_by_id(const void *a, const void *b) {
    const PlanEntry *ea = (const PlanEntry *)a;
    const PlanEntry *eb = (const PlanEntry *)b;
    if (ea->id < eb->id) return -1;
    if (ea->id > eb->id) return 1;
    return 0;
}

static int cmp_entry_by_start(const void *a, const void *b) {
    const PlanEntry *ea = (const PlanEntry *)a;
    const PlanEntry *eb = (const PlanEntry *)b;
    if (ea->start < eb->start) return -1;
    if (ea->start > eb->start) return 1;
    return 0;
}

static int validate_plan(Plan *pl, char *err, size_t errlen) {
    uint32_t total = (uint32_t)(pl->nraw + pl->ngpt);
    if (total > 61) {
        err_set(err, errlen,
                "layout has %u PIT entries; PIT area supports at most 61 (8192 bytes)", total);
        return -1;
    }
    if (pl->ngpt < 1 || pl->ngpt > 128) {
        err_set(err, errlen, "invalid number of GPT partitions %d", pl->ngpt);
        return -1;
    }
    for (int i = 0; i < pl->nraw; i++) {
        PlanEntry *r = &pl->raw[i];
        if (r->id == 0) {
            err_set(err, errlen, "raw PIT entry %d has identifier 0", i);
            return -1;
        }
        if (r->start + r->count > FIRST_PART_LBA) {
            err_set(err, errlen, "raw PIT entry %s extends into GPT partition area", r->name);
            return -1;
        }
    }
    for (int i = 0; i < pl->ngpt; i++) {
        PlanEntry *e = &pl->gpt[i];
        if (e->id < 1 || e->id > 128) {
            err_set(err, errlen, "partition %s has invalid number/identifier %u", e->name, e->id);
            return -1;
        }
        if (!name_is_printable_ascii(e->name)) {
            err_set(err, errlen, "partition name '%.32s' is not printable ASCII", e->name);
            return -1;
        }
        if (e->count == 0) {
            err_set(err, errlen, "partition %s has zero size", e->name);
            return -1;
        }
        if (e->start < FIRST_PART_LBA) {
            err_set(err, errlen, "partition %s starts at %llu (before %llu)",
                    e->name, (unsigned long long)e->start, (unsigned long long)FIRST_PART_LBA);
            return -1;
        }
        if (e->start > pl->last_usable || e->count > pl->last_usable - e->start + 1) {
            err_set(err, errlen, "partition %s does not fit on disk (start %llu count %llu)",
                    e->name, (unsigned long long)e->start, (unsigned long long)e->count);
            return -1;
        }
        if (e->start > UINT32_MAX || e->count > UINT32_MAX) {
            err_set(err, errlen, "partition %s exceeds 32-bit PIT offset/count range", e->name);
            return -1;
        }
    }
    // Unique IDs across all entries, unique names case-insensitive, no overlap.
    for (int i = 0; i < pl->nraw; i++) {
        for (int j = i + 1; j < pl->nraw; j++) {
            if (pl->raw[i].id == pl->raw[j].id) {
                err_set(err, errlen, "duplicate raw PIT identifier %u", pl->raw[i].id);
                return -1;
            }
        }
        for (int k = 0; k < pl->ngpt; k++) {
            if (pl->raw[i].id == pl->gpt[k].id) {
                err_set(err, errlen, "PIT identifier %u used by both raw and GPT entries",
                        pl->raw[i].id);
                return -1;
            }
        }
    }
    for (int i = 0; i < pl->ngpt; i++) {
        for (int j = i + 1; j < pl->ngpt; j++) {
            if (pl->gpt[i].id == pl->gpt[j].id) {
                err_set(err, errlen, "duplicate GPT partition number %u", pl->gpt[i].id);
                return -1;
            }
            if (strcasecmp(pl->gpt[i].name, pl->gpt[j].name) == 0) {
                err_set(err, errlen, "duplicate partition name %s", pl->gpt[i].name);
                return -1;
            }
        }
    }
    PlanEntry *sorted = malloc(sizeof(PlanEntry) * (size_t)pl->ngpt);
    if (sorted == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    memcpy(sorted, pl->gpt, sizeof(PlanEntry) * (size_t)pl->ngpt);
    qsort(sorted, (size_t)pl->ngpt, sizeof(PlanEntry), cmp_entry_by_start);
    for (int i = 1; i < pl->ngpt; i++) {
        uint64_t prev_end = sorted[i - 1].start + sorted[i - 1].count - 1;
        if (sorted[i].start <= prev_end) {
            err_set(err, errlen, "partitions %s and %s overlap", sorted[i - 1].name,
                    sorted[i].name);
            free(sorted);
            return -1;
        }
    }
    free(sorted);
    return 0;
}

// ---------------------------------------------------------------------------
// Plan builders
// ---------------------------------------------------------------------------

static int append_raw_entries(const Pit *pit, Plan *pl, char *err, size_t errlen) {
    int n = 0;
    for (uint32_t i = 0; i < pit->n; i++)
        if (pit->e[i].off < FIRST_PART_LBA) n++;
    if (n == 0) return 0;
    pl->raw = calloc((size_t)n, sizeof(PlanEntry));
    if (pl->raw == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    int idx = 0;
    for (uint32_t i = 0; i < pit->n; i++) {
        PitEntry *pe = &pit->e[i];
        if (pe->off >= FIRST_PART_LBA) continue;
        PlanEntry *r = &pl->raw[idx++];
        memset(r, 0, sizeof(*r));
        r->is_raw = 1;
        r->id = pe->id;
        snprintf(r->name, sizeof(r->name), "%s", pe->name);
        r->start = pe->off;
        r->count = pe->cnt;
        r->bt = pe->bt;
        r->dt = pe->dt;
        r->attr = pe->attr;
        r->uattr = pe->uattr;
        snprintf(r->flash, sizeof(r->flash), "%s", pe->flash);
        snprintf(r->fota, sizeof(r->fota), "%s", pe->fota);
        memcpy(r->raw, pe->raw, PIT_ENTRY_SIZE);
        r->existed_pit = 1;
    }
    pl->nraw = idx;
    return 0;
}

static void init_plan_common(Plan *pl, const GptInfo *gpt) {
    memset(pl, 0, sizeof(*pl));
    pl->total_sectors = gpt->total_sectors;
    pl->first_usable = 34;
    pl->last_usable = gpt->total_sectors - GPT_RESERVED_SECTORS;
    memcpy(pl->disk_guid, gpt->disk_guid, 16);
}

static int plan_preset(const Pit *pit, const GptInfo *gpt, const Sizes *sz,
                       Plan *pl, char *err, size_t errlen) {
    init_plan_common(pl, gpt);
    if (append_raw_entries(pit, pl, err, errlen) != 0) return -1;

    PitEntry *sys = pit_find_gpt(pit, "SYSTEM");
    if (sys == NULL) {
        err_set(err, errlen, "PIT has no SYSTEM entry");
        return -1;
    }
    uint64_t sys_off = sys->off;

    PlanEntry anchored[128];
    int nanch = 0;
    uint64_t max_end = 0;
    int have_anchor = 0;
    const PitEntry *e_carrier_late = NULL;

    for (uint32_t i = 0; i < pit->n; i++) {
        PitEntry *pe = &pit->e[i];
        if (pe->off < FIRST_PART_LBA) continue;
        if (pe->name[0] == '\0') continue;
        if (strcasecmp(pe->name, "HIDDEN") == 0) {
            pl->had_hidden = 1;
            if (pe->cnt > 0)
                pl->hidden_mib = ((uint64_t)pe->cnt * SECTOR_SIZE) / (1024ull * 1024ull);
            continue;
        }
        if (name_in(pe->name, REFLOW_NAMES, N_REFLOW_NAMES)) continue;
        if (nanch >= 128) {
            err_set(err, errlen, "too many fixed PIT partitions");
            return -1;
        }
        if (pe->id < 1 || pe->id > 128) {
            err_set(err, errlen, "fixed partition %s has invalid identifier %u",
                    pe->name, pe->id);
            return -1;
        }
        if (pe->cnt == 0) {
            err_set(err, errlen, "fixed partition %s has zero block count", pe->name);
            return -1;
        }
        if (!name_is_printable_ascii(pe->name)) {
            err_set(err, errlen, "fixed partition name is not printable ASCII");
            return -1;
        }
        uint64_t off = pe->off;
        uint64_t cnt = pe->cnt;
        if (off < FIRST_PART_LBA) {
            err_set(err, errlen, "fixed partition %s starts before sector 8192", pe->name);
            return -1;
        }
        if (off + cnt > gpt->total_sectors) {
            err_set(err, errlen,
                    "fixed partition %s (offset %llu count %llu) does not fit on disk",
                    pe->name, (unsigned long long)off, (unsigned long long)cnt);
            return -1;
        }
        if (off + cnt > sys_off) {
            // Carrier-config partitions on several US models live after CACHE
            // instead of before SYSTEM. They are not fixed anchors, but their
            // original size is carried into the reflowed layout (after ODM).
            if (strcasecmp(pe->name, "CARRIER") == 0 && off >= sys_off) {
                if (e_carrier_late != NULL) {
                    err_set(err, errlen, "duplicate CARRIER partition in PIT");
                    return -1;
                }
                e_carrier_late = pe;
                continue;
            }
            err_set(err, errlen,
                    "unsupported fixed partition %s (offset %llu count %llu) after SYSTEM",
                    pe->name, (unsigned long long)off, (unsigned long long)cnt);
            return -1;
        }
        PlanEntry *a = &anchored[nanch++];
        memset(a, 0, sizeof(*a));
        a->id = pe->id;
        snprintf(a->name, sizeof(a->name), "%s", pe->name);
        a->start = off;
        a->count = cnt;
        plan_entry_from_pit(a, pe);
        if (off + cnt - 1 > max_end) max_end = off + cnt - 1;
        have_anchor = 1;
    }

    uint64_t first_free = align_up(have_anchor ? (max_end + 1) : FIRST_PART_LBA, GPT_ALIGN);
    if (first_free < FIRST_PART_LBA) first_free = FIRST_PART_LBA;

    // Reflow list in physical order.
    typedef struct {
        char name[37];
        uint64_t size;
        int userdata;
        const PitEntry *src;
    } ReflowItem;
    ReflowItem rf[16];
    memset(rf, 0, sizeof(rf));
    int nrf = 0;

    const PitEntry *e_vendor = pit_find_gpt(pit, "VENDOR");
    const PitEntry *e_cache = pit_find_gpt(pit, "CACHE");
    const PitEntry *e_odm = pit_find_gpt(pit, "ODM");
    const PitEntry *e_omr = pit_find_gpt(pit, "OMR");
    const PitEntry *e_cpd = pit_find_gpt(pit, "CP_DEBUG");
    const PitEntry *e_nadfw = pit_find_gpt(pit, "NAD_FW");
    const PitEntry *e_nadrf = pit_find_gpt(pit, "NAD_REFER");
    const PitEntry *e_meta = pit_find_gpt(pit, "METADATA");
    const PitEntry *e_misc = pit_find_gpt(pit, "MISC");
    const PitEntry *e_user = pit_find_gpt(pit, "USERDATA");
    if (e_user == NULL) {
        err_set(err, errlen, "PIT has no USERDATA entry");
        return -1;
    }

#define ADD_RF(nm, szv, ud, srcp)                                        \
    do {                                                                 \
        if (nrf >= 16) {                                                 \
            err_set(err, errlen, "internal error: too many reflow items"); \
            return -1;                                                   \
        }                                                                \
        snprintf(rf[nrf].name, sizeof(rf[nrf].name), "%s", (nm));        \
        rf[nrf].size = (szv);                                            \
        rf[nrf].userdata = (ud);                                         \
        rf[nrf].src = (srcp);                                            \
        nrf++;                                                           \
    } while (0)

    ADD_RF(sys->name, sz->system_mib * 2048ull, 0, sys);
    ADD_RF(e_vendor ? e_vendor->name : "VENDOR", sz->vendor_mib * 2048ull, 0, e_vendor);
    ADD_RF(e_cache ? e_cache->name : "CACHE", sz->cache_mib * 2048ull, 0, e_cache);
    if (e_odm) ADD_RF(e_odm->name, sz->odm_mib * 2048ull, 0, e_odm);
    if (e_carrier_late != NULL)
        ADD_RF(e_carrier_late->name, e_carrier_late->cnt, 0, e_carrier_late);
    if (e_omr) {
        if (e_omr->cnt == 0) {
            err_set(err, errlen, "PIT OMR partition has zero block count");
            return -1;
        }
        ADD_RF(e_omr->name, e_omr->cnt, 0, e_omr);
    }
    if (e_cpd) {
        if (e_cpd->cnt == 0) {
            err_set(err, errlen, "PIT CP_DEBUG partition has zero block count");
            return -1;
        }
        ADD_RF(e_cpd->name, e_cpd->cnt, 0, e_cpd);
    }
    if (e_nadfw) {
        if (e_nadfw->cnt == 0) {
            err_set(err, errlen, "PIT NAD_FW partition has zero block count");
            return -1;
        }
        ADD_RF(e_nadfw->name, e_nadfw->cnt, 0, e_nadfw);
    }
    if (e_nadrf) {
        if (e_nadrf->cnt == 0) {
            err_set(err, errlen, "PIT NAD_REFER partition has zero block count");
            return -1;
        }
        ADD_RF(e_nadrf->name, e_nadrf->cnt, 0, e_nadrf);
    }
    ADD_RF("metadata", sz->metadata_mib * 2048ull, 0, e_meta);
    ADD_RF(e_misc ? e_misc->name : "MISC", sz->misc_mib * 2048ull, 0, e_misc);
    ADD_RF(e_user->name, 0, 1, e_user);
#undef ADD_RF

    int nalloc = nanch + nrf;
    if (nalloc > 128) {
        err_set(err, errlen, "layout would have %d GPT partitions (max 128)", nalloc);
        return -1;
    }
    pl->gpt = calloc((size_t)nalloc, sizeof(PlanEntry));
    if (pl->gpt == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    int ng = 0;
    int used_ids[129];
    memset(used_ids, 0, sizeof(used_ids));
    for (int i = 0; i < pl->nraw; i++)
        if (pl->raw[i].id >= 1 && pl->raw[i].id <= 128) used_ids[pl->raw[i].id] = 1;
    for (int i = 0; i < nanch; i++) {
        PlanEntry *a = &anchored[i];
        if (used_ids[a->id]) {
            err_set(err, errlen, "fixed partition %s identifier %u collides with another entry",
                    a->name, a->id);
            return -1;
        }
        used_ids[a->id] = 1;
        pl->gpt[ng++] = *a;
    }

    uint64_t pos = first_free;
    for (int i = 0; i < nrf; i++) {
        PlanEntry *e = &pl->gpt[ng];
        memset(e, 0, sizeof(*e));
        snprintf(e->name, sizeof(e->name), "%.36s", rf[i].name);
        e->existed_pit = 0;
        plan_entry_defaults(e);
        if (rf[i].src != NULL) plan_entry_from_pit(e, rf[i].src);

        if (rf[i].userdata) {
            if (pos > pl->last_usable) {
                err_set(err, errlen, "not enough space for USERDATA (disk full before it)");
                return -1;
            }
            uint64_t cnt = pl->last_usable - pos + 1;
            if (cnt < MIN_USERDATA_SECTORS) {
                char tmp[32];
                fmt_size(cnt, tmp, sizeof(tmp));
                err_set(err, errlen,
                        "not enough space: USERDATA would only get %s (need at least 128 MiB)",
                        tmp);
                return -1;
            }
            e->start = pos;
            e->count = cnt;
            e->pit_count_zero = 1;
            pos = pl->last_usable + 1;
        } else {
            uint64_t size = rf[i].size;
            if (size == 0) {
                err_set(err, errlen, "partition %s has zero requested size", rf[i].name);
                return -1;
            }
            if (pos > pl->last_usable || size > pl->last_usable - pos + 1) {
                char tmp[32];
                fmt_size(size, tmp, sizeof(tmp));
                err_set(err, errlen, "partition %s (%s) does not fit in remaining disk space",
                        rf[i].name, tmp);
                return -1;
            }
            e->start = pos;
            e->count = size;
            uint64_t end = e->start + e->count - 1;
            pos = align_up(end + 1, GPT_ALIGN);
        }
        ng++;
    }
    pl->ngpt = ng;

    // Assign GPT numbers/PIT identifiers for reflow partitions, smallest free.
    int reflow_start = nanch;
    for (int i = reflow_start; i < pl->ngpt; i++) {
        uint32_t id = 0;
        for (uint32_t c = 1; c <= 128; c++) {
            if (!used_ids[c]) {
                id = c;
                break;
            }
        }
        if (id == 0) {
            err_set(err, errlen, "no free GPT partition numbers left");
            return -1;
        }
        used_ids[id] = 1;
        pl->gpt[i].id = id;
    }

    // GUID preservation from current GPT.
    for (int i = 0; i < pl->ngpt; i++)
        plan_entry_guids_from_gpt(&pl->gpt[i], gpt);

    qsort(pl->gpt, (size_t)pl->ngpt, sizeof(PlanEntry), cmp_entry_by_id);
    if (validate_plan(pl, err, errlen) != 0) return -1;
    return 0;
}

static int plan_pit_exact(const Pit *pit, const GptInfo *gpt, Plan *pl,
                          char *err, size_t errlen) {
    init_plan_common(pl, gpt);
    if (append_raw_entries(pit, pl, err, errlen) != 0) return -1;

    pl->gpt = calloc(128, sizeof(PlanEntry));
    if (pl->gpt == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    int ng = 0;
    for (uint32_t i = 0; i < pit->n; i++) {
        PitEntry *pe = &pit->e[i];
        if (pe->off < FIRST_PART_LBA) continue;
        if (ng >= 128) {
            err_set(err, errlen, "PIT has more than 128 GPT partitions");
            return -1;
        }
        if (!name_is_printable_ascii(pe->name)) {
            err_set(err, errlen, "PIT partition name is not printable ASCII (entry %u)", i);
            return -1;
        }
        if (pe->id < 1 || pe->id > 128) {
            err_set(err, errlen, "PIT partition %s has identifier %u outside 1..128",
                    pe->name, pe->id);
            return -1;
        }
        uint64_t start = pe->off;
        if (start < FIRST_PART_LBA || start > pl->last_usable) {
            err_set(err, errlen, "PIT partition %s has invalid offset %llu",
                    pe->name, (unsigned long long)start);
            return -1;
        }
        uint64_t count;
        int zero_cnt = 0;
        if (pe->cnt == 0) {
            count = pl->last_usable - start + 1;
            zero_cnt = 1;
        } else {
            count = pe->cnt;
        }
        if (count == 0 || count > pl->last_usable - start + 1) {
            err_set(err, errlen, "PIT partition %s (offset %llu count %llu) does not fit on disk",
                    pe->name, (unsigned long long)start, (unsigned long long)pe->cnt);
            return -1;
        }
        PlanEntry *e = &pl->gpt[ng++];
        memset(e, 0, sizeof(*e));
        e->id = pe->id;
        snprintf(e->name, sizeof(e->name), "%s", pe->name);
        e->start = start;
        e->count = count;
        e->pit_count_zero = zero_cnt;
        plan_entry_from_pit(e, pe);
    }
    pl->ngpt = ng;

    for (int i = 0; i < pl->ngpt; i++)
        plan_entry_guids_from_gpt(&pl->gpt[i], gpt);
    qsort(pl->gpt, (size_t)pl->ngpt, sizeof(PlanEntry), cmp_entry_by_id);
    if (validate_plan(pl, err, errlen) != 0) return -1;
    return 0;
}

static int plan_build_pit(const Pit *src, const Plan *pl, uint8_t **out, size_t *outlen,
                          char *err, size_t errlen) {
    uint32_t n = (uint32_t)(pl->nraw + pl->ngpt);
    PitEntry *entries = calloc(n, sizeof(PitEntry));
    if (entries == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    uint32_t idx = 0;
    for (int i = 0; i < pl->nraw; i++) {
        memcpy(entries[idx].raw, pl->raw[i].raw, PIT_ENTRY_SIZE);
        idx++;
    }
    for (int i = 0; i < pl->ngpt; i++) {
        const PlanEntry *e = &pl->gpt[i];
        uint8_t *p = entries[idx].raw;
        memset(p, 0, PIT_ENTRY_SIZE);
        wr32le(p + 0, e->bt);
        wr32le(p + 4, e->dt);
        wr32le(p + 8, e->id);
        wr32le(p + 12, e->attr);
        wr32le(p + 16, e->uattr);
        wr32le(p + 20, (uint32_t)e->start);
        wr32le(p + 24, e->pit_count_zero ? 0u : (uint32_t)e->count);
        wr32le(p + 28, 0);
        wr32le(p + 32, 0);
        size_t nl = strlen(e->name);
        if (nl > 31) nl = 31;
        memcpy(p + 36, e->name, nl);
        size_t fl = strlen(e->flash);
        if (fl > 31) fl = 31;
        memcpy(p + 68, e->flash, fl);
        size_t ftl = strlen(e->fota);
        if (ftl > 31) ftl = 31;
        memcpy(p + 100, e->fota, ftl);
        idx++;
    }
    int rc = pit_build(src, entries, n, out, outlen, err, errlen);
    free(entries);
    return rc;
}

// ---------------------------------------------------------------------------
// Plan display
// ---------------------------------------------------------------------------

static const char *entry_status(const PlanEntry *e) {
    if (!e->is_raw) {
        if (!e->existed_gpt) return "new";
        if (e->old_start == e->start && e->old_count == e->count) return "keep";
        if (e->old_count != e->count && e->old_start == e->start) return "resize";
        if (e->old_count == e->count && e->old_start != e->start) return "move";
        return "change";
    }
    return "raw";
}

static void print_plan(FILE *out, const Plan *pl, const Sizes *sz, const GptInfo *gpt) {
    char s1[32], s2[32], s3[32];
    char safe_src[512], safe_tag[32];
    safe_display(pl->pit_source, safe_src, sizeof(safe_src));
    safe_display(pl->pit_tag, safe_tag, sizeof(safe_tag));
    fprintf(out, "Universal7870 PIT-aware repartition plan\n");
    fprintf(out, "---------------------------------------\n");
    fprintf(out, "Disk: %llu sectors (", (unsigned long long)pl->total_sectors);
    fmt_size(pl->total_sectors, s1, sizeof(s1));
    fprintf(out, "%s), last usable LBA %llu\n", s1, (unsigned long long)pl->last_usable);
    fprintf(out, "PIT source: %s (%u entries: %d GPT + %d raw)",
            safe_src, (unsigned)(pl->nraw + pl->ngpt), pl->ngpt, pl->nraw);
    if (pl->pit_tag[0]) fprintf(out, ", tag %s", safe_tag);
    fprintf(out, "\n");

    int ndups = 0;
    for (int i = 0; i < gpt->nparts; i++) {
        int dup = 0;
        for (int j = 0; j < i; j++)
            if (strcasecmp(gpt->parts[j].name, gpt->parts[i].name) == 0) dup = 1;
        if (dup) ndups++;
    }
    if (ndups > 0)
        fprintf(out, "WARNING: current GPT has %d duplicate partition name(s)\n", ndups);

    fprintf(out, "\nPartitions in new GPT:\n");
    fprintf(out, "%4s %-13s %-11s %-11s %-11s %s\n", "#", "NAME", "OLD", "NEW", "START", "STATUS");
    for (int i = 0; i < pl->ngpt; i++) {
        const PlanEntry *e = &pl->gpt[i];
        char oldbuf[32] = "-";
        if (e->existed_gpt) fmt_size(e->old_count, oldbuf, sizeof(oldbuf));
        fmt_size(e->count, s2, sizeof(s2));
        char st[16], sname[128];
        snprintf(st, sizeof(st), "%s", entry_status(e));
        safe_display(e->name, sname, sizeof(sname));
        fprintf(out, "%4u %-13s %-11s %-11s %-11llu %s\n", e->id, sname, oldbuf, s2,
                (unsigned long long)e->start, st);
    }

    fprintf(out, "\nRaw (pre-GPT) PIT entries kept:");
    for (int i = 0; i < pl->nraw; i++) {
        char sname[128];
        safe_display(pl->raw[i].name, sname, sizeof(sname));
        fprintf(out, " %s", sname);
    }
    fprintf(out, "\n");

    if (pl->had_hidden)
        fprintf(out, "HIDDEN partition (%llu MiB) will be dropped and its space reused\n",
                (unsigned long long)pl->hidden_mib);

    // Current GPT partitions that will disappear.
    fprintf(out, "Removed from current GPT:");
    int any_removed = 0;
    for (int i = 0; i < gpt->nparts; i++) {
        int found = 0;
        for (int j = 0; j < pl->ngpt; j++)
            if (strcasecmp(gpt->parts[i].name, pl->gpt[j].name) == 0) { found = 1; break; }
        if (found) continue;
        int seen = 0;
        for (int k = 0; k < i; k++) {
            if (strcasecmp(gpt->parts[k].name, gpt->parts[i].name) == 0) {
                int kfound = 0;
                for (int j = 0; j < pl->ngpt; j++)
                    if (strcasecmp(gpt->parts[k].name, pl->gpt[j].name) == 0) kfound = 1;
                if (!kfound) seen = 1;
            }
        }
        if (!seen) {
            char sname[128];
            safe_display(gpt->parts[i].name, sname, sizeof(sname));
            fprintf(out, " %s", sname);
            any_removed = 1;
        }
    }
    if (!any_removed) fprintf(out, " (none)");
    fprintf(out, "\n");

    if (sz != NULL) {
        fprintf(out, "Requested sizes (MiB): SYSTEM=%llu VENDOR=%llu CACHE=%llu metadata=%llu MISC=%llu ODM=%llu\n",
                (unsigned long long)sz->system_mib, (unsigned long long)sz->vendor_mib,
                (unsigned long long)sz->cache_mib, (unsigned long long)sz->metadata_mib,
                (unsigned long long)sz->misc_mib, (unsigned long long)sz->odm_mib);
    }
    fprintf(out, "New PIT: %u entries, ", (unsigned)(pl->nraw + pl->ngpt));
    size_t data = PIT_HEADER_SIZE + (size_t)(pl->nraw + pl->ngpt) * PIT_ENTRY_SIZE;
    size_t padded = align_up(data, 4096);
    fprintf(out, "%zu bytes padded (fits 8192-byte PIT area)\n", padded);
    (void)s3;
}

// ---------------------------------------------------------------------------
// GPT writer
// ---------------------------------------------------------------------------

static void build_gpt_header(uint8_t sec[512], uint64_t current, uint64_t alternate,
                             uint64_t first_usable, uint64_t last_usable,
                             const uint8_t disk_guid[16], uint64_t entries_lba,
                             uint32_t entries_crc) {
    memset(sec, 0, 512);
    memcpy(sec, GPT_SIGNATURE, 8);
    wr32le(sec + 8, GPT_REVISION);
    wr32le(sec + 12, GPT_HEADER_SIZE);
    wr32le(sec + 16, 0);
    wr32le(sec + 20, 0);
    wr64le(sec + 24, current);
    wr64le(sec + 32, alternate);
    wr64le(sec + 40, first_usable);
    wr64le(sec + 48, last_usable);
    memcpy(sec + 56, disk_guid, 16);
    wr64le(sec + 72, entries_lba);
    wr32le(sec + 80, GPT_NUM_ENTRIES);
    wr32le(sec + 84, GPT_ENTRY_SIZE);
    wr32le(sec + 88, entries_crc);
    uint32_t crc = crc32_buf(sec, GPT_HEADER_SIZE);
    wr32le(sec + 16, crc);
}

static int write_gpt(Disk *d, const Plan *pl, char *err, size_t errlen) {
    uint8_t *entries = calloc(1, GPT_NUM_ENTRIES * GPT_ENTRY_SIZE);
    if (entries == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    for (int i = 0; i < pl->ngpt; i++) {
        const PlanEntry *e = &pl->gpt[i];
        uint8_t *p = entries + (size_t)(e->id - 1) * GPT_ENTRY_SIZE;
        memcpy(p, e->type_guid, 16);
        memcpy(p + 16, e->uniq_guid, 16);
        wr64le(p + 32, e->start);
        wr64le(p + 40, e->start + e->count - 1);
        wr64le(p + 48, 0);
        name_to_utf16(e->name, p + 56);
    }
    uint32_t entries_crc = crc32_buf(entries, GPT_NUM_ENTRIES * GPT_ENTRY_SIZE);

    uint64_t total = pl->total_sectors;
    uint64_t backup_entries_lba = total - 1 - GPT_ENTRY_SECTORS;
    uint64_t backup_header_lba = total - 1;
    uint64_t first_usable = 34;
    uint64_t last_usable = total - GPT_RESERVED_SECTORS;

    uint8_t backup_hdr[512], primary_hdr[512];
    build_gpt_header(backup_hdr, backup_header_lba, 1, first_usable, last_usable,
                     pl->disk_guid, backup_entries_lba, entries_crc);
    build_gpt_header(primary_hdr, 1, backup_header_lba, first_usable, last_usable,
                     pl->disk_guid, 2, entries_crc);

    // Read old MBR to preserve boot code bytes 0..439.
    uint8_t old_mbr[512];
    memset(old_mbr, 0, sizeof(old_mbr));
    if (disk_pread(d, 0, old_mbr, 512, err, errlen) != 0) {
        free(entries);
        return -1;
    }
    uint8_t mbr[512];
    memset(mbr, 0, sizeof(mbr));
    memcpy(mbr, old_mbr, 440);
    mbr[446] = 0x00;  // boot indicator
    mbr[447] = 0x00; mbr[448] = 0x00; mbr[449] = 0x00;  // CHS first (as Samsung MBR)
    mbr[450] = 0xee;  // GPT protective
    mbr[451] = 0x00; mbr[452] = 0x00; mbr[453] = 0x00;  // CHS last
    wr32le(mbr + 454, 1);
    uint64_t mbr_size = total - 1;
    if (mbr_size > 0xffffffffull) mbr_size = 0xffffffffull;
    wr32le(mbr + 458, (uint32_t)mbr_size);
    mbr[510] = 0x55;
    mbr[511] = 0xaa;

    // Write backup GPT first, then primary, then protective MBR.
    if (disk_pwrite(d, backup_entries_lba * SECTOR_SIZE, entries,
                    GPT_NUM_ENTRIES * GPT_ENTRY_SIZE, err, errlen) != 0 ||
        disk_pwrite(d, backup_header_lba * SECTOR_SIZE, backup_hdr, 512, err, errlen) != 0 ||
        disk_sync(d, err, errlen) != 0 ||
        disk_pwrite(d, 2 * SECTOR_SIZE, entries, GPT_NUM_ENTRIES * GPT_ENTRY_SIZE, err, errlen) != 0 ||
        disk_pwrite(d, 1 * SECTOR_SIZE, primary_hdr, 512, err, errlen) != 0 ||
        disk_sync(d, err, errlen) != 0 ||
        disk_pwrite(d, 0, mbr, 512, err, errlen) != 0 ||
        disk_sync(d, err, errlen) != 0) {
        free(entries);
        return -1;
    }

    // Verify what we wrote.
    uint8_t sec[512];
    GptHdr h;
    uint8_t *verify = malloc(GPT_NUM_ENTRIES * GPT_ENTRY_SIZE);
    if (verify == NULL) {
        err_set(err, errlen, "out of memory");
        free(entries);
        return -1;
    }
    int bad = 0;
    if (disk_pread(d, SECTOR_SIZE, sec, 512, err, errlen) != 0 ||
        parse_gpt_header(sec, total, 1, total - 1, &h, err, errlen) != 0 ||
        read_entries_at(d, h.entries_lba, h.entries_crc, verify, err, errlen) != 0 ||
        memcmp(verify, entries, GPT_NUM_ENTRIES * GPT_ENTRY_SIZE) != 0) {
        bad = 1;
    }
    if (!bad) {
        if (disk_pread(d, (total - 1) * SECTOR_SIZE, sec, 512, err, errlen) != 0 ||
            parse_gpt_header(sec, total, total - 1, 1, &h, err, errlen) != 0 ||
            read_entries_at(d, h.entries_lba, h.entries_crc, verify, err, errlen) != 0 ||
            memcmp(verify, entries, GPT_NUM_ENTRIES * GPT_ENTRY_SIZE) != 0) {
            bad = 1;
        }
    }
    free(verify);
    free(entries);
    if (bad) {
        if (err[0] == '\0') err_set(err, errlen, "GPT verification after write failed");
        return -1;
    }
    return 0;
}

static int zero_sectors(Disk *d, uint64_t start_lba, uint64_t sectors,
                        char *err, size_t errlen) {
    if (sectors == 0) return 0;
    if (sectors > 8) sectors = 8;  // 4 KiB covers superblock (at 1 KiB) and BCB
    uint8_t zeros[4096];
    memset(zeros, 0, sizeof(zeros));
    return disk_pwrite(d, start_lba * SECTOR_SIZE, zeros, (size_t)sectors * SECTOR_SIZE,
                       err, errlen);
}

// ---------------------------------------------------------------------------
// PIT/GPT info printing
// ---------------------------------------------------------------------------

static void print_pit_info(FILE *out, const Pit *pit) {
    char tag[13];
    memcpy(tag, pit->hdr + 16, 12);
    tag[12] = '\0';
    for (int i = 11; i >= 0 && (tag[i] == '\0' || tag[i] == ' '); i--) tag[i] = '\0';
    fprintf(out, "PIT: %u entries, tag=%s%s\n", pit->n, tag,
            pit_tag_ok(pit) ? "" : " (WARNING: not LSI7870)");
    fprintf(out, "%3s %4s %-14s %10s %10s %5s %5s %-12s %s\n",
            "#", "ID", "NAME", "OFFSET", "COUNT", "ATTR", "UATTR", "FLASH", "FOTA");
    for (uint32_t i = 0; i < pit->n; i++) {
        PitEntry *e = &pit->e[i];
        fprintf(out, "%3u %4u %-14s %10u %10u %5u %5u %-12s %s%s\n",
                i, e->id, e->name, e->off, e->cnt, e->attr, e->uattr,
                e->flash, e->fota, e->cnt == 0 ? " [remained]" : "");
    }
}

static void print_gpt_info(FILE *out, const GptInfo *g) {
    char s[32], gs[40];
    guid_to_str(g->disk_guid, gs, sizeof(gs));
    fprintf(out, "GPT: %s (primary %s, backup %s), %d partitions\n",
            g->valid ? "valid" : "invalid",
            g->primary_valid ? "ok" : "bad", g->backup_valid ? "ok" : "bad", g->nparts);
    fprintf(out, "Disk GUID: %s, total %llu sectors\n", gs,
            (unsigned long long)g->total_sectors);
    fprintf(out, "%4s %-14s %10s %10s %10s  %s\n", "#", "NAME", "START", "END", "SIZE", "UNIQUE GUID");
    for (int i = 0; i < g->nparts; i++) {
        const GptPart *p = &g->parts[i];
        fmt_size(p->end - p->start + 1, s, sizeof(s));
        guid_to_str(p->uniq_guid, gs, sizeof(gs));
        fprintf(out, "%4u %-14s %10llu %10llu %10s  %s\n", p->num, p->name,
                (unsigned long long)p->start, (unsigned long long)p->end, s, gs);
    }
}

// ---------------------------------------------------------------------------
// Commands
// ---------------------------------------------------------------------------

static void usage(FILE *out) {
    fprintf(out,
        "Usage:\n"
        "  pit-tool info --pit FILE\n"
        "  pit-tool gpt-info --disk PATH\n"
        "  pit-tool probe --disk PATH [--pit FILE] [--out PROPFILE]\n"
        "  pit-tool plan --disk PATH [--pit FILE] [--mode preset|pit] [size options]\n"
        "  pit-tool apply --disk PATH [--pit FILE] [--mode preset|pit] [size options]\n"
        "                 [--pit-out FILE] [--backup-dir DIR] [--result FILE]\n"
        "  pit-tool scan-aroma [--prop NAME] [--include-device] --dir DIR [--dir DIR ...]\n"
        "  pit-tool choose-backup\n"
        "Size options (MiB): --system-mib N --vendor-mib N --cache-mib N\n"
        "                    --metadata-mib N --misc-mib N --odm-mib N\n"
        "If --pit is omitted or empty, the PIT is read from disk sectors 34-49.\n"
        "In pit mode the selected PIT's GPT layout is applied exactly.\n"
        "The on-device PIT area (sectors 34-49) is only ever READ: apply writes the\n"
        "new GPT and never the PIT area.\n");
}

static int cmd_info(int argc, char **argv) {
    const char *pitpath = NULL;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--pit") == 0 && i + 1 < argc) pitpath = argv[++i];
        else if (argv[i][0] != '-' && pitpath == NULL) pitpath = argv[i];
        else { fprintf(stderr, "pit-tool info: unknown argument %s\n", argv[i]); return 2; }
    }
    if (pitpath == NULL) { usage(stderr); return 2; }
    Pit pit;
    char err[256] = "";
    if (pit_read_file(pitpath, &pit, err, sizeof(err)) != 0) {
        fprintf(stderr, "error: %s\n", err);
        return 1;
    }
    print_pit_info(stdout, &pit);
    pit_free(&pit);
    return 0;
}

static int cmd_gpt_info(int argc, char **argv) {
    const char *disk = NULL;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--disk") == 0 && i + 1 < argc) disk = argv[++i];
        else if (argv[i][0] != '-' && disk == NULL) disk = argv[i];
        else { fprintf(stderr, "pit-tool gpt-info: unknown argument %s\n", argv[i]); return 2; }
    }
    if (disk == NULL) { usage(stderr); return 2; }
    Disk d;
    GptInfo g;
    char err[256] = "";
    if (disk_open(disk, 0, &d, err, sizeof(err)) != 0) {
        fprintf(stderr, "error: %s\n", err);
        return 1;
    }
    if (read_gpt_info(&d, &g, err, sizeof(err)) != 0) {
        fprintf(stderr, "error: %s\n", err);
        disk_close(&d);
        return 1;
    }
    if (!g.primary_valid)
        fprintf(stdout, "WARNING: primary GPT invalid, using backup GPT\n");
    print_gpt_info(stdout, &g);
    disk_close(&d);
    return 0;
}

static int parse_size_arg(const char *s, uint64_t *out, const char *opt) {
    char *end = NULL;
    errno = 0;
    unsigned long long v = strtoull(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' || v < 1 || v > 1024ull * 1024ull) {
        fprintf(stderr, "pit-tool: invalid value '%s' for %s\n", s, opt);
        return -1;
    }
    *out = (uint64_t)v;
    return 0;
}

typedef struct {
    const char *disk;
    const char *pit;
    const char *pit_out;
    const char *backup_dir;
    const char *result;
    const char *out_prop;
    int mode_pit;
    Sizes sizes;
} ApplyOpts;

static int parse_apply_opts(int argc, char **argv, ApplyOpts *o, int allow_write_opts) {
    memset(o, 0, sizeof(*o));
    o->sizes = default_sizes();
    for (int i = 2; i < argc; i++) {
        const char *a = argv[i];
        const char *v = (i + 1 < argc) ? argv[i + 1] : NULL;
        if (strcmp(a, "--disk") == 0 && v) { o->disk = v; i++; }
        else if (strcmp(a, "--pit") == 0 && v) { o->pit = v; i++; }
        else if (strcmp(a, "--mode") == 0 && v) {
            if (strcmp(v, "preset") == 0) o->mode_pit = 0;
            else if (strcmp(v, "pit") == 0) o->mode_pit = 1;
            else { fprintf(stderr, "pit-tool: bad --mode '%s'\n", v); return -1; }
            i++;
        } else if (strcmp(a, "--system-mib") == 0 && v) {
            if (parse_size_arg(v, &o->sizes.system_mib, a) != 0) return -1;
            i++;
        } else if (strcmp(a, "--vendor-mib") == 0 && v) {
            if (parse_size_arg(v, &o->sizes.vendor_mib, a) != 0) return -1;
            i++;
        } else if (strcmp(a, "--cache-mib") == 0 && v) {
            if (parse_size_arg(v, &o->sizes.cache_mib, a) != 0) return -1;
            i++;
        } else if (strcmp(a, "--metadata-mib") == 0 && v) {
            if (parse_size_arg(v, &o->sizes.metadata_mib, a) != 0) return -1;
            i++;
        } else if (strcmp(a, "--misc-mib") == 0 && v) {
            if (parse_size_arg(v, &o->sizes.misc_mib, a) != 0) return -1;
            i++;
        } else if (strcmp(a, "--odm-mib") == 0 && v) {
            if (parse_size_arg(v, &o->sizes.odm_mib, a) != 0) return -1;
            i++;
        } else if (allow_write_opts && strcmp(a, "--pit-out") == 0 && v) {
            o->pit_out = v; i++;
        } else if (allow_write_opts && strcmp(a, "--backup-dir") == 0 && v) {
            o->backup_dir = v; i++;
        } else if (allow_write_opts && strcmp(a, "--result") == 0 && v) {
            o->result = v; i++;
        } else if (strcmp(a, "--out") == 0 && v) {
            o->out_prop = v; i++;
        } else {
            fprintf(stderr, "pit-tool: unknown/incomplete argument %s\n", a);
            return -1;
        }
    }
    if (o->disk == NULL) {
        fprintf(stderr, "pit-tool: --disk is required\n");
        return -1;
    }
    return 0;
}

static int pit_opt_is_file(const ApplyOpts *o) {
    return o->pit != NULL && o->pit[0] != '\0';
}

static int load_pit_for_opts(Disk *d, const ApplyOpts *o, Pit *pit, uint8_t raw_device[PIT_AREA_BYTES],
                             char *err, size_t errlen) {
    memset(pit, 0, sizeof(*pit));
    if (pit_opt_is_file(o)) {
        if (pit_read_file(o->pit, pit, err, errlen) != 0) return -1;
    } else {
        if (pit_read_device(d, pit, raw_device, err, errlen) != 0) return -1;
    }
    if (!pit_tag_ok(pit)) {
        err_set(err, errlen, "PIT tag is not LSI7870/LSI7880 (universal7870 family); refusing to use it on this device");
        pit_free(pit);
        return -1;
    }
    return 0;
}

static int cmd_probe(int argc, char **argv) {
    ApplyOpts o;
    if (parse_apply_opts(argc, argv, &o, 0) != 0) return 2;
    Disk d;
    GptInfo g;
    char err[256] = "";
    int disk_ok = 0, gpt_ok = 0;

    int prop_file_ok = 0;
    FILE *pf = NULL;
    if (o.out_prop != NULL) {
        pf = fopen(o.out_prop, "w");
        prop_file_ok = (pf != NULL);
    }
    // We buffer props in memory too so we can always emit them.
    char props[4096];
    size_t plen = 0;
    props[0] = '\0';
#define PROP(...) do { \
        if (plen < sizeof(props)) { \
            int _n = snprintf(props + plen, sizeof(props) - plen, __VA_ARGS__); \
            if (_n > 0 && plen + (size_t)_n < sizeof(props)) plen += (size_t)_n; \
        } \
    } while (0)

    if (disk_open(o.disk, 0, &d, err, sizeof(err)) != 0) {
        char safe_err[256];
        safe_display(err, safe_err, sizeof(safe_err));
        PROP("status=error\nerror=%s\ngpt_valid=0\npit_valid=0\n", safe_err);
        fprintf(stdout, "ERROR: %s\n", safe_err);
        goto finish;
    }
    disk_ok = 1;
    PROP("status=ok\n");
    memset(&g, 0, sizeof(g));
    if (read_gpt_info(&d, &g, err, sizeof(err)) == 0) gpt_ok = 1;
    else PROP("error_gpt=%s\n", err);

    char s[32];
    fmt_size(d.sectors, s, sizeof(s));
    fprintf(stdout, "Device: %s\n", o.disk);
    fprintf(stdout, "Size: %llu sectors (%s)\n", (unsigned long long)d.sectors, s);
    PROP("total_sectors=%llu\ntotal_mib=%llu\n",
         (unsigned long long)d.sectors, (unsigned long long)(d.sectors / 2048ull));
    PROP("gpt_valid=%d\n", gpt_ok);
    if (gpt_ok) {
        PROP("gpt_partitions=%d\n", g.nparts);
        int dups = 0;
        for (int i = 0; i < g.nparts; i++) {
            int dup = 0;
            for (int j = 0; j < i; j++)
                if (strcasecmp(g.parts[j].name, g.parts[i].name) == 0) dup = 1;
            if (dup) dups++;
        }
        PROP("gpt_dup_names=%d\n", dups);
        int misc_cnt = gpt_name_count(&g, "MISC");
        PROP("gpt_misc_count=%d\n", misc_cnt);
        if (dups) fprintf(stdout, "Current GPT: valid, %d partitions, WARNING: %d duplicate name(s)\n",
                          g.nparts, dups);
        else fprintf(stdout, "Current GPT: valid, %d partitions\n", g.nparts);
        if (!g.primary_valid)
            fprintf(stdout, "WARNING: primary GPT invalid; backup GPT is valid\n");
        // current sizes for key partitions
        const char *keys[] = {"SYSTEM", "VENDOR", "CACHE", "MISC", "metadata", "USERDATA"};
        for (size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); k++) {
            int cnt = gpt_name_count(&g, keys[k]);
            if (cnt == 1) {
                const GptPart *p = gpt_unique_part(&g, keys[k]);
                PROP("gpt_%s_cnt=%llu\n", keys[k],
                     (unsigned long long)(p->end - p->start + 1));
            }
        }
    } else {
        fprintf(stdout, "Current GPT: INVALID (%s)\n", err);
        PROP("gpt_partitions=0\n");
    }

    Pit pit;
    uint8_t raw_pit[PIT_AREA_BYTES];
    memset(&pit, 0, sizeof(pit));
    if (load_pit_for_opts(&d, &o, &pit, raw_pit, err, sizeof(err)) == 0) {
        PROP("pit_valid=1\npit_source=%s\npit_path=%s\n", pit_opt_is_file(&o) ? "file" : "device",
             pit_opt_is_file(&o) ? o.pit : "sectors 34-49");
        unsigned ngpt_pit = 0, nraw_pit = 0;
        for (uint32_t i = 0; i < pit.n; i++) {
            if (pit.e[i].off >= FIRST_PART_LBA) ngpt_pit++;
            else nraw_pit++;
        }
        PROP("pit_entries=%u\npit_gpt_entries=%u\npit_raw_entries=%u\npit_tag_ok=1\npit_tag=%s\n",
             pit.n, ngpt_pit, nraw_pit, pit_tag_name(&pit));
        const char *pkeys[] = {"SYSTEM", "VENDOR", "CACHE", "ODM", "OMR", "HIDDEN",
                               "CP_DEBUG", "NAD_FW", "NAD_REFER", "MISC", "METADATA", "USERDATA"};
        const char *pk[] = {"has_system", "has_vendor", "has_cache", "has_odm", "has_omr",
                            "has_hidden", "has_cp_debug", "has_nad_fw", "has_nad_refer",
                            "has_misc", "has_metadata", "has_userdata"};
        for (size_t k = 0; k < sizeof(pkeys) / sizeof(pkeys[0]); k++) {
            int has = pit_find_gpt(&pit, pkeys[k]) != NULL;
            PROP("%s=%d\n", pk[k], has);
            if (has) {
                PitEntry *pe = pit_find_gpt(&pit, pkeys[k]);
                if (pe->cnt > 0) {
                    char sz2[32];
                    fmt_size(pe->cnt, sz2, sizeof(sz2));
                    char sname[128];
                    safe_display(pe->name, sname, sizeof(sname));
                    PROP("pit_%s_sectors=%u\npit_%s_size=%s\n", pkeys[k], pe->cnt, pkeys[k], sz2);
                    fprintf(stdout, "PIT %-10s: %s (%u sectors)\n", sname, sz2, pe->cnt);
                } else {
                    char sname[128];
                    safe_display(pe->name, sname, sizeof(sname));
                    PROP("pit_%s_sectors=0\npit_%s_size=remained\n", pkeys[k], pkeys[k]);
                    fprintf(stdout, "PIT %-10s: remainder of disk\n", sname);
                }
            }
        }
        char src_disp[512];
        safe_display(pit_opt_is_file(&o) ? o.pit : "device raw area (sectors 34-49)",
                     src_disp, sizeof(src_disp));
        fprintf(stdout, "PIT: valid, %u entries (tag %s), source: %s\n", pit.n,
                pit_tag_name(&pit), src_disp);
        pit_free(&pit);
    } else {
        PROP("pit_valid=0\nerror_pit=%s\n", err);
        fprintf(stdout, "PIT: INVALID (%s)\n", err);
    }
#undef PROP

finish:
    if (o.out_prop != NULL) {
        if (pf == NULL) {
            fprintf(stderr, "ERROR: cannot write %s: %s\n", o.out_prop, strerror(errno));
        } else {
            fputs(props, pf);
            fclose(pf);
            prop_file_ok = 1;
        }
        (void)prop_file_ok;
    }
    if (disk_ok) disk_close(&d);
    return 0;
}

static int parse_disk_pit_backup(Disk *d, const char *backup_dir, char *err, size_t errlen) {
    if (mkdir_p(backup_dir) != 0) {
        err_set(err, errlen, "cannot create backup directory %s: %s", backup_dir, strerror(errno));
        return -1;
    }
    char path[600];
    uint8_t *buf = malloc(65536);
    if (buf == NULL) {
        err_set(err, errlen, "out of memory");
        return -1;
    }
    int rc = -1;

    // Old raw PIT (8192 bytes at LBA 34).
    snprintf(path, sizeof(path), "%s/pit-old.bin", backup_dir);
    if (d->sectors < PIT_AREA_LBA + PIT_AREA_SECTORS) {
        err_set(err, errlen, "disk too small for PIT area backup");
        goto out;
    }
    if (disk_pread(d, PIT_AREA_LBA * SECTOR_SIZE, buf, PIT_AREA_BYTES, err, errlen) != 0)
        goto out;
    if (write_file_all(path, buf, PIT_AREA_BYTES) != 0) {
        err_set(err, errlen, "cannot write %s: %s", path, strerror(errno));
        goto out;
    }

    // Old primary MBR+GPT (LBA 0..33).
    snprintf(path, sizeof(path), "%s/gpt-primary-old.bin", backup_dir);
    if (disk_pread(d, 0, buf, 34 * SECTOR_SIZE, err, errlen) != 0) goto out;
    if (write_file_all(path, buf, 34 * SECTOR_SIZE) != 0) {
        err_set(err, errlen, "cannot write %s: %s", path, strerror(errno));
        goto out;
    }

    // Old backup GPT (last 34 sectors).
    snprintf(path, sizeof(path), "%s/gpt-backup-old.bin", backup_dir);
    if (disk_pread(d, (d->sectors - 34) * SECTOR_SIZE, buf, 34 * SECTOR_SIZE, err, errlen) != 0)
        goto out;
    if (write_file_all(path, buf, 34 * SECTOR_SIZE) != 0) {
        err_set(err, errlen, "cannot write %s: %s", path, strerror(errno));
        goto out;
    }
    rc = 0;
out:
    free(buf);
    return rc;
}

static int cmd_apply(int argc, char **argv, int dry_run) {
    ApplyOpts o;
    if (parse_apply_opts(argc, argv, &o, !dry_run) != 0) return 2;

    char err[512] = "";
    Disk d;
    GptInfo g;
    Pit pit;
    Plan pl;
    uint8_t raw_pit[PIT_AREA_BYTES];
    memset(&pit, 0, sizeof(pit));
    memset(&pl, 0, sizeof(pl));
    memset(&g, 0, sizeof(g));
    int d_open = 0;
    int rc = 1;
    int wrote_anything = 0;

    if (disk_open(o.disk, !dry_run, &d, err, sizeof(err)) != 0) goto out;
    d_open = 1;
    if (read_gpt_info(&d, &g, err, sizeof(err)) != 0) goto out;
    if (!g.primary_valid)
        fprintf(stdout, "WARNING: primary GPT invalid; rebuilding from backup GPT geometry\n");

    if (load_pit_for_opts(&d, &o, &pit, raw_pit, err, sizeof(err)) != 0) goto out;

    if (o.mode_pit) {
        if (plan_pit_exact(&pit, &g, &pl, err, sizeof(err)) != 0) goto out;
    } else {
        if (plan_preset(&pit, &g, &o.sizes, &pl, err, sizeof(err)) != 0) goto out;
    }
    pl.pit_from_file = pit_opt_is_file(&o);
    snprintf(pl.pit_source, sizeof(pl.pit_source), "%s",
             pit_opt_is_file(&o) ? o.pit : "device raw PIT (sectors 34-49)");
    memcpy(pl.pit_tag, pit.hdr + 16, 12);
    pl.pit_tag[12] = '\0';

    print_plan(stdout, &pl, o.mode_pit ? NULL : &o.sizes, &g);

    if (dry_run) {
        rc = 0;
        goto out;
    }

    // Build new PIT before touching the disk.
    uint8_t *new_pit = NULL;
    size_t new_pit_len = 0;
    if (plan_build_pit(&pit, &pl, &new_pit, &new_pit_len, err, sizeof(err)) != 0) goto out;

    // Backups first.
    if (o.backup_dir != NULL) {
        if (parse_disk_pit_backup(&d, o.backup_dir, err, sizeof(err)) != 0) {
            free(new_pit);
            goto out;
        }
        fprintf(stdout, "Backed up old PIT and GPT to %s\n", o.backup_dir);
    }

    // Save new PIT file if requested.
    if (o.pit_out != NULL) {
        if (write_file_all(o.pit_out, new_pit, new_pit_len) != 0) {
            err_set(err, sizeof(err), "cannot write %s: %s", o.pit_out, strerror(errno));
            free(new_pit);
            goto out;
        }
        fprintf(stdout, "Saved new PIT: %s (%zu bytes)\n", o.pit_out, new_pit_len);
    }

    // This tool is PIT-aware, not PIT-writing: the PIT is only ever read.
    // The PIT area on the device (sectors 34-49) is never written here, so
    // the stock PIT stays exactly as it is (it was backed up above if a
    // backup directory was given). Only the new GPT is written.
    if (write_gpt(&d, &pl, err, sizeof(err)) != 0) goto out;
    wrote_anything = 1;
    fprintf(stdout, "Wrote new GPT (primary + backup)\n");
    fprintf(stdout, "On-device PIT left untouched (GPT only)\n");
    free(new_pit);

    // Zero metadata/MISC first sectors when their location/size changed.
    for (int i = 0; i < pl.ngpt; i++) {
        const PlanEntry *e = &pl.gpt[i];
        int is_meta = (strcasecmp(e->name, "metadata") == 0);
        int is_misc = (strcasecmp(e->name, "MISC") == 0);
        if (!is_meta && !is_misc) continue;
        int changed = (!e->existed_gpt || e->old_start != e->start || e->old_count != e->count);
        if (!changed) continue;
        if (zero_sectors(&d, e->start, 8, err, sizeof(err)) != 0) goto out;
        fprintf(stdout, "Zeroed first sectors of %s at LBA %llu\n", e->name,
                (unsigned long long)e->start);
    }
    if (disk_sync(&d, err, sizeof(err)) != 0) goto out;

    // Ask the kernel to re-read the partition table. A failure here is not
    // fatal: a reboot into recovery will pick up the new table anyway.
    if (d.is_blk) {
        if (disk_reread(&d) != 0)
            fprintf(stdout, "WARNING: BLKRRPART failed (%s); reboot recovery to reload partitions\n",
                    strerror(errno));
        else
            fprintf(stdout, "Kernel partition table re-read (BLKRRPART) done\n");
    }

    fprintf(stdout, "DONE\n");
    write_result_file(o.result, 1, NULL);
    rc = 0;
    goto out;

out:
    if (rc != 0) {
        char safe_err[512];
        safe_display(err[0] ? err : "failed", safe_err, sizeof(safe_err));
        if (err[0]) fprintf(stdout, "ERROR: %s\n", safe_err);
        fprintf(stderr, "pit-tool: %s\n", safe_err);
        if (!dry_run) write_result_file(o.result, 0, err[0] ? err : "failed");
        (void)wrote_anything;
    }
    plan_free(&pl);
    pit_free(&pit);
    if (d_open) disk_close(&d);
    return rc;
}

// ---------------------------------------------------------------------------
// scan-aroma
// ---------------------------------------------------------------------------

typedef struct {
    char path[256];
    uint64_t size;
} PitFile;

static void aroma_escape(const char *in, char *out, size_t outsz) {
    size_t j = 0;
    for (const unsigned char *p = (const unsigned char *)in; *p && j + 2 < outsz; p++) {
        unsigned char c = *p;
        if (c == '\\') { out[j++] = '\\'; out[j++] = '\\'; }
        else if (c == '"') { out[j++] = '\\'; out[j++] = '"'; }
        else if (c == '\n') { out[j++] = '\\'; out[j++] = 'n'; }
        else if (c == '\t') { out[j++] = '\\'; out[j++] = 't'; }
        else if (c < 0x20) out[j++] = ' ';
        else out[j++] = (char)c;
    }
    out[j] = '\0';
}

static void aroma_display_name(const char *in, char *out, size_t outsz) {
    size_t j = 0;
    for (const unsigned char *p = (const unsigned char *)in; *p && j + 1 < outsz; p++) {
        unsigned char c = *p;
        if (c == '<') out[j++] = '(';
        else if (c == '>') out[j++] = ')';
        else if (c == '\n' || c == '\r' || c == '\t') out[j++] = ' ';
        else if (c < 0x20) continue;
        else out[j++] = (char)c;
    }
    out[j] = '\0';
}

static int cmp_pitfile(const void *a, const void *b) {
    return strcmp(((const PitFile *)a)->path, ((const PitFile *)b)->path);
}

static int has_pit_suffix(const char *name) {
    size_t l = strlen(name);
    return l > 4 && strcasecmp(name + l - 4, ".pit") == 0;
}

// Quick header sanity check so random .pit-named files are not offered.
static int pit_file_looks_valid(const char *path) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return 0;
    struct stat st;
    if (fstat(fd, &st) != 0 || st.st_size < (off_t)PIT_HEADER_SIZE || st.st_size > 65536) {
        close(fd);
        return 0;
    }
    uint8_t hdr[PIT_HEADER_SIZE];
    ssize_t r = read(fd, hdr, sizeof(hdr));
    close(fd);
    if (r != (ssize_t)sizeof(hdr)) return 0;
    if (rd32le(hdr) != PIT_MAGIC) return 0;
    uint32_t n = rd32le(hdr + 4);
    if (n < 1 || n > 256) return 0;
    if ((uint64_t)st.st_size < PIT_HEADER_SIZE + (uint64_t)n * PIT_ENTRY_SIZE) return 0;
    return 1;
}

static void scan_dir_rec(const char *dir, int depth, PitFile *out, int *nout, int maxout,
                         int *visited) {
    if (depth < 0 || *nout >= maxout || *visited > 2000) return;
    DIR *dh = opendir(dir);
    if (dh == NULL) return;
    struct dirent *de;
    while ((de = readdir(dh)) != NULL) {
        if (++(*visited) > 2000) break;
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) continue;
        char full[512];
        int n = snprintf(full, sizeof(full), "%s/%s", dir, de->d_name);
        if (n <= 0 || (size_t)n >= sizeof(full)) continue;
        struct stat st;
        if (stat(full, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) {
            if (depth > 0 && de->d_name[0] != '.')  // skip hidden dirs (e.g. .android_secure)
                scan_dir_rec(full, depth - 1, out, nout, maxout, visited);
        } else if (S_ISREG(st.st_mode) && has_pit_suffix(de->d_name)) {
            if (st.st_size < (off_t)PIT_HEADER_SIZE || st.st_size > 65536) continue;
            if (strlen(full) > 200) continue;
            if (!pit_file_looks_valid(full)) continue;
            int dup = 0;
            for (int i = 0; i < *nout; i++)
                if (strcmp(out[i].path, full) == 0) { dup = 1; break; }
            if (dup) continue;
            snprintf(out[*nout].path, sizeof(out[*nout].path), "%s", full);
            out[*nout].size = (uint64_t)st.st_size;
            (*nout)++;
            if (*nout >= maxout) break;
        }
    }
    closedir(dh);
}

static int cmd_scan_aroma(int argc, char **argv) {
    const char *propfile = "pitlist.prop";
    const char *dirs[16];
    int ndirs = 0;
    int include_device = 0;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--prop") == 0 && i + 1 < argc) {
            propfile = argv[++i];
        } else if (strcmp(argv[i], "--dir") == 0 && i + 1 < argc) {
            if (ndirs < 16) dirs[ndirs++] = argv[++i];
            else i++;
        } else if (strcmp(argv[i], "--include-device") == 0) {
            include_device = 1;
        } else {
            fprintf(stderr, "pit-tool scan-aroma: unknown argument %s\n", argv[i]);
            return 2;
        }
    }
    // The bundled set now holds 34 PITs; the scan array must not truncate
    // them (it used to cap at 32 and silently dropped the last files).
    enum { SCAN_MAX_PITS = 96 };
    PitFile found[SCAN_MAX_PITS];
    int nfound = 0;
    int visited = 0;
    for (int i = 0; i < ndirs && nfound < SCAN_MAX_PITS; i++)
        scan_dir_rec(dirs[i], 2, found, &nfound, SCAN_MAX_PITS, &visited);
    qsort(found, (size_t)nfound, sizeof(PitFile), cmp_pitfile);

    int total = nfound + (include_device ? 1 : 0);
    printf("setvar(\"pitcount\",\"%d\");\n", nfound);
    if (total == 0) {
        printf("alert(\"No PIT files found\",\"No .pit files were found in storage. "
               "Copy a .pit file to internal storage or SD card and try again.\",\"@alert\");\n");
        return 0;
    }
    char esc_prop[128];
    aroma_escape(propfile, esc_prop, sizeof(esc_prop));
    printf("selectbox(\"Select PIT source\",\"Choose the PIT used as the layout base. "
           "The device PIT is the current raw PIT area (sectors 34-49).\",\"@personalize\",\"%s\",\n",
           esc_prop);
    int idx = 0;
    if (include_device) {
        printf("  \"Device PIT (current)\",\"Use the PIT currently stored on the device\",%d%s\n",
               idx == 0 ? 1 : 0, (idx + 1 == total) ? "" : ",");
        idx++;
    }
    for (int i = 0; i < nfound; i++) {
        char disp[256];
        aroma_display_name(found[i].path, disp, sizeof(disp));
        char desc[64];
        snprintf(desc, sizeof(desc), "PIT file, %llu bytes", (unsigned long long)found[i].size);
        char edisp[512], edesc[128];
        aroma_escape(disp, edisp, sizeof(edisp));
        aroma_escape(desc, edesc, sizeof(edesc));
        printf("  \"%s\",\"%s\",%d%s\n", edisp, edesc, idx == 0 ? 1 : 0,
               idx + 1 == total ? "" : ",");
        idx++;
    }
    printf(");\n");
    idx = 0;
    if (include_device) {
        printf("if prop(\"%s\",\"selected.0\")==\"1\" then\n", esc_prop);
        printf("  setvar(\"pitfile\",\"\");\n");
        printf("endif;\n");
        idx = 1;
    }
    for (int i = 0; i < nfound; i++) {
        char epath[512];
        aroma_escape(found[i].path, epath, sizeof(epath));
        printf("if prop(\"%s\",\"selected.0\")==\"%d\" then\n", esc_prop, idx + i + 1);
        printf("  setvar(\"pitfile\",\"%s\");\n", epath);
        printf("endif;\n");
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Backup directory selection for the Aroma installer
// ---------------------------------------------------------------------------

// Return 1 if path resolves to a real mounted filesystem (not a bare directory
// on rootfs, e.g. an empty /sdcard1 mountpoint with no SD card inserted).
static int proc_mounts_lookup(const char *path, char *fstype, size_t fstype_sz, int *is_ro) {
    char rp[PATH_MAX];
    if (realpath(path, rp) == NULL) return 0;
    FILE *f = fopen("/proc/mounts", "r");
    if (f == NULL) return 0;
    char best_mp[PATH_MAX] = "";
    size_t best_len = 0;
    char best_fst[64] = "";
    int best_ro = 0;
    char line[1200];
    while (fgets(line, sizeof(line), f) != NULL) {
        char dev[256], mp_esc[512], fst[64], opts[256];
        if (sscanf(line, "%255s %511s %63s %255s", dev, mp_esc, fst, opts) != 4) continue;
        char mp[PATH_MAX];
        size_t j = 0;
        for (size_t i = 0; mp_esc[i] && j + 1 < sizeof(mp); i++) {
            if (mp_esc[i] == '\\' && mp_esc[i + 1] >= '0' && mp_esc[i + 1] <= '7' &&
                mp_esc[i + 2] >= '0' && mp_esc[i + 2] <= '7' &&
                mp_esc[i + 3] >= '0' && mp_esc[i + 3] <= '7') {
                mp[j++] = (char)(((mp_esc[i + 1] - '0') << 6) |
                                 ((mp_esc[i + 2] - '0') << 3) | (mp_esc[i + 3] - '0'));
                i += 3;
            } else {
                mp[j++] = mp_esc[i];
            }
        }
        mp[j] = '\0';
        size_t mplen = strlen(mp);
        if (mplen == 0) continue;
        int match;
        if (strcmp(mp, "/") == 0) match = 1;
        else match = (strncmp(rp, mp, mplen) == 0 && (rp[mplen] == '\0' || rp[mplen] == '/'));
        if (!match) continue;
        if (mplen > best_len) {
            best_len = mplen;
            snprintf(best_mp, sizeof(best_mp), "%s", mp);
            snprintf(best_fst, sizeof(best_fst), "%s", fst);
            best_ro = (strncmp(opts, "ro", 2) == 0 && (opts[2] == '\0' || opts[2] == ','));
        }
    }
    fclose(f);
    if (best_len == 0 || strcmp(best_mp, "/") == 0) return 0;
    if (strcmp(best_fst, "rootfs") == 0) return 0;
    if (fstype != NULL) snprintf(fstype, fstype_sz, "%s", best_fst);
    if (is_ro != NULL) *is_ro = best_ro;
    return 1;
}

static int dir_writable(const char *dir) {
    char p[PATH_MAX];
    int n = snprintf(p, sizeof(p), "%s/.pit-tool-wtest-%d", dir, (int)getpid());
    if (n <= 0 || (size_t)n >= sizeof(p)) return 0;
    int fd = open(p, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
    if (fd < 0) return 0;
    ssize_t w = write(fd, "ok", 2);
    close(fd);
    unlink(p);
    return w == 2;
}

static int cmd_choose_backup(int argc, char **argv) {
    (void)argc;
    (void)argv;
    static const struct {
        const char *path;
        const char *note;
    } cands[] = {
        {"/sdcard1", "External SD card. This storage survives formatting Data."},
        {"/external_sd", "External SD card. This storage survives formatting Data."},
        {"/usb-otg", "USB OTG storage. This storage survives formatting Data."},
        {"/sdcard", "Internal storage (/sdcard). WARNING: it is on the DATA partition and "
                    "will be ERASED when you format Data. Copy the backup to a microSD "
                    "card or a PC before formatting."},
        {"/tmp", "Volatile RAM (/tmp). WARNING: it will be LOST when you reboot. Copy the "
                 "backup off the device before rebooting."},
    };
    const char *chosen = NULL;
    const char *note = NULL;
    for (size_t i = 0; i < sizeof(cands) / sizeof(cands[0]); i++) {
        char fst[64];
        int is_ro = 0;
        if (!proc_mounts_lookup(cands[i].path, fst, sizeof(fst), &is_ro)) continue;
        if (is_ro) continue;
        if (!dir_writable(cands[i].path)) continue;
        chosen = cands[i].path;
        note = cands[i].note;
        break;
    }
    if (chosen == NULL) {
        chosen = "/tmp";
        note = "Volatile RAM (/tmp). WARNING: it will be LOST when you reboot. Copy the "
               "backup off the device before rebooting.";
    }
    char bdir[512], pout[512], eb[1024], ep[1024], en[1024];
    snprintf(bdir, sizeof(bdir), "%s/pit-backup", chosen);
    snprintf(pout, sizeof(pout), "%s/pit-backup/new-layout.pit", chosen);
    aroma_escape(bdir, eb, sizeof(eb));
    aroma_escape(pout, ep, sizeof(ep));
    aroma_escape(note, en, sizeof(en));
    printf("setvar(\"backup_dir\",\"%s\");\n", eb);
    printf("setvar(\"pit_out\",\"%s\");\n", ep);
    printf("setvar(\"backup_note\",\"%s\");\n", en);
    return 0;
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------

int main(int argc, char **argv) {
    if (argc < 2) {
        usage(stderr);
        return 2;
    }
    const char *cmd = argv[1];
    if (strcmp(cmd, "info") == 0) return cmd_info(argc, argv);
    if (strcmp(cmd, "gpt-info") == 0) return cmd_gpt_info(argc, argv);
    if (strcmp(cmd, "probe") == 0) return cmd_probe(argc, argv);
    if (strcmp(cmd, "plan") == 0) return cmd_apply(argc, argv, 1);
    if (strcmp(cmd, "apply") == 0) return cmd_apply(argc, argv, 0);
    if (strcmp(cmd, "scan-aroma") == 0) return cmd_scan_aroma(argc, argv);
    if (strcmp(cmd, "choose-backup") == 0) return cmd_choose_backup(argc, argv);
    if (strcmp(cmd, "help") == 0 || strcmp(cmd, "--help") == 0 || strcmp(cmd, "-h") == 0) {
        usage(stdout);
        return 0;
    }
    fprintf(stderr, "pit-tool: unknown command %s\n", cmd);
    usage(stderr);
    return 2;
}
