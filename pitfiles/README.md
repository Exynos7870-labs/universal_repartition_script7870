# Bundled stock PIT files

These are Samsung **stock PIT images** pulled out of the official firmware
(CSC archive) of the Exynos 7870 devices this installer supports, shipped
inside the zip (`pitfiles/`) as **reference layouts**.

At install time the Aroma script extracts all 12 of them to `/tmp/aroma/` and
the `.pit` scan finds them next to any `.pit` files already on your storage
(`/sdcard`, `/sdcard1`, `/external_sd`, `/usb-otg`). The preferred layout
source is always the PIT area stored on the device (sectors 34-49); a bundled
PIT is only used when you pick it explicitly (e.g. the on-device PIT was
wiped or belongs to another device).

**These files are never written to the device PIT area.** The installer is
PIT-aware only: the PIT is read to derive the layout, the old PIT is backed
up, and only the new GPT is written to the device. There is no option (in the
Aroma UI or in `pit-tool apply`) that writes a PIT to the device.

## Bundled (12 files)

| PIT file | Size | Entries | PIT tag | Models (device codename) | sha256 |
|---|---|---|---|---|---|
| `A3XELTE_EUR_OPEN.pit` | 3864 B | 27 | `LSI7580` | SM-A310F (a3xelte) | `7ff4a42cc86cfb571478c4cf95138515c4495306725a786367dbfedf120de7db` |
| `A3Y17LTE_EUR_OPEN.pit` | 3996 B | 28 | `LSI7880` | SM-A320F / A320FL / A320Y (a3y17lte) | `81ae9524ec3f947d4797c9ac04355fc34b254e5264b4755c48237cf42ee0964f` |
| `A5Y17LTE_EUR_OPEN.pit` | 4260 B | 30 | `LSI7880` | SM-A520F / A520FL / A520FD (a5y17lte) | `868d596a03ed82a7557f0564a1e3b81cc9f0179a3f50f7ca4985cc11e87cf21a` |
| `A6LTE_EUR_OPEN.pit` | 4648 B | 31 | `LSI7870` | SM-A600F / A600FN (a6lte) | `2e5be52f55c5d993019246bd1e02720d6edd71454e5935c3cfdbbeb0642b6998` |
| `A7Y17LTE_EUR_OPEN_HIDDEN200M.pit` | 4260 B | 30 | `LSI7880` | SM-A720F / A720FL / A720FD (a7y17lte) | `1d95dd2f2ef3ef063c97c0d91fb030ce234ef9155273fa91101c30ede939cec8` |
| `J5XNLTE_EUR_OPEN.pit` | 4508 B | 32 | `MSM8916` | SM-J510F / J510FN / J510GN (j5xnlte) | `d6d14149b10b2a32835449840b3bf2f0da61e906f3462969bc7f78ec66c23bf1` |
| `J5Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | SM-J530F / J530FM / J530Y / J530YM (j5y17lte) | `6a0d12f6b421939337f5c65ac7cf33b7a6d73cf38161283c97385d9094054766` |
| `J6LTE_CIS_SER.pit` | 4648 B | 31 | `LSI7870` | SM-J600F / J600FN (j6lte) | `c092c45045bae2eab186758c3110902d2c3d96fc78fc790dabddadd6d6aa9029` |
| `J7VELTE_SEA_OPEN.pit` | 4128 B | 29 | `LSI7870` | SM-J701F / J701M / J701MT (j7velte) | `18ae21c22b508e4d579e2c20527be2dd5fb1aa83dc6b52cc367eb3039e0a98f1` |
| `J7XELTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | SM-J710F (j7xelte) | `07c09ce53e389129dbb6e68a54d3b3735854bd9533759bb3444416e22f30ee42` |
| `J7Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | SM-J730F / J730G / J730GM (j7y17lte) | `9749a6850bd8f8fe82c891a4f3e4403dc00dcbe421ec56b237b0b4c698d03427` |
| `ON7XELTE_SWA_OPEN.pit` | 4260 B | 30 | `LSI7870` | SM-G610F / G610M / G610F (on7xreflte) | `b26f5fb692adf005191a0f5849e068781dc8a88920a7abe331a1e0322d3e329c` |

* **PIT tags** – the stock PITs of these models do not all say `LSI7870`:
  the 2017 A-series templates are tagged `LSI7880` (a3y17lte/a5y17lte/a7y17lte),
  the A3 2016 PIT is tagged `LSI7580`, and the J5 2016 (Snapdragon 415)
  PIT is tagged `MSM8916`. `pit-tool` accepts all four tags, reports the real
  tag in `probe` (property `pit_tag`), and refuses anything else.
* `A7Y17LTE_EUR_OPEN_HIDDEN200M.pit` is the `HIDDEN 200M` variant of the
  A7 2017 layout (that is what the XSG firmware of SM-A720F ships).
* `J6LTE_CIS_SER.pit` is the CIS/SER template the XSG firmware of SM-J600F
  ships inside `CSC_OJV_*` (same layout as the European J6, the file name is
  just the template name Samsung put in that CSC).

## Where the 12 PITs came from

All 12 files are **unmodified `*.pit` extracted from Samsung's official
firmware archives** (the PIT lives inside the CSC tar, e.g.
`CSC_OJV_A720FOJV9CTF1_..._user_low_ship.tar.md5` → `A7Y17LTE_EUR_OPEN_HIDDEN200M.pit`).
The firmware was downloaded with the GitHub downloader fork
[`ananjaser1211/samloader`](https://github.com/ananjaser1211/samloader)
(`python -m samloader -m <MODEL> -r <CSC> -i <TAC> download`, which calls
Samsung's FUS `neofussvr.sslcs.cdngc.net` with a TAC + random IMEI), then the
zip was decrypted, the `CSC*` tar unpacked and the `.pit` copied out. The
firmware archives were deleted afterwards, so only the PIT files remain.

| PIT file | Source firmware | Model | CSC / build |
|---|---|---|---|
| `A3XELTE_EUR_OPEN.pit` | `SM-A310F_1_20201231171835_uf6xqfrcjd_fac.zip` (1 962 615 616 B) | SM-A310F | BTU · `A310FXXS5CTJ2` / `A310FBTU5CTJ2` (TAC 35898907) |
| `A5Y17LTE_EUR_OPEN.pit` | `SM-A520F_1_20201211104204_pva9vq26vh_fac.zip` (2 511 260 752 B) | SM-A520F | BTU · `A520FXXUGCTKA` / `A520FOXAGCTL1` (TAC 35960208) |
| `A6LTE_EUR_OPEN.pit` | `SM-A600F_2_20220316002720_zfboyi25ll_fac.zip` (3 181 870 240 B) | SM-A600F | XSG · `A600FJXU9CVB1` (TAC 35752409) |
| `A7Y17LTE_EUR_OPEN_HIDDEN200M.pit` | `SM-A720F_1_20201103195103_vtrwak0j3w_fac.zip` (3 060 096 544 B) | SM-A720F | XSG · `A720FXXS9CTJ9` / `A720FOJV9CTF1` (TAC 35706208) |
| `J5XNLTE_EUR_OPEN.pit` | `SM-J510F_1_20201102200833_4s16l2uxje_fac.zip` (1 965 626 432 B) | SM-J510F | XSG · `J510FXXS3BTI2` / `J510FOJV3BSI1` (TAC 35436508) |
| `J5Y17LTE_EUR_OPEN.pit` | `SM-J530F_1_20210615041438_ans2zll3xs_fac.zip` (1 928 742 400 B) | SM-J530F | BTU · `J530FXXS9CUE6` / `J530FBTU9CUE5` (TAC 35355609) |
| `J6LTE_CIS_SER.pit` | `SM-J600F_2_20220217143200_zrd68pclgr_fac.zip` (3 188 454 800 B) | SM-J600F | XSG · `J600FXXSACVB1` / `J600FOJMACVB1` (TAC 35921909) |
| `J7XELTE_EUR_OPEN.pit` | `SM-J710F_1_20200611123304_yo9jzgu6b2_fac.zip` (2 178 277 040 B) | SM-J710F | XSG · `J710FXXS6CTC1` (TAC 35866308) |
| `ON7XELTE_SWA_OPEN.pit` | `SM-G610F_10_20200807180833_j51ml69ael_fac.zip` (2 588 639 312 B) | SM-G610F | XSG · `G610FDDU1CTG2` / `G610FOJV1CTH1` (TAC 35897308) |
| `A3Y17LTE_EUR_OPEN.pit` | AndroidFileHost `GonicTEAM PIT files` collection | SM-A320F/FL/Y | collection file id 17248734326145705445 |
| `J7Y17LTE_EUR_OPEN.pit` | AndroidFileHost `GonicTEAM PIT files` collection | SM-J730F/G/GM | collection file id 17248734326145705440 |
| `J7VELTE_SEA_OPEN.pit` | AndroidFileHost `GonicTEAM PIT files` collection | SM-J701F/M/MT | collection file id 17248734326145705437 |

(AndroidFileHost reference: https://androidfilehost.com/?flid=321468&w=files —
the three original seeds, sizes and `pit-tool info` dumps verified against the
expected SYSTEM/RADIO/HIDDEN layouts of their models.)

## Supported devices without a bundled PIT

| Device | Codename | Models | Stock PIT file | Why not bundled |
|---|---|---|---|---|
| Galaxy J7 Pro (dual) | j7y17lte | SM-J730FM / J730GM | `J7Y17LTE_EUR_OPENM.pit` | only the single-SIM template is shipped in the firmware |
| Galaxy J7 Pro (Korea) | j7y17lte | SM-J730K | `J7Y17LTE_KOR_OPEN.pit` | no working TAC/CSC for a Korean firmware |
| Galaxy J6 (dual, OMR) | j6lte | SM-J600G / J600GT | `J6LTE_CIS_SER_OMR50M.pit` | same layout as the bundled J6 PIT |
| Galaxy J5 Pro (dual, hidden 250M) | j5y17lte | SM-J530G / J530GM | `J5Y17LTE_EUR_OPEN_HIDDEN250M.pit` | same layout as the bundled J5 PIT (hidden 250M variant) |
| Galaxy J5 Pro (Korea) | j5y17lte | SM-J530K / J530L / J530S | `J5Y17LTE_KOR_OPEN.pit` | no working TAC/CSC for a Korean firmware |
| Galaxy Tab A 10.1 (2016) Wi-Fi | gtaxlwifi | SM-T580 | `GTAXLWIFI_EUR_OPEN.pit` | FUS returns 408/403 for every TAC and serial; no firmware reachable |
| Galaxy Tab A 10.1 (2016) LTE | gtaxllte | SM-T585 / T587 | `GTAXLLTE_EUR_OPEN.pit` | same |
| Galaxy Tab A 10.1 S Pen | gtanotexlwifi | SM-P580 | `GTANOTEXLWIFI_KOR_OPEN.pit` | same |
| Galaxy Tab A 10.1 S Pen LTE | gtanotexllte | SM-P585 | `GTANOTEXLLTE_KOR_OPEN_HIDDEN200M.pit` | same |
| Galaxy Tab A 8.0 (2017) | gtaxl | SM-T380 / T385 | `GTAXL*_*.pit` (region dependent) | not attempted, no TAC found |
| Galaxy Tab A7 Lite | gta4xl / gta4xlwifi | SM-T225 / T220 | `GTA4XL*_*.pit` | not attempted, no TAC found |
| Galaxy J7 2018 (J720F) | j7y18lte | SM-J720F | `J7Y18LTE_EUR_OPEN.pit` | not attempted, no TAC found |
| Galaxy A7 2018 (A750F) | a7y18lte | SM-A750F | `A7Y18LTE_EUR_OPEN.pit` | not attempted, no TAC found |
| Galaxy J7 Prime (2018) | on7xreflte | SM-G611F | `ON7XELTE_SWA_OPEN.pit` | same layout as the bundled G610F PIT |

If you own one of those devices, the layout comes from the PIT area stored on
your own phone (sectors 34-49), which is what the installer uses by default,
so nothing is missing for repartitioning. A stock `.pit` file is only useful
as a reference when the on-device PIT is unreadable. If you have a genuine
stock `.pit`, drop it into this folder (or onto your storage before flashing)
and `scan-aroma` will pick it up automatically — no code change needed.

## Where the remaining PITs could not be fetched

* `samloader` fork + `samfw` firmware sites: worked for the 9 models above
  (XSG/BTU CSC), but SM-T580/T585/P580/P585 always return FUS error 408
  (random TAC collision) or 403 (model/TAC mismatch) — no TAC exists for those
  tablet codenames in the public TAC database (`tac_full.csv`), so the FUS
  never serves their firmware.
* `fota-cloud-dn.ospserver.net/firmware/BTU/SM-T580/...` direct URL → 403.
* `gsm-firmware.com`, `service-gsm.net`, `sfirmware.com`, `firmwaredrive.com`,
  `full-repair-firmware.com`: login/paywall or MEGA-only, unusable from a
  headless download.