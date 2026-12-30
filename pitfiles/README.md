# Bundled stock PIT files

These are Samsung stock PIT images for Exynos 7870 devices, shipped inside the
installer zip (`pitfiles/`) as **reference layouts**.

At install time the Aroma script extracts them to `/tmp/aroma/` and the
`.pit` scan finds them next to any `.pit` files already on your storage
(`/sdcard`, `/sdcard1`, `/external_sd`, `/usb-otg`). The preferred layout
source is always the PIT area stored on the device (sectors 34-49); a bundled
PIT is only used when you pick it explicitly (e.g. the on-device PIT was
wiped or belongs to another device).

**These files are never written to the device PIT area.** The installer is
PIT-aware only: the PIT is read to derive the layout, the old PIT is backed
up, and only the new GPT is written to the device. There is no option (in the
Aroma UI or in `pit-tool apply`) that writes a PIT to the device.

## Bundled

| PIT file | Size | Entries | PIT tag | Models (device codename) | sha256 |
|---|---|---|---|---|---|
| `A3Y17LTE_EUR_OPEN.pit` | 3996 B | 28 | `LSI7880` | SM-A320F / A320FL / A320Y (a3y17lte) | `81ae9524ec3f947d4797c9ac04355fc34b254e5264b4755c48237cf42ee0964f` |
| `J7Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | SM-J730F / J730G / J730GM (j7y17lte) | `9749a6850bd8f8fe82c891a4f3e4403dc00dcbe421ec56b237b0b4c698d03427` |
| `J7VELTE_SEA_OPEN.pit` | 4128 B | 29 | `LSI7870` | SM-J701F / J701M / J701MT (j7velte) | `18ae21c22b508e4d579e2c20527be2dd5fb1aa83dc6b52cc367eb3039e0a98f1` |

* **LSI7880 vs LSI7870** – the genuine A3 2017 (a3y17lte) stock PIT carries
  the header tag `LSI7880`, not `LSI7870` (Samsung shipped the A3/A5 2017
  family with the 7880 PIT template). `pit-tool` accepts both tags for this
  installer (and reports the real tag in `probe`, property `pit_tag`), and
  still refuses any other tag.
* A3 PIT layout: 24 GPT entries (SYSTEM 8192000 sectors, RADIO 92160,
  STEADY 2048, no ECT and no NAD_FW), 4 raw entries (BOOTLOADER CM PIT
  MD5HDR).
* J7 PIT layout: 25 GPT entries (SYSTEM 6291456 sectors, RADIO 180224,
  STEADY 8192, HIDDEN 204800, NAD_FW 40960), 4 raw entries (BOOTLOADER CM
  ECT PIT MD5HDR).

## Devices and their stock PIT names (not bundled)

These Exynos 7870 devices are the ones covered by the upstream
Astrako/Exynos7870-labs repartitioners. The PIT file names below are known,
but the files themselves could not be downloaded (firmware sites that host
them are behind logins/paywalls, see the notes at the bottom):

| Device | Codename | Models | Stock PIT file | Bundled? |
|---|---|---|---|---|
| Galaxy J7 Pro | j7y17lte | SM-J730F / J730G | `J7Y17LTE_EUR_OPEN.pit` | yes |
| Galaxy J7 Pro (dual) | j7y17lte | SM-J730FM / J730GM | `J7Y17LTE_EUR_OPENM.pit` | no |
| Galaxy J7 Pro (Korea) | j7y17lte | SM-J730K | `J7Y17LTE_KOR_OPEN.pit` | no |
| Galaxy J7 Core | j7velte | SM-J701F / J701M / J701MT | `J7VELTE_SEA_OPEN.pit` | yes |
| Galaxy J6 | j6lte | SM-J600F / J600FN | `J6LTE_CIS_SER.pit` | no |
| Galaxy J6 (dual, OMR) | j6lte | SM-J600G / J600GT | `J6LTE_CIS_SER_OMR50M.pit` | no |
| Galaxy J5 Pro | j5y17lte | SM-J530F / J530FM / J530Y / J530YM | `J5Y17LTE_EUR_OPEN.pit` | no |
| Galaxy J5 Pro (dual, hidden 250M) | j5y17lte | SM-J530G / J530GM | `J5Y17LTE_EUR_OPEN_HIDDEN250M.pit` | no |
| Galaxy J5 Pro (Korea) | j5y17lte | SM-J530K / J530L / J530S | `J5Y17LTE_KOR_OPEN.pit` | no |
| Galaxy A6 | a6lte | SM-A600F / A600FN | `A6LTE_EUR_OPEN.pit` | no |
| Galaxy A3 2017 | a3y17lte | SM-A320F / A320FL / A320Y | `A3Y17LTE_EUR_OPEN.pit` | yes |
| Galaxy Tab A 10.1 (2016) Wi-Fi | gtaxlwifi | SM-T580 | `GTAXLWIFI_EUR_OPEN.pit` | no |
| Galaxy Tab A 10.1 (2016) LTE | gtaxllte | SM-T585 / T587 | `GTAXLLTE_EUR_OPEN.pit` | no |
| Galaxy Tab A 10.1 S Pen | gtanotexlwifi | SM-P580 | `GTANOTEXLWIFI_KOR_OPEN.pit` | no |
| Galaxy Tab A 10.1 S Pen LTE | gtanotexllte | SM-P585 | `GTANOTEXLLTE_KOR_OPEN_HIDDEN200M.pit` | no |
| Galaxy J7 2016 | j7xelte | SM-J710F | `J7XELTE_EUR_OPEN.pit` | no |
| Galaxy J5 2016 | j5xnlte | SM-J510F | `J5XNLTE_EUR_OPEN.pit` | no |
| Galaxy A3 2016 | a3xelte | SM-A310F | `A3XELTE_EUR_OPEN.pit` | no |
| Galaxy A5 2017 | a5y17lte | SM-A520F | `A5Y17LTE_EUR_OPEN.pit` | no |
| Galaxy A7 2017 | a7y17lte | SM-A720F | `A7Y17LTE_EUR_OPEN_HIDDEN200M.pit` | no |
| Galaxy J7 Prime | on7xreflte | SM-G610F | `ON7XELTE_SWA_OPEN.pit` | no |
| Galaxy J7 Prime (2018) | on7xreflte | SM-G611F | `ON7XELTE_SWA_OPEN.pit` | no |
| Galaxy Tab A 8.0 (2017) | gtaxl | SM-T380 / T385 | `GTAXL*_*.pit` (region dependent) | no |

If you own one of the "no" devices, the layout comes from the PIT area stored
on your own phone (sectors 34-49), which is what the installer uses by
default, so nothing is missing for repartitioning. A stock `.pit` file is only
useful as a reference when the on-device PIT is unreadable.

## Provenance

* `A3Y17LTE_EUR_OPEN.pit`, `J7Y17LTE_EUR_OPEN.pit`,
  `J7VELTE_SEA_OPEN.pit`: AndroidFileHost, collection `GonicTEAM PIT files`
  (https://androidfilehost.com/?flid=321468&w=files), file ids 17248734326145705445
  (A3Y17LTE), 17248734326145705440 (J7Y17LTE), 17248734326145705437 (J7VELTE).
  The file names match the stock Samsung PIT names for a3y17lte, j7y17lte and
  j7velte; sizes and `pit-tool info` dumps match those models (SYSTEM 8192000
  sectors for a3y17lte, SYSTEM 6291456 sectors for the J7s).
* The A3/A5 2017 PIT tag `LSI7880` matches the analysis of
  `A3Y17LTE_EUR_OPEN.pit` on XDA (`magic 0x12349876`, 28 entries, tag
  `LSI7870` + `880` in the 12-byte tag field) — the PIT tool reads the first
  7 characters of the tag field as the platform family.

## Where the missing PITs could not be fetched

Attempted and unavailable (all login/paywall gated or MEGA-only):

* `gsm-firmware.com` file pages (e.g. id 17048 = `GTAXLWIFI_EUR_OPEN.pit`):
  the download button leads to a login wall.
* `service-gsm.net` (`SM-J530F_J5Y17LTE_EUR_OPEN.pit.7z`): paid membership.
* `sfirmware.com` / `samfw.com` / `firmwarefile.com` / `firmwaredrive.com`:
  firmware bundles only, no standalone PIT; mediafire links return 403,
  Cloudflare blocks curl.
* `full-repair-firmware.com` PIT pages: links are MEGA only, and the MEGA
  API returns empty for those links.
* GitHub searches (`samsung_pit_files`, `PitParser`, device/firmware dumps of
  the Exynos7870-labs org): only KLTE (Galaxy Note 4) PITs, no 7870 PITs.

If you have a genuine stock `.pit` for one of the "no" rows, drop it into
this folder (or onto your storage before flashing) and `scan-aroma` will
pick it up automatically — no code change needed.