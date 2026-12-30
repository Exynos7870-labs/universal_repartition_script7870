# Bundled stock PIT files — the supported Exynos 7870 devices and their CSC variants

These are Samsung **stock PIT images** pulled out of the official firmware
(CSC archive) of the supported devices, shipped inside the installer zip
(`pitfiles/`) as **reference layouts**.

At install time the Aroma script extracts all 21 of them to `/tmp/aroma/` and
the `.pit` scan finds them next to any `.pit` files already on your storage
(`/sdcard`, `/sdcard1`, `/external_sd`, `/usb-otg`). The preferred layout
source is always the PIT area stored on the device (sectors 34-49); a bundled
PIT is only used when you pick it explicitly (e.g. the on-device PIT was
wiped or belongs to another device).

**These files are never written to the device PIT area.** The installer is
PIT-aware only: the PIT is read to derive the layout, the old PIT is backed
up, and only the new GPT is written to the device. There is no option (in the
Aroma UI or in `pit-tool apply`) that writes a PIT to the device.

## The supported devices (one stock PIT per device)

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

* **PIT tag** – twenty of the twenty-one stock PITs are tagged `LSI7870`.
  The exception is the Galaxy A3 (2017) (`a3y17lte`): Samsung built the A3/A5/A7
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
* **Out of scope: Galaxy A2 Core (SM-A260F / A260G).** Its stock PIT
  `A2CORELTE_MEA_OPEN.pit` (from A260F AFR, `A260FXXU9CVB1`) is tagged
  `LSI7570`, i.e. Samsung's `a2corelte` board template, not 7870 — it is in
  `pitfiles/not_bundled/` for reference and is not shipped in the installer.

## CSC variants: dual-SIM, storage size and regional

Same devices, different PIT templates — Samsung ships a separate PIT when the
partition layout or signature differs (dual-SIM models, different HIDDEN/ODM
sizes for different storage sizes, regional templates). All eleven are stock
files from the firmware CSC of the matching model, one per CSC family:

| PIT | Models | Layout difference | Source firmware | sha256 |
|---|---|---|---|---|
| `J5Y17LTE_EUR_OPEN_HIDDEN250M.pit` | SM-J530G / J530GM (J5 Pro, dual-SIM) | **different**: HIDDEN 512 000 (250 MiB) instead of 204 800 (100 MiB); USERDATA starts at sector 7 757 824 instead of 7 450 624 | SM-J530GM TCE `J530GMTCE9CUC1` | `470d25c8bd7bbde2b814738d332c3283c4655cb773d29a486529c45e458fb1e3` |
| `GTAXLWIFI_CHN_OPEN.pit` | SM-T580 (Tab A 10.1, China) | **different**: 29 entries instead of 27 — adds CARRIER, OTA and CDMA-RADIO partitions (China build with dual-SIM/CDMA radio) | SM-T580 CHN `T580CHN6CTF1` | `9de4856767415a56231fc83e1a2cf0641ad323d65f5a3ed31f44582d985ff2dd` |
| `J7Y17LTE_EUR_OPENM.pit` | SM-J730FM / J730GM (J7 Pro, dual-SIM) | identical partition table to `J7Y17LTE_EUR_OPEN.pit`; only the trailing PIT signature differs | SM-J730FM SER `J730FMXXU7CUE2` | `a18c6109b0784a2c5f6e859e83f0c77137766551e4e3b384fe76bca8a967e21f` |
| `J5Y17LTE_EUR_OPEN_J530FM.pit` | SM-J530FM (J5 Pro, dual-SIM, EU) | identical partition table to `J5Y17LTE_EUR_OPEN.pit`; only the trailing PIT signature differs | SM-J530FM SER `J530FMXXSBCUD1` | `7bf8b03b81205ca42d49a4c61848777df7a60f2dd4e43ca46155711c792fa4aa` |
| `J5Y17LTE_LTN_OPEN.pit` | SM-J530G (J5 Pro, dual-SIM, LATAM) | identical partition table to `J5Y17LTE_EUR_OPEN.pit` | SM-J530G ZTO `J530GUBS9CUG3` | `922f9b917c63adc794ea72963f7f1f71ea582882aa8d00751bf29a0f52229eda` |
| `J5Y17LTE_LTN_OPENM.pit` | SM-J530GM (J5 Pro, dual-SIM, LATAM) | identical partition table to `J5Y17LTE_EUR_OPEN.pit`; different trailing signature from `J5Y17LTE_LTN_OPEN.pit` | SM-J530GM CHO `J530GMUBS9CUG1` | `ded94a8f6f848bce0149690eac1ba94477454a650286e0f56089403b6ae29672` |
| `J6LTE_CIS_SER_OMR50M.pit` | SM-J600G / J600GT (J6, dual-SIM, LATAM) | **different**: OMR 102 400 sectors (50 MiB) instead of 40 960 (20 MiB); USERDATA starts at sector 10 766 336 instead of 10 704 896 | SM-J600GT ZTO `J600GTVJSACVD1` (also in SM-J600G XSP) | `a9604ce48acb1e2f810e391f02208ec966d382e0db3e213a5101ef8068210b61` |
| `J6LTE_CIS_SER_ODM240M_HIDDEN100M.pit` | SM-J600GF (J6, ODM 240 MiB + HIDDEN 100 MiB) | **different**: ODM 491 520 (240 MiB) instead of 901 120 (440 MiB), HIDDEN 204 800 (100 MiB) instead of 20 480 (10 MiB), USERDATA starts at sector 10 479 616 instead of 10 704 896 | SM-J600G INS `J600GDXSACVB1` | `88208b8841a054262b312af6ae8ccd55423bb4a1927d43b6287f0e8c5cb7b8a3` |
| `A6LTE_LTN_OPEN_OMR80M.pit` | SM-A600GN (A6, dual-SIM, LATAM) | **different**: OMR 163 840 (80 MiB) instead of 40 960 (20 MiB); USERDATA starts at sector 12 056 576 instead of 11 933 696 | SM-A600GN BVO `A600GNUBUACVE2` | `72f3bc892ea57ecc9eae5a597284cbfce975a96a215307db7fe9294ef2fd5b40` |
| `ON7XELTE_LTN_OPEN_HIDDEN200M.pit` | SM-G610M (J7 Prime, dual-SIM, LATAM) | **different**: HIDDEN 409 600 (200 MiB) instead of 122 880 (60 MiB); USERDATA starts at sector 7 481 344 instead of 7 194 624 | SM-G610M ZTO `G610MUBS8CTG1` | `e13b1b0314f58698bd7bda2fe5def8aa15b4f4adde7573cb4502bf65f550ca24` |
| `J7Y17LTE_LTN_OPEN.pit` | SM-J730G / J730GM (J7 2017, dual-SIM, LATAM) | identical partition table to `J7Y17LTE_EUR_OPEN.pit` | SM-J730G ZTO `J730GUBUDCUG1` | `ec42246f4c3a30784f42b4f35fc1deb4af92901367c1e6e9e75b86bbf32acac0` |

