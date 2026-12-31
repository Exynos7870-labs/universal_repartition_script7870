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
* It **never** writes the PIT area stored on the device (sectors 34-49).
  This is a PIT-**aware** repartitioner only: the PIT is read to derive the
  layout, the old PIT is backed up to `pit-old.bin`, and only the new GPT
  is written. There is no "write PIT" option in the UI or in `pit-tool apply`.
* It does **not** unmount `/data`, `/sdcard` or `/sdcard1` (the zip, logs and
  backup destination live there).
* It only unmounts `/system`, `/vendor`, `/cache`, `/odm`, `/metadata`.

After writing, you must reboot to recovery so the kernel reloads the partition
table, then format CACHE, SYSTEM, VENDOR, ODM/OMR (if present) and DATA in
TWRP before flashing a ROM.

## Flow (Aroma UI)

1. Extracts `pit-tool` from the zip to `/tmp/aroma/pit-tool` and the bundled
   stock PIT files from `pitfiles/` to `/tmp/aroma/*.pit`.
2. Probes `/dev/block/mmcblk0` (GPT + on-device PIT) read-only and shows the
   detected layout. If the on-device PIT area is unreadable or missing, the
   installer no longer aborts: it warns and lets you pick a `.pit` file in
   step 3 (the bundled ones are offered from `/tmp/aroma`).
3. Scans storage (depth 2) for `.pit` files and lets you choose the PIT
   source: the device PIT area (sectors 34-49, only offered when it is
   readable) or a `.pit` file.
4. Lets you choose the layout mode:
   * **Preset** (default): SYSTEM 4096 MiB, VENDOR 512 MiB, CACHE 64 MiB,
     metadata 64 MiB, MISC 8 MiB, ODM 128 MiB (only if the PIT has ODM),
     HIDDEN dropped, USERDATA gets the rest.
   * **Custom sizes**: pick sizes for SYSTEM, VENDOR, CACHE, metadata, MISC
     and ODM.
   * **PIT layout (exact)**: recreate the GPT layout stored in the chosen PIT
     exactly.
5. **Never writes** the PIT into the device PIT area (sectors 34-49). Only
   the new GPT is written; the on-device PIT stays byte-for-byte as it is.
   There is no checkbox for it — the option does not exist.
6. Shows the planned partition table (read-only `pit-tool plan`), picks a
   backup destination and writes `/tmp/aroma/apply.prop`.
7. Runs `updater-script` through `update-binary-installer`, which calls
   `pit-tool apply`:
   * backs up the old PIT (`pit-old.bin`) and old GPT
     (`gpt-primary-old.bin`, `gpt-backup-old.bin`) into
     `<storage>/pit-backup/`;
   * saves the new PIT as `<storage>/pit-backup/new-layout.pit`;
   * writes the new primary and backup GPT (`On-device PIT left untouched
     (GPT only)` — the PIT area is never written);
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
META-INF/com/google/android/aroma/...                theme, icons, fonts,
                                                     pit_aroma_splash.png (splash)
