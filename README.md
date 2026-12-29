# Universal7870 PIT-aware repartition (Aroma Installer)

A TWRP/Aroma flashable zip for Samsung Exynos 7870 devices that rebuilds the
GPT partition table from a **PIT file** (the on-device PIT area or a `.pit`
file on storage) or from preset/custom sizes, using a custom static arm64
`pit-tool`.

It reuses the original
[Exynos7870-labs/universal_repartition_script7870](https://github.com/Exynos7870-labs/universal_repartition_script7870)
repartition values and its 32-bit `update-binary` to execute the
`updater-script`, but the layout is planned and written by `pit-tool`:

* `update-binary` is a custom-built static arm64 Aroma Installer (built from
  source in `src/aroma-installer`) and provides the GUI.
* `update-binary-installer` is the original universal7870 AOSP updater
  (32-bit static) that runs `META-INF/com/google/android/updater-script`.
* `pit-tool` is a static arm64 helper that reads the PIT/GPT, builds the new
  GPT/PIT, backs up the old ones and writes the new table.

## What it does NOT do

* It does **not** format or erase any partition.
* It does **not** unmount `/data`, `/sdcard` or `/sdcard1` (the zip, logs and
  backup destination live there).
* It only unmounts `/system`, `/vendor`, `/cache`, `/odm`, `/metadata`.

After writing, you must reboot to recovery so the kernel reloads the partition
table, then format CACHE, SYSTEM, VENDOR, ODM/OMR (if present) and DATA in
TWRP before flashing a ROM.

## Flow (Aroma UI)

1. Extracts `pit-tool` from the zip to `/tmp/aroma/pit-tool`.
2. Probes `/dev/block/mmcblk0` (GPT + on-device PIT) read-only and shows the
   detected layout.
3. Scans storage (depth 2) for `.pit` files and lets you choose the PIT
   source: the device PIT area (sectors 34-49) or a `.pit` file.
4. Lets you choose the layout mode:
   * **Preset** (default): SYSTEM 4096 MiB, VENDOR 512 MiB, CACHE 64 MiB,
     metadata 64 MiB, MISC 8 MiB, ODM 128 MiB (only if the PIT has ODM),
     HIDDEN dropped, USERDATA gets the rest.
   * **Custom sizes**: pick sizes for SYSTEM, VENDOR, CACHE, metadata, MISC
     and ODM.
   * **PIT layout (exact)**: recreate the GPT layout stored in the chosen PIT
     exactly.
5. Optionally writes the new PIT into the device PIT area (sectors 34-49).
   When unchecked, only the GPT is written.
6. Shows the planned partition table (read-only `pit-tool plan`), picks a
   backup destination and writes `/tmp/aroma/apply.prop`.
7. Runs `updater-script` through `update-binary-installer`, which calls
   `pit-tool apply`:
   * backs up the old PIT (`pit-old.bin`) and old GPT
     (`gpt-primary-old.bin`, `gpt-backup-old.bin`) into
     `<storage>/pit-backup/`;
   * saves the new PIT as `<storage>/pit-backup/new-layout.pit`;
   * optionally zeroes and writes the new PIT area (LBA 34);
   * writes the new primary and backup GPT;
   * zeroes the first 8 sectors of metadata/MISC when new, moved or resized;
   * writes `/tmp/aroma/pit-tool-result` (`status=ok` or
     `status=fail` + `error=...`).
8. Shows the result; optionally reboots to recovery.

Backup destination is chosen automatically: first writable mounted storage
from `/sdcard1` (external SD, survives formatting), `/external_sd`,
`/usb-otg`, `/sdcard` (internal, erased with Data — warning shown), `/tmp`
(volatile — warning shown).

## Files in the zip

```
META-INF/com/google/android/update-binary            arm64 static Aroma Installer
META-INF/com/google/android/update-binary-installer  arm/32 static AOSP updater
META-INF/com/google/android/updater-script           runs pit-tool apply
META-INF/com/google/android/aroma-config             Aroma UI script
META-INF/com/google/android/aroma/...                theme, icons, fonts
pit-tool                                             arm64 static helper
```

## Building

Sources:

* `pit-tool`: `src/pit-tool/pit_tool.c` (soong module in
  `src/pit-tool/Android.bp`, name `pit-tool`)
* Aroma Installer 2.70RC2: `src/aroma-installer` (upstream
  [amarullz/aroma-installer](https://github.com/amarullz/aroma-installer),
  Apache-2.0, see `src/aroma-installer/README`; soong module in
  `src/aroma-installer/Android.bp`, name `aroma_installer`, built as a static
  arm64 executable)

Both `src/pit-tool` and `src/aroma-installer` are meant to be dropped into an
AOSP/LineageOS source tree (`external/pit-tool`, `external/aroma-installer`)
and built there with `m pit-tool` / `m aroma_installer` from the aarch64
clang toolchain.

The prebuilt binaries in this directory are the static aarch64 executables
from the tested build (stripped). The branch root itself is the flashable
directory tree: zip `META-INF` and `pit-tool` directly, or run:

```
./build.sh
```

It strips the arm64 binaries and writes
`universal7870_pit_repartition_aroma.zip`.

## pit-tool CLI

```
pit-tool probe --disk DEV [--pit FILE] --out PROPFILE
pit-tool plan  --disk DEV [--pit FILE] --mode preset|pit
               [--system-mib N] [--vendor-mib N] [--cache-mib N]
               [--metadata-mib N] [--misc-mib N] [--odm-mib N]
pit-tool apply --disk DEV [--pit FILE] --mode preset|pit [sizes...]
               [--write-pit [0|1]] [--pit-out FILE] [--backup-dir DIR]
               [--result FILE]
pit-tool scan-aroma [--prop NAME] [--include-device] --dir DIR...
pit-tool choose-backup
```

`--pit` with an empty value means the device raw PIT area (sectors 34-49).
`scan-aroma` and `choose-backup` print ready-to-eval Aroma edify snippets.