The J6, A6 and J7 Prime variants are the concrete storage-size differences:
the J6 (`J600GF`) has 240 MiB ODM + 100 MiB HIDDEN, the A6 (`A600GN`) 80 MiB
OMR, the J7 Prime (`G610M`) 200 MiB HIDDEN — using the wrong one leaves
`odm.img` / `omr.img` / `hidden.img` mismatched.

**`J5Y17LTE_EUR_OPEN_HIDDEN250M.pit` (SM-J530G / J530GM, the 250 MiB HIDDEN
J5 Pro) was the last missing variant.** It ships in the **SM-J530GM TCE**
firmware (`J530GMTCE9CUC1`) — the other J530G/J530GM CSCs (ZTO, XSP, XNZ, XTC,
TTT, BVO, PEO, TPA, ZVV, CHO) ship `J5Y17LTE_LTN_OPEN.pit` or
`J5Y17LTE_LTN_OPENM.pit`, and the 2018 EU build that also carried it
(`J530FXXU3BRL1`) is no longer served. Every J530F/J530FM EU CSC ships the
plain `J5Y17LTE_EUR_OPEN.pit`.

## How the CSC sweep was done

FUS serves one firmware per (model, CSC) pair. The full pair list was probed
against `fota-cloud-dn.ospserver.net/firmware/<CSC>/<model>/version.xml`
(478 pairs across the 45 model variants of the 10 devices) and the PITs of
the CSC family representatives were pulled out:

