# Bundled stock PIT files — the 10 supported Exynos 7870 devices

These are Samsung **stock PIT images** pulled out of the official firmware
(CSC archive) of the supported devices, shipped inside the installer zip
(`pitfiles/`) as **reference layouts**.

At install time the Aroma script extracts all 14 of them to `/tmp/aroma/` and
the `.pit` scan finds them next to any `.pit` files already on your storage
(`/sdcard`, `/sdcard1`, `/external_sd`, `/usb-otg`). The preferred layout
source is always the PIT area stored on the device (sectors 34-49); a bundled
PIT is only used when you pick it explicitly (e.g. the on-device PIT was
wiped or belongs to another device).

**These files are never written to the device PIT area.** The installer is
PIT-aware only: the PIT is read to derive the layout, the old PIT is backed
up, and only the new GPT is written to the device. There is no option (in the
Aroma UI or in `pit-tool apply`) that writes a PIT to the device.

## The 10 supported devices (bootloader prefix list)

| Bootloader prefix | Device | Model(s) | Bundled PIT | Size | Entries | PIT tag | sha256 |
|---|---|---|---|---|---|---|---|
| `A320X` | Galaxy A3 (2017) | SM-A320F / A320FL / A320Y | `A3Y17LTE_EUR_OPEN.pit` | 3996 B | 28 | `LSI7880` | `81ae9524ec3f947d4797c9ac04355fc34b254e5264b4755c48237cf42ee0964f` |
| `A600X` | Galaxy A6 (2018) | SM-A600F / A600FN | `A6LTE_EUR_OPEN.pit` | 4648 B | 31 | `LSI7870` | `2e5be52f55c5d993019246bd1e02720d6edd71454e5935c3cfdbbeb0642b6998` |
| `G610X` | Galaxy J7 Prime | SM-G610F / G610M | `ON7XELTE_SWA_OPEN.pit` | 4260 B | 30 | `LSI7870` | `b26f5fb692adf005191a0f5849e068781dc8a88920a7abe331a1e0322d3e329c` |
| `J530X` | Galaxy J5 (2017) / J5 Pro | SM-J530F / J530FM / J530Y / J530YM | `J5Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `6a0d12f6b421939337f5c65ac7cf33b7a6d73cf38161283c97385d9094054766` |
| `J600X` | Galaxy J6 (2018) | SM-J600F / J600FN | `J6LTE_CIS_SER.pit` | 4648 B | 31 | `LSI7870` | `c092c45045bae2eab186758c3110902d2c3d96fc78fc790dabddadd6d6aa9029` |
| `J701X` | Galaxy J7 Core | SM-J701F / J701M / J701MT | `J7VELTE_SEA_OPEN.pit` | 4128 B | 29 | `LSI7870` | `18ae21c22b508e4d579e2c20527be2dd5fb1aa83dc6b52cc367eb3039e0a98f1` |
| `J710X` | Galaxy J7 (2016) | SM-J710F | `J7XELTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `07c09ce53e389129dbb6e68a54d3b3735854bd9533759bb3444416e22f30ee42` |
| `J730X` | Galaxy J7 (2017) / J7 Pro | SM-J730F / J730G / J730GM | `J7Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `9749a6850bd8f8fe82c891a4f3e4403dc00dcbe421ec56b237b0b4c698d03427` |
| `T580` | Galaxy Tab A (2016) 10.1", Wi-Fi | SM-T580 | `GTAXLWIFI_EUR_OPEN.pit` | 3864 B | 27 | `LSI7870` | `925b33164cbdbbdc72f18185bdb186f51abd4e252bc1095694460c273bb372cb` |
| `T585` | Galaxy Tab A (2016) 10.1", LTE | SM-T585 | `GTAXLLTE_EUR_OPEN.pit` | 3996 B | 28 | `LSI7870` | `e6daa1cfe46f57c516ba998cb648da0586a500ac21083cbdaf325764d6b3f83d` |

* **PIT tag** – thirteen of the fourteen stock PITs are tagged `LSI7870`. The
  exception is the Galaxy A3 (2017) (`a3y17lte`): Samsung built the A3/A5/A7
  2017 on the same `universal7870` board but reused the 7880 PIT template,
  so its stock PIT is tagged `LSI7880`. `pit-tool` accepts both tags, reports
  the real tag in `probe` (`pit_tag`), and refuses any other tag.
* **European PITs** – every device on the list has its European stock PIT
  bundled, i.e. the `*_EUR_OPEN.pit` template Samsung ships in the European
  CSC for that model. Three of the ten models do not use an `EUR` template at
  all: the J7 Prime (`G610`) is shipped with `ON7XELTE_SWA_OPEN.pit`, the
  J6 (`J600`) with `J6LTE_CIS_SER.pit` and the J7 Core (`J701`) with
  `J7VELTE_SEA_OPEN.pit` — those are the official stock PITs of those exact
  models (see the tables on full-repair-firmware.com / mymobitips.com), not
  leftovers of another region.

## Variants: dual-SIM and different storage size

Same devices, different PIT templates — Samsung ships a separate PIT when the
partition layout differs (dual-SIM models, different HIDDEN/ODM sizes for
different storage sizes). All four are stock files from the firmware CSC of
the matching model:

| PIT | Models | Layout difference | Source firmware | sha256 |
|---|---|---|---|---|
| `J7Y17LTE_EUR_OPENM.pit` | SM-J730FM / J730GM (J7 Pro, dual-SIM) | identical partition table to `J7Y17LTE_EUR_OPEN.pit`; only the trailing PIT signature differs | SM-J730FM SER `J730FMXXU7CUE2` | `a18c6109b0784a2c5f6e859e83f0c77137766551e4e3b384fe76bca8a967e21f` |
| `J5Y17LTE_EUR_OPEN_J530FM.pit` | SM-J530FM (J5 Pro, dual-SIM, EU) | identical partition table to `J5Y17LTE_EUR_OPEN.pit`; only the trailing PIT signature differs | SM-J530FM SER `J530FMXXSBCUD1` (serial `RF8J70PDA2D`) | `7bf8b03b81205ca42d49a4c61848777df7a60f2dd4e43ca46155711c792fa4aa` |
| `J5Y17LTE_LTN_OPEN.pit` | SM-J530G (J5 Pro, dual-SIM, Latin America) | identical partition table to `J5Y17LTE_EUR_OPEN.pit` | SM-J530G ZTO `J530GUBS9CUG3` (TAC 35292709) | `922f9b917c63adc794ea72963f7f1f71ea582882aa8d00751bf29a0f52229eda` |
| `J6LTE_CIS_SER_ODM240M_HIDDEN100M.pit` | SM-J600GF (J6, ODM 240 MiB + HIDDEN 100 MiB) | **different layout**: ODM 491 520 sectors (240 MiB) instead of 901 120 (440 MiB), HIDDEN 204 800 (100 MiB) instead of 20 480 (10 MiB), USERDATA starts at sector 10 479 616 instead of 10 704 896 | SM-J600G INS `J600GDXSACVB1` (serial `R28K60KPL9R`) | `88208b8841a054262b312af6ae8ccd55423bb4a1927d43b6287f0e8c5cb7b8a3` |

The J6 variant is the concrete example of the storage-size difference: the
J6 (`J600GF`) has a 240 MiB ODM and a 100 MiB HIDDEN partition where the
regular J6 (`J600F/FN`) has 440 MiB ODM and 10 MiB HIDDEN — using the wrong
one leaves `hidden.img`/`odm.img` mismatched.

**Still missing: `J5Y17LTE_EUR_OPEN_HIDDEN250M.pit`** (SM-J530G / J530GM,
the J5 Pro variant with a 250 MiB HIDDEN partition). It could not be fetched:
Samsung's FUS only serves SM-J530G for CSC ZTO (whose CSC ships
`J5Y17LTE_LTN_OPEN.pit`), SM-J530GM has no firmware in any region (403), and
the old ITV build that carried the HIDDEN250M template
(`J530FXXU3BRL1`, 2018) is no longer served (binary-inform status 400).
The current ITV/BTU/XEU firmware of SM-J530F and the SER firmware of
SM-J530FM all ship `J5Y17LTE_EUR_OPEN.pit` instead.

## Where the PITs came from

All 14 files are **unmodified `*.pit` extracted from Samsung's official
firmware** — the PIT lives inside the CSC tar of the firmware archive
(`CSC_<CSC>_<model>...tar.md5` → `*.pit`). Firmware was downloaded with the
GitHub downloader fork [`ananjaser1211/samloader`](https://github.com/ananjaser1211/samloader)
(`python -m samloader -m <MODEL> -r <CSC> -i <TAC> download`, FUS
`neofussvr.sslcs.cdngc.net`; `-s <SERIAL>` for devices without a usable
IMEI), then the zip was decrypted, the `CSC*` tar unpacked and every `.pit`
inside copied out. The firmware archives were deleted afterwards.

| PIT file | Source firmware | Model | CSC / build | Auth |
|---|---|---|---|---|
| `A3Y17LTE_EUR_OPEN.pit` | AndroidFileHost `GonicTEAM PIT files` (flid 321468, file id 17248734326145705445) | SM-A320F/FL/Y | collection PIT | — |
| `A6LTE_EUR_OPEN.pit` | `SM-A600F_2_20220316002720_zfboyi25ll_fac.zip` (3 181 870 240 B) | SM-A600F | XSG · `A600FJXU9CVB1` | TAC 35752409 |
| `ON7XELTE_SWA_OPEN.pit` | `SM-G610F_10_20200807180833_j51ml69ael_fac.zip` (2 588 639 312 B) | SM-G610F | XSG · `G610FDDU1CTG2` / `G610FOJV1CTH1` | TAC 35897308 |
| `J5Y17LTE_EUR_OPEN.pit` | `SM-J530F_1_20210615041438_ans2zll3xs_fac.zip` (1 928 742 400 B) | SM-J530F | BTU · `J530FXXS9CUE6` / `J530FBTU9CUE5` | TAC 35355609 |
| `J6LTE_CIS_SER.pit` | `SM-J600F_2_20220217143200_zrd68pclgr_fac.zip` (3 188 454 800 B) | SM-J600F | XSG · `J600FXXSACVB1` / `J600FOJMACVB1` | TAC 35921909 |
| `J7VELTE_SEA_OPEN.pit` | AndroidFileHost `GonicTEAM PIT files` (flid 321468, file id 17248734326145705437) | SM-J701F/M/MT | collection PIT | — |
| `J7XELTE_EUR_OPEN.pit` | `SM-J710F_1_20200611123304_yo9jzgu6b2_fac.zip` (2 178 277 040 B) | SM-J710F | XSG · `J710FXXS6CTC1` | TAC 35866308 |
| `J7Y17LTE_EUR_OPEN.pit` | AndroidFileHost `GonicTEAM PIT files` (flid 321468, file id 17248734326145705440) | SM-J730F/G/GM | collection PIT | — |
| `GTAXLWIFI_EUR_OPEN.pit` | `SM-T580_1_20201221153234_x23q2jerhi_fac.zip` (2.15 GB) | SM-T580 | XAR · `T580UES5CTL1` / `T580XAR5CTL1` | serial `R52J70ZF10K` |
| `GTAXLLTE_EUR_OPEN.pit` | `SM-T585_1_20201020144804_uogg5zqemt_fac.zip` (2.25 GB) | SM-T585 | XSG · `T585XXS6CTJ1` / `T585OJV6CTA2` | serial `R52K90PE3FY` |
| `J7Y17LTE_EUR_OPENM.pit` | `SM-J730FM_1_20210526171039_pipcgnxko6_fac.zip` (2.15 GB) | SM-J730FM | SER · `J730FMXXU7CUE2` | TAC 35638908 |
| `J5Y17LTE_EUR_OPEN_J530FM.pit` | `SM-J530FM_1_20210429224807_aigue20rlr_fac.zip` (2.13 GB) | SM-J530FM | SER · `J530FMXXSBCUD1` | serial `RF8J70PDA2D` |
| `J5Y17LTE_LTN_OPEN.pit` | `SM-J530G_1_20210806064334_5n6uh51f70_fac.zip` (1.94 GB) | SM-J530G | ZTO · `J530GUBS9CUG3` | TAC 35292709 |
| `J6LTE_CIS_SER_ODM240M_HIDDEN100M.pit` | `SM-J600G_2_20220305154730_686jup50up_fac.zip` (3.36 GB) | SM-J600G | INS · `J600GDXSACVB1` / `J600GODMACUE1` | serial `R28K60KPL9R` |

AndroidFileHost reference: https://androidfilehost.com/?flid=321468&w=files
(the three original seeds, sizes and `pit-tool info` dumps verified against
the expected SYSTEM/RADIO/HIDDEN layouts of their models).

Notes on the auth used:

* **Phones** – `samloader -i <TAC>` builds a random IMEI from a TAC; FUS
  accepts it when the IMEI exists in its database (mostly true for phone
  models). Random IMEIs can return FUS 408 ("IMEI not found") — then another
  TAC or a real serial (`-s`) is used.
* **Tablets (T580/T585)** – no IMEI at all; FUS accepts the device serial
  number, so `-s` is the reliable route.
* **Dual-SIM / secondary models (J530FM, J600G)** – random IMEIs failed
  (408), the serial from a public service log worked (`RF8J70PDA2D`,
  `R28K60KPL9R`).
* A burst of FUS `checkupdate` calls can trip an Incapsula WAF block on the
  download nonce endpoint (403 for ~15 min); pacing the requests avoids it.

## Scope: Exynos 7870 only

This installer targets the **Exynos 7870 (`universal7870`) family** and the
ten devices listed above. Earlier builds of this bundle also shipped PITs
from other SoC families — they were removed:

| Removed PIT | Model | Why it was removed |
|---|---|---|
| `A3XELTE_EUR_OPEN.pit` | SM-A310F (A3 2016) | Exynos 7580, not 7870 |
| `J5XNLTE_EUR_OPEN.pit` | SM-J510F (J5 2016) | Snapdragon 415 (MSM8916), not 7870 |
| `A5Y17LTE_EUR_OPEN.pit` | SM-A520F (A5 2017) | not in the 10-device list |
| `A7Y17LTE_EUR_OPEN_HIDDEN200M.pit` | SM-A720F (A7 2017) | not in the 10-device list |

If you have a genuine stock `.pit` for one of those (or for a dual-SIM /
Korean variant of the supported models), drop it into this folder (or onto
your storage before flashing) and `scan-aroma` will pick it up automatically —
no code change needed.