pit-tool                                             arm64 static helper
pitfiles/*.pit (59 files)                            stock PITs of the 19
                                                     supported device
                                                     families
                                                     (A320/A600/G610/J530/
                                                     J600/J701/J710/J730/
                                                     T580/T585/GTANOTEX/
                                                     GTACTIVE2/GTAXLAD/DEGAS/
                                                     ON7XREF/M10LTE/J7TOP/
                                                     J7DUOLTE/A3XPREMIUMLTE)
                                                     plus the forty CSC PIT
                                                     variants
pitfiles/README.md                                   PIT provenance + device table
```

## Splash

`aroma/pit_aroma_splash.png` (480x250 RGBA) is the launch splash shown for
2 s: "universal exynos7870 pit-aroma" in the ICS accent blue (#33B5E5) on a
dark background, with the single tagline line "PIT-aware repartition for
Exynos 7870 devices" (the earlier two-line tagline was dropped). It is
generated by `tools/make_splash.py` (`python3 tools/make_splash.py out.png`,
needs Pillow), which reproduces the shipped PNG pixel-for-pixel.

## Bundled PIT files

See `pitfiles/README.md`: the 19 stock PITs of the supported device families
(A320, A600, G610, J530, J600, J701, J710, J730, T580, T585 and the S-Pen Tab A
10.1 2016 family P580/P583/P585/P585M/P585Y/P585N0/P587/P588C, `GTANOTEX*`;
Tab Active 2 T390/T395/T395C/T395N/T397U, `GTACTIVE2*`; Tab Advanced 2 T583,
`GTAXLAD*`; Tab A 7.0 (2018) T230NZ/T230NW, `DEGAS*`; J7 Prime 2 / On7 Prime
2018 G611F/FF/K/L/M/MT/S, `ON7XREF*`; Galaxy M10 M105F/G/M/Y, `M10LTE*`;
Galaxy J7 2018 / J7 Top / J7 Star J737A/T/T1/U/V/R4/S/VPP + S757BL, `J7TOP*`;
Galaxy J7 Duo / Wide 2 J720F/J720M, `J7DUOLTE*`; Galaxy Feel SC-04J,
`A3XPREMIUMLTE*`), the forty CSC PIT variants (the twenty-one of the original
families:
J7Y17LTE_EUR_OPENM, J5Y17LTE_EUR_OPEN_J530FM,
J5Y17LTE_LTN_OPEN, J5Y17LTE_LTN_OPENM, J6LTE_CIS_SER_OMR50M,
J6LTE_CIS_SER_ODM240M_HIDDEN100M, A6LTE_LTN_OPEN_OMR80M,
ON7XELTE_LTN_OPEN_HIDDEN200M, J7Y17LTE_LTN_OPEN,
J5Y17LTE_EUR_OPEN_HIDDEN250M, GTAXLWIFI_CHN_OPEN, GTAXLLTE_KOR_OPEN,
GTAXLLTE_CHN_OPEN, A6LTE_KOR_SINGLE, ON7XELTE_KOR_SKT,
J7Y17LTE_KOR_OPEN, J5Y17LTE_KOR_OPEN, J6LTE_KOR_LGT, J6LTE_KOR_OPEN,
J6LTE_LTN_OPEN, ON7XELTE_LTN_OPEN; the five extra S-Pen templates:
GTANOTEXLLTE_KOR_OPEN_HIDDEN200M, GTANOTEXLLTE_KOR_OPEN_HIDDEN60M,
GTANOTEXLWIFI_KOR_OPEN, GTANOTEXLLTE_CHN_OPEN, GTANOTEXLWIFI_CHN_OPEN; and the
fourteen variants of the added families: GTACTIVE2WIFI_EUR_OPEN,
GTACTIVE2LTE_KOR_OPEN, GTACTIVE2LTE_USA_OPEN, DEGAS2WIFI_CHN_BMW,
ON7XREFLTE_KOR_OPEN, ON7XREFLTE_LTN_OPEN_HIDDEN150M, M10LTE_MEA_OPEN,
J7TOPLTE_USA_ATT, J7TOPLTE_USA_OPEN, J7TOPLTE_KOR_SKT, J7TOPELTE_USA_SPR,
J7TOPELTE_USA_USC, J7TOPELTE_USA_VZW, J7DUOLTE_SWA_OPEN_OMR80M), the
CSC sweep results per model, their sha256 sums, the source
firmware/CSC/build for each and the bootloader-prefix table.
PIT files are reference layouts only; the layout used for repartitioning is the
PIT area stored on your device unless you deliberately pick a `.pit` file.

Fifty-two of the fifty-nine stock PITs are tagged `LSI7870`; the other seven
are tagged `LSI7880` (the A3 (2017) board template reused by the Galaxy A3
(2017) `a3y17lte`, Galaxy Feel `A3XPREMIUMLTE`, Galaxy J7 Duo / Wide 2
`J7DUOLTE`, and the US carrier boards of the J7 2018 `J7TOPELTE`). `pit-tool`
accepts `LSI7870` and `LSI7880`, refuses any other tag, and reports the real
tag in `probe` as the `pit_tag` property.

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

The prebuilt binaries in this directory are static aarch64 executables
(stripped). `update-binary` / `update-binary-installer` are the AOSP bionic
builds. The checked-in `pit-tool` was rebuilt from the current
`src/pit-tool/pit_tool.c` with zig (no NDK toolchain available):

```
zig cc -target aarch64-linux-musl -O2 -static -s \
  -D_FILE_OFFSET_BITS=64 src/pit-tool/pit_tool.c -o pit-tool
```

It is a fully static AArch64 ELF (no interpreter, no dynamic section) and is
behaviourally identical to the host build of the same source, which was used
for the probe/plan/apply tests. If you have an AOSP/LineageOS tree, `m
pit-tool` produces the bionic build instead — both are fine.

The branch root itself is the flashable directory tree: zip `META-INF` and
`pit-tool` directly, or run:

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
               [--pit-out FILE] [--backup-dir DIR] [--result FILE]
pit-tool scan-aroma [--prop NAME] [--include-device] --dir DIR...
pit-tool choose-backup
```

`--pit` with an empty value means the device raw PIT area (sectors 34-49).
`scan-aroma` and `choose-backup` print ready-to-eval Aroma edify snippets.

`pit-tool apply` never writes the PIT area: the PIT is read (device sectors
34-49 or `--pit FILE`) to build the layout, the old PIT/GPT are backed up to
`--backup-dir`, the new PIT is saved as a reference file with `--pit-out`,
and only the new GPT is written to the disk.

`probe` properties: `status`, `error`, `gpt_valid`, `gpt_partitions`,
`gpt_dup_names`, `pit_valid`, `error_pit`, `pit_source`, `pit_path`,
`pit_entries`, `pit_gpt_entries`, `pit_raw_entries`, `pit_tag_ok`,
`pit_tag` (`LSI7870` or `LSI7880`), `has_*` for each partition.