| Model | CSCs FUS serves | Bundled PITs found |
|---|---|---|
| SM-A320F | ACR AFG AFR CAC DKR ECT KSA LYS PAK SEK SER SKZ THR TUN XFE XSG | `A3Y17LTE_EUR_OPEN` (AFH seed; A320F XSG repeats the same template) |
| SM-A320FL | AMO ATO AUT BGL DBT DPL ITV LUX MET ORX PHE PHN ROM SEB SWC TCL TPH XEF XEH XEU | (EUR template, same as A320F) |
| SM-A320Y | BVO CAM CHO LAO TCE THL XID | `A3Y17LTE_EUR_OPEN` (XID) |
| SM-A600F | AFG EGY KSA LYS PAK THR TUN XSG | `A6LTE_EUR_OPEN` |
| SM-A600FN | AMO ATO AUT BGL CAC DBT DPL ITV LUX MET ORX PHE PHN PRT ROM SEB SEK SER SKZ SWC TCL TPH XEF XEH XEU | (same EUR template) |
| SM-A600G | BNG CAM GLB INS LAO NPL SMA THL XID XME XTC | `A6LTE_EUR_OPEN` (XME) |
| SM-A600GN | BVO CHO GTO PGU TPA | `A6LTE_LTN_OPEN_OMR80M` (BVO) |
| SM-A600N | KOO | (no IMEI/serial available) |
| SM-G610F | ACR AFG AFR BNG CAM DKR ECT EGY INS KSA LAO LYS MM1 MYM NPL PAK SIN THL THR TUN XFE XID XME XNZ XSG XSP | `ON7XELTE_SWA_OPEN` |
| SM-G610M | ANC ARO BVO CHO ICE PEO PGU TCE TGP TPA TTT ZTM ZTO ZVV | `ON7XELTE_LTN_OPEN_HIDDEN200M` (ZTO) |
| SM-G610Y | GLB SMA XTC | `ON7XELTE_SWA_OPEN` (XTC) |
| SM-J530F | 35 CSCs (EU + MEA) | `J5Y17LTE_EUR_OPEN` |
| SM-J530FM | CAC SEK SER SKZ | `J5Y17LTE_EUR_OPEN_J530FM` (SER) |
| SM-J530G | BVO PEO TPA TTT ZTO ZVV | `J5Y17LTE_LTN_OPEN` (ZTO) |
| SM-J530GM | CHO TCE | `J5Y17LTE_LTN_OPENM` (CHO), `J5Y17LTE_EUR_OPEN_HIDDEN250M` (TCE) |
| SM-J530Y | CAM LAO MYM XID XME XNZ | `J5Y17LTE_EUR_OPEN` (XME) |
| SM-J530YM | THL | (pending sweep) |
| SM-J600F | 17 CSCs | `J6LTE_CIS_SER` |
| SM-J600FN | 19 CSCs | (same CIS/SER template) |
| SM-J600G | 23 CSCs | `J6LTE_CIS_SER_OMR50M` (XSP), `J6LTE_CIS_SER_ODM240M_HIDDEN100M` (INS) |
| SM-J600GT | ZTM ZTO ZVV | `J6LTE_CIS_SER_OMR50M` (ZTO) |
| SM-J600GF | INS | (same ODM240M_HIDDEN100M, pending) |
| SM-J701F | 25 CSCs | `J7VELTE_SEA_OPEN` |
| SM-J701M | ARO BVO CHO PGU TCE TPA TTT | `J7VELTE_SEA_OPEN` (ARO) |
| SM-J701MT | ICE PEO TPA ZTO | (pending sweep) |
| SM-J710F | 37 CSCs | `J7XELTE_EUR_OPEN` |
| SM-J710FN | INS | (pending sweep) |
| SM-J710GN | GLB SMA XME XTC | (pending sweep) |
| SM-J710MN | ANC ARO BVO CHO ICE PGU TCE TGP TPA TTT ZTO ZVV | `J7XELTE_EUR_OPEN` (ZTO) |
| SM-J730F | 32 CSCs | `J7Y17LTE_EUR_OPEN` |
| SM-J730FM | CAC SEK SER SKZ | `J7Y17LTE_EUR_OPENM` (SER) |
| SM-J730G | BVO CAM GLB ICE LAO MYM SMA TPA TTT XID XME XNZ XTC ZTM ZTO | `J7Y17LTE_LTN_OPEN` (ZTO) |
| SM-J730GM | CHO INS MM1 PEO SIN TCE THL XSP | `J7Y17LTE_EUR_OPENM` (XSP) |
| SM-T580 | 24 CSCs | `GTAXLWIFI_EUR_OPEN` (XAR), `GTAXLWIFI_CHN_OPEN` (CHN) |
| SM-T585 | 31 CSCs | `GTAXLLTE_EUR_OPEN` |
| SM-T585C | CHC | (no serial available) |
| SM-T585N0 | KOO | (no serial available) |
| SM-T587 | — | (no firmware on FUS) |
| SM-J530K / J530L / J530S / G610K / G610L / J730K / J600GU | — | (no firmware on FUS) |

## Where the PITs came from

All 21 bundled files are **unmodified `*.pit` extracted from Samsung's official
firmware** — the PIT lives inside the CSC tar of the firmware archive
(`CSC_<CSC>_<model>...tar.md5` → `*.pit`). Firmware was downloaded with the
GitHub downloader fork [`ananjaser1211/samloader`](https://github.com/ananjaser1211/samloader)
(`python -m samloader -m <MODEL> -r <CSC> -i <TAC|IMEI> download`, FUS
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
| `J5Y17LTE_LTN_OPENM.pit` | `SM-J530GM_1_20210806071517_73eww96enb_fac.zip` (2.26 GB) | SM-J530GM | CHO · `J530GMUBS9CUG1` / `J530GMUUB9CUC1` | TAC 35748008 |
| `J6LTE_CIS_SER_OMR50M.pit` | `SM-J600GT_2_20220407231044_skwj917leg_fac.zip` (2.90 GB) | SM-J600GT | ZTO · `J600GTVJSACVD1` | TAC 35299510 |
| `J6LTE_CIS_SER_ODM240M_HIDDEN100M.pit` | `SM-J600G_2_20220305154730_686jup50up_fac.zip` (3.36 GB) | SM-J600G | INS · `J600GDXSACVB1` / `J600GODMACUE1` | serial `R28K60KPL9R` |
| `A6LTE_LTN_OPEN_OMR80M.pit` | `SM-A600GN_2_20220513111641_kgfk3t5azp_fac.zip` (2.91 GB) | SM-A600GN | BVO · `A600GNUBUACVE2` / `A600GNOWOACVE1` | TAC 35793309 |
| `ON7XELTE_LTN_OPEN_HIDDEN200M.pit` | `SM-G610M_1_20200721011803_412hpeo1c8_fac.zip` (2.25 GB) | SM-G610M | ZTO · `G610MUBS8CTG1` / `G610MZTO8CTG1` | TAC 35260709 |
| `J7Y17LTE_LTN_OPEN.pit` | `SM-J730G_1_20220105032600_cybmaw0nt5_fac.zip` (2.19 GB) | SM-J730G | ZTO · `J730GUBUDCUG1` / `J730GZTODCUD1` | TAC 35331709 |
| `J5Y17LTE_EUR_OPEN_HIDDEN250M.pit` | `SM-J530GM_1_20210806075837_9b1nrpu37h_fac.zip` (2.81 GB) | SM-J530GM | TCE · `J530GMUBS9CUG1` / `J530GMTCE9CUC1` | TAC 35748008 |
| `GTAXLWIFI_CHN_OPEN.pit` | `SM-T580_2_20200708132133_bfw63luby3_fac.zip` (1.57 GB) | SM-T580 | CHN · `T580ZCU6CTF1` / `T580CHN6CTF1` | serial `R52J70ZF10K` |

AndroidFileHost reference: https://androidfilehost.com/?flid=321468&w=files
(the three original seeds, sizes and `pit-tool info` dumps verified against
the expected SYSTEM/RADIO/HIDDEN layouts of their models).

Notes on the auth used:

* **Phones** – `-i <TAC>` builds a random IMEI; FUS accepts it only when that
  exact IMEI exists in its database. It works for roughly a third of the
  TACs per model — the sweep therefore cycles through every TAC of the model
  (see `fw_sweep.py`) instead of stopping at the first 408.
* **Tablets (T580/T585)** – no IMEI at all; FUS accepts the device serial
  number, so `-s` is the reliable route.
* **Dual-SIM models (J530GM, J600G, J600GT, A600GN, G610M)** – random IMEIs
  from the TAC list worked for all of them (J600G needed the serial
  `R28K60KPL9R`); J530FM needed serial `RF8J70PDA2D`.
* A burst of FUS `checkupdate` calls can trip an Incapsula WAF block on the
  download nonce endpoint (403 for ~15 min); pacing the requests avoids it.
* `J530FM`, `J600GF`, `J600GU`, `J530K/L/S`, `G610K`, `A600N`, `T585C`,
  `T585N0` have no TAC in the public TAC database — they need a real IMEI or
  serial (none found for the tablets / Korean models so far).

## Scope: Exynos 7870 only

This installer targets the **Exynos 7870 (`universal7870`) family** and the
ten devices listed above. Earlier builds of this bundle also shipped PITs
from other SoC families — they were removed:

| Removed PIT | Model | Why it was removed |
|---|---|---|
| `A3XELTE_EUR_OPEN.pit` | SM-A310F (A3 2016) | Exynos 7580, not 7870 |
| `J5XNLTE_EUR_OPEN.pit` | SM-J510F (J5 2016) | Snapdragon 415 (MSM8916), not 7870 |
| `A5Y17LTE_EUR_OPEN.pit` | SM-A520F (A5 2017) | not in the supported device list |
| `A7Y17LTE_EUR_OPEN_HIDDEN200M.pit` | SM-A720F (A7 2017) | not in the supported device list |
| `A2CORELTE_MEA_OPEN.pit` | SM-A260F (A2 Core) | `LSI7570` board template, not 7870 |

If you have a genuine stock `.pit` for one of those (or for a dual-SIM /
Korean variant of the supported models), drop it into this folder (or onto
your storage before flashing) and `scan-aroma` will pick it up automatically —
no code change needed.