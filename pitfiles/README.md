# Bundled stock PIT files — the supported Exynos 7870 devices and their CSC variants

These are Samsung **stock PIT images** pulled out of the official firmware
(CSC archive) of the supported devices, shipped inside the installer zip
(`pitfiles/`) as **reference layouts**.

At install time the Aroma script extracts all 59 of them to `/tmp/aroma/` and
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
| `A600X` | Galaxy A6 (2018) | SM-A600F / A600FN / A600G / A600GN / A600N | `A6LTE_EUR_OPEN.pit` | 4648 B | 31 | `LSI7870` | `2e5be52f55c5d993019246bd1e02720d6edd71454e5935c3cfdbbeb0642b6998` |
| `G610X` | Galaxy J7 Prime | SM-G610F / G610M / G610K / G610L / G610S | `ON7XELTE_SWA_OPEN.pit` | 4260 B | 30 | `LSI7870` | `b26f5fb692adf005191a0f5849e068781dc8a88920a7abe331a1e0322d3e329c` |
| `J530X` | Galaxy J5 (2017) / J5 Pro | SM-J530F / J530FM / J530Y / J530YM / J530K / J530L / J530S | `J5Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `6a0d12f6b421939337f5c65ac7cf33b7a6d73cf38161283c97385d9094054766` |
| `J600X` | Galaxy J6 (2018) | SM-J600F / J600FN / J600G / J600GT / J600GF / J600GU / J600L / J600N | `J6LTE_CIS_SER.pit` | 4648 B | 31 | `LSI7870` | `c092c45045bae2eab186758c3110902d2c3d96fc78fc790dabddadd6d6aa9029` |
| `J701X` | Galaxy J7 Core | SM-J701F / J701M / J701MT | `J7VELTE_SEA_OPEN.pit` | 4128 B | 29 | `LSI7870` | `18ae21c22b508e4d579e2c20527be2dd5fb1aa83dc6b52cc367eb3039e0a98f1` |
| `J710X` | Galaxy J7 (2016) | SM-J710F / J710FN / J710FQ / J710GN / J710MN / J710K | `J7XELTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `07c09ce53e389129dbb6e68a54d3b3735854bd9533759bb3444416e22f30ee42` |
| `J730X` | Galaxy J7 (2017) / J7 Pro | SM-J730F / J730G / J730GM / J730K | `J7Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `9749a6850bd8f8fe82c891a4f3e4403dc00dcbe421ec56b237b0b4c698d03427` |
| `T580` | Galaxy Tab A (2016) 10.1", Wi-Fi | SM-T580 | `GTAXLWIFI_EUR_OPEN.pit` | 3864 B | 27 | `LSI7870` | `925b33164cbdbbdc72f18185bdb186f51abd4e252bc1095694460c273bb372cb` |
| `T585` | Galaxy Tab A (2016) 10.1", LTE | SM-T585 / T585C / T585N0 | `GTAXLLTE_EUR_OPEN.pit` | 3996 B | 28 | `LSI7870` | `e6daa1cfe46f57c516ba998cb648da0586a500ac21083cbdaf325764d6b3f83d` |
| `GTANOTEX` | Galaxy Tab A 10.1 (2016) with S-Pen | SM-P580 / P583 / P585 / P585M / P585Y / P585N0 / P587 / P588C | `GTANOTEXLLTE_KOR_OPEN.pit` | 3864 B | 27 | `LSI7870` | `1da8da8bfa55b68bfa2ec694be39bf7a42a162e78d13acf09a7192771c8e6d14` |
| `GTACTIVE2` | Galaxy Tab Active 2 (Wi-Fi / LTE) | SM-T390 / T395 / T395C / T395N / T397U | `GTACTIVE2LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `db01477bad50c7de5660e3d5504b7cb42fc84347cd40494963d2b851024c341f` |
| `GTAXLAD` | Galaxy Tab Advanced 2 | SM-T583 | `GTAXLADWIFI_KOR_OPEN.pit` | 4648 B | 31 | `LSI7870` | `4a2e3cab6740ac5a78a89f93b3d6cbacfb877c0d3cbe079e35db17c736e212ca` |
| `DEGAS` | Galaxy Tab A 7.0 (2018) / BMW ConnectedDrive | SM-T230NZ / SM-T230NW | `DEGASY18WIFI_CIS_SER.pit` | 4648 B | 31 | `LSI7870` | `30a72256006efaf69313822705f18faadbd7c13ec01357c347b728782499b0e6` |
| `ON7XREF` | Galaxy J7 Prime 2 / On7 Prime (2018) | SM-G611F / G611FF / G611K / G611L / G611M / G611MT / G611S | `ON7XREFLTE_SWA_OPEN_HIDDEN100M.pit` | 3864 B | 27 | `LSI7870` | `eae4d53eeb911e0630dbcb52657978932a49a47248d6a67a4f45d253929f185c` |
| `M10LTE` | Galaxy M10 | SM-M105F / M105G / M105M / M105Y | `M10LTE_SWA_OPEN.pit` | 4648 B | 31 | `LSI7870` | `08f3774a7ab01b58134f2f0014933f7842777cb3b3b2b4ad2c23154771971244` |
| `J7TOP` | Galaxy J7 2018 / J7 Top / J7 Star | SM-J737A / J737T / J737T1 / J737U / J737S / SM-S757BL | `J7TOPLTE_USA_TMO.pit` | 4516 B | 30 | `LSI7870` | `cbab49c98c6ecff2133e538eadde737ae718d7f1579ab4e0c9e0939aa5ce0b63` |
| `J7DUOLTE` | Galaxy J7 Duo / Wide 2 | SM-J720F / SM-J720M | `J7DUOLTE_SWA_OPEN.pit` | 4780 B | 32 | `LSI7880` | `ecffcacc919203e2a8396091843100b9112cb94ecba78a39f3514ae1caa22542` |
| `A3XPREMIUMLTE` | Galaxy Feel | SC-04J | `A3XPREMIUMLTE_JPN_DCM.pit` | 4128 B | 29 | `LSI7880` | `9614a37dc76a827ee4869662fb36b2d524b0d287da6d2b038616eb2fa4e7a95a` |

* **PIT tag** – fifty-two of the fifty-nine stock PITs are tagged `LSI7870`,
  the other seven are tagged `LSI7880` (the A3 (2017) board template that
  Samsung reused for several models: Galaxy A3 (2017) `a3y17lte`, Galaxy Feel
  `A3XPREMIUMLTE`, Galaxy J7 Duo / Wide 2 `J7DUOLTE` and the US carrier boards
  of the J7 2018 `J7TOPELTE`). `pit-tool` accepts both tags, reports the real
  tag in `probe` (`pit_tag`), and refuses any other tag. Both `LSI7870` and
  `LSI7880` PITs are bundled; the templates of the same families that carry
  another tag (`LSI5410`, `MSM8916`, `MSM8x26`, `LSI7570`) are listed in the
  table further down and are **not** shipped.
* **European PITs** – most devices on the list have their European stock PIT
  bundled, i.e. the `*_EUR_OPEN.pit` template Samsung ships in the European
  CSC for that model. Several models do not use an `EUR` template at all: the
  J7 Prime (`G610`) is shipped with `ON7XELTE_SWA_OPEN.pit`, the J6 (`J600`)
  with `J6LTE_CIS_SER.pit`, the J7 Core (`J701`) with `J7VELTE_SEA_OPEN.pit`,
  the J7 Prime 2 (`G611`) with `ON7XREFLTE_SWA_OPEN_HIDDEN100M.pit`, the M10
  (`M105`) with `M10LTE_SWA_OPEN.pit`, the Tab Advanced 2 (`T583`) with
  `GTAXLADWIFI_KOR_OPEN.pit`, the T230 family (`SM-T230NW/NZ`) with
  `DEGAS2WIFI_CHN_BMW.pit` / `DEGASY18WIFI_CIS_SER.pit`, the J7 2018 (`J737`)
  with `J7TOPLTE_USA_TMO.pit`, and the S-Pen family (`GTANOTEX*`) is
  Korean/Chinese only — those are the official stock PITs of those exact models
  (see the tables on full-repair-firmware.com), not leftovers of another
  region. The Tab Active 2 (`T390/T395`) is the one added family that does use
  an `EUR` template (`GTACTIVE2LTE_EUR_OPEN` / `GTACTIVE2WIFI_EUR_OPEN`).
  The Galaxy Feel (`SC-04J`) is Japanese only (`A3XPREMIUMLTE_JPN_DCM.pit`),
  the J7 Duo / Wide 2 (`J720F/J720M`) is a SWA model
  (`J7DUOLTE_SWA_OPEN*.pit`) and the US carrier J7 2018 models
  (`J737P/R4/V/VPP`) use `J7TOPELTE_USA_SPR/USC/VZW.pit`.
* **Korean / China variants** – the Korean and Chinese models do **not** use
  the European template: the Korean J5/J5 Pro (`J530K/L/S`) use
  `J5Y17LTE_KOR_OPEN.pit`, the Korean J7 (`J730K`) `J7Y17LTE_KOR_OPEN.pit`, the
  Korean J7 Prime (`G610K/L/S`) `ON7XELTE_KOR_SKT.pit`, the Korean A6 (`A600N`)
  `A6LTE_KOR_SINGLE.pit`, the Korean J6 (`J600N`) `J6LTE_KOR_OPEN.pit`, the
  LG Uplus J6 (`J600L`) `J6LTE_KOR_LGT.pit`, the Tab A 10.1 LTE KOR/CHN
  (`T585N0` / `T585C`) `GTAXLLTE_KOR_OPEN.pit` / `GTAXLLTE_CHN_OPEN.pit` and
  the Tab A 10.1 CHN (`T580`) `GTAXLWIFI_CHN_OPEN.pit`. The S-Pen Tab A 10.1
  (2016) family (`GTANOTEX*`) is Korean/Chinese only as well: the Wi-Fi models
  ship `GTANOTEXLWIFI_KOR_OPEN.pit` (P580) / `GTANOTEXLWIFI_CHN_OPEN.pit`
  (P583), the LTE models `GTANOTEXLLTE_KOR_OPEN.pit` (P585N0),
  `GTANOTEXLLTE_KOR_OPEN_HIDDEN200M.pit` (P585/P587),
  `GTANOTEXLLTE_KOR_OPEN_HIDDEN60M.pit` (P585M/P585Y) and
  `GTANOTEXLLTE_CHN_OPEN.pit` (P588C). Ten of them came from the official
  firmware mirrors (five for the original families, five for the S-Pen
  family), the rest from the full-repair-firmware.com PIT collection (mega.nz).
  The remaining added families are regional too: the Tab Active 2
  (`T390/T395/T395C`) has `GTACTIVE2WIFI_EUR_OPEN.pit` /
  `GTACTIVE2LTE_EUR_OPEN.pit` (plus `GTACTIVE2LTE_KOR_OPEN.pit` for `T395N` and
  `GTACTIVE2LTE_USA_OPEN.pit` for `T397U`), the Tab Advanced 2 (`T583`) only
  `GTAXLADWIFI_KOR_OPEN.pit`, the T230 pair `DEGAS2WIFI_CHN_BMW.pit` (BMW,
  CHN) / `DEGASY18WIFI_CIS_SER.pit` (CIS), the J7 Prime 2 (`G611F/FF/MT`,
  `G611K/L/S`, `G611M`) `ON7XREFLTE_SWA_OPEN_HIDDEN100M.pit` /
  `ON7XREFLTE_KOR_OPEN.pit` / `ON7XREFLTE_LTN_OPEN_HIDDEN150M.pit`, the M10
  (`M105F/M/Y`, `M105G`) `M10LTE_SWA_OPEN.pit` / `M10LTE_MEA_OPEN.pit`, and the
  J7 2018 (`J737A`, `J737T/T1`, `J737U`, `J737S`, `S757BL`) `J7TOPLTE_USA_ATT`,
  `J7TOPLTE_USA_TMO`, `J7TOPLTE_USA_OPEN`, `J7TOPLTE_KOR_SKT`. All sixteen of
  these come from the PIT collection on mega.nz; see the table below for their
  real layout differences.

## CSC variants: dual-SIM, storage size and regional

Same devices, different PIT templates — Samsung ships a separate PIT when the
partition layout or signature differs (dual-SIM models, different HIDDEN/ODM
sizes for different storage sizes, regional templates). All of them are stock
files from the firmware CSC of the matching model, one per CSC family (the
sources are FUS, the firmwarefile.com Google Drive mirrors or the PIT collection
on mega.nz; see "Where the PITs came from"):

| PIT | Models | Layout difference | Source firmware | sha256 |
|---|---|---|---|---|
| `J5Y17LTE_EUR_OPEN_HIDDEN250M.pit` | SM-J530G / J530GM (J5 Pro, dual-SIM) | **different**: HIDDEN 512 000 (250 MiB) instead of 204 800 (100 MiB); USERDATA starts at sector 7 757 824 instead of 7 450 624 | SM-J530GM TCE `J530GMTCE9CUC1` | `470d25c8bd7bbde2b814738d332c3283c4655cb773d29a486529c45e458fb1e3` |
| `GTAXLWIFI_CHN_OPEN.pit` | SM-T580 (Tab A 10.1, China) | **different**: 29 entries instead of 27 — adds CARRIER, OTA and CDMA-RADIO partitions (China build with dual-SIM/CDMA radio) | SM-T580 CHN `T580CHN6CTF1` | `9de4856767415a56231fc83e1a2cf0641ad323d65f5a3ed31f44582d985ff2dd` |
| `J7Y17LTE_EUR_OPENM.pit` | SM-J730FM / J730GM (J7 Pro, dual-SIM) | identical partition table to `J7Y17LTE_EUR_OPEN.pit`; only the trailing PIT signature differs | SM-J730FM SER `J730FMXXU7CUE2` | `a18c6109b0784a2c5f6e859e83f0c77137766551e4e3b384fe76bca8a967e21f` |
| `J5Y17LTE_EUR_OPEN_J530FM.pit` | SM-J530FM (J5 Pro, dual-SIM, EU) | identical partition table to `J5Y17LTE_EUR_OPEN.pit`; only the trailing PIT signature differs | SM-J530FM SER `J530FMXXSBCUD1` | `7bf8b03b81205ca42d49a4c61848777df7a60f2dd4e43ca46155711c792fa4aa` |
| `J5Y17LTE_LTN_OPEN.pit` | SM-J530G (J5 Pro, dual-SIM, LATAM) | identical partition table to `J5Y17LTE_EUR_OPEN.pit` | SM-J530G ZTO `J530GUBS9CUG3` | `922f9b917c63adc794ea72963f7f1f71ea582882aa8d00751bf29a0f52229eda` |
| `J5Y17LTE_LTN_OPENM.pit` | SM-J530GM (J5 Pro, dual-SIM, LATAM) | identical partition table to `J5Y17LTE_EUR_OPEN.pit`; different trailing signature from `J5Y17LTE_LTN_OPEN.pit` | SM-J530GM CHO `J530GMUBS9CUG1` | `ded94a8f6f848bce0149690eac1ba94477454a650286e0f56089403b6ae29672` |
| `J6LTE_CIS_SER_OMR50M.pit` | SM-J600G / J600GT (J6, dual-SIM, LATAM) | **different**: OMR 102 400 sectors (50 MiB) instead of 40 960 (20 MiB); USERDATA starts at sector 10 766 336 instead of 10 704 896 | SM-J600GT ZTO `J600GTVJSACVD1` (also in SM-J600G XSP) | `e49abe97190f10ceddad1f16ada88d9a2a9ea3b7be13570fb01ad89ca64dca79` |
| `J6LTE_CIS_SER_ODM240M_HIDDEN100M.pit` | SM-J600GF (J6, ODM 240 MiB + HIDDEN 100 MiB) | **different**: ODM 491 520 (240 MiB) instead of 901 120 (440 MiB), HIDDEN 204 800 (100 MiB) instead of 20 480 (10 MiB), USERDATA starts at sector 10 479 616 instead of 10 704 896 | SM-J600G INS `J600GDXSACVB1` | `88208b8841a054262b312af6ae8ccd55423bb4a1927d43b6287f0e8c5cb7b8a3` |
| `A6LTE_LTN_OPEN_OMR80M.pit` | SM-A600GN (A6, dual-SIM, LATAM) | **different**: OMR 163 840 (80 MiB) instead of 40 960 (20 MiB); USERDATA starts at sector 12 056 576 instead of 11 933 696 | SM-A600GN BVO `A600GNUBUACVE2` | `72f3bc892ea57ecc9eae5a597284cbfce975a96a215307db7fe9294ef2fd5b40` |
| `ON7XELTE_LTN_OPEN_HIDDEN200M.pit` | SM-G610M (J7 Prime, dual-SIM, LATAM) | **different**: HIDDEN 409 600 (200 MiB) instead of 122 880 (60 MiB); USERDATA starts at sector 7 481 344 instead of 7 194 624 | SM-G610M ZTO `G610MUBS8CTG1` | `e13b1b0314f58698bd7bda2fe5def8aa15b4f4adde7573cb4502bf65f550ca24` |
| `J7Y17LTE_LTN_OPEN.pit` | SM-J730G / J730GM (J7 2017, dual-SIM, LATAM) | identical partition table to `J7Y17LTE_EUR_OPEN.pit` | SM-J730G ZTO `J730GUBUDCUG1` | `ec42246f4c3a30784f42b4f35fc1deb4af92901367c1e6e9e75b86bbf32acac0` |
| `GTAXLLTE_KOR_OPEN.pit` | SM-T585N0 (Tab A 10.1 LTE, Korea) | **different**: 29 entries instead of 28 — adds CARRIER 106 496 + 2048, shifting everything from PARAM up by 2048 sectors; SYSTEM 6 144 000 instead of 6 963 200; USERDATA starts at 7 194 624 instead of 8 013 824 | SM-T585N0 KOO `T585N0KOU1CSC2` | `c7a9171fbe214c476571903ab32525f9a83944513d968e50679b584712db2f85` |
| `GTAXLLTE_CHN_OPEN.pit` | SM-T585C (Tab A 10.1 LTE, China) | **different**: 30 entries instead of 28 — adds CARRIER (106 496 + 2048) and STEADY (478 208 + 2048); SYSTEM 6 144 000, USERDATA 7 194 624; the LTE sibling of `GTAXLWIFI_CHN_OPEN.pit` and it adds CP_DEBUG | SM-T585C CHC `T585CZCU5CTA1` | `731f1f865e64511c8a4e11aa30352c1b9de68703f06f0f7b75da5e76a7993269` |
| `A6LTE_KOR_SINGLE.pit` | SM-A600N (A6, Korea, single-SIM) | **different**: SYSTEM 7 929 856 instead of 8 192 000 sectors, so VENDOR/ODM/CACHE/HIDDEN/OMR/CP_DEBUG/NAD_FW shift down by 262 144; USERDATA starts at 11 671 552 instead of 11 933 696 | SM-A600N LUC `A600NKSU3CTD1` | `eae32a4362fa456b45cbc9d93e8f4a2170a330705b6f0fad8d0280033b852065` |
| `ON7XELTE_KOR_SKT.pit` | SM-G610K (J7 Prime, Korea) | identical partition table to `ON7XELTE_SWA_OPEN.pit`; only the trailing PIT signature differs | SM-G610K KTC `G610KKKU1BQL3` | `78efd9cd4f7feceb1c2ec62954b67111bc82f32fc66b55304bf55c7417560c95` |
| `J7Y17LTE_KOR_OPEN.pit` | SM-J730K (J7 Pro, Korea) | **different**: HIDDEN 122 880 (60 MiB) instead of 204 800 (100 MiB); USERDATA starts at 7 368 704 instead of 7 450 624 | SM-J730K KTC `J730KKKU4CTF3` | `c897887ef691d264ff1bb4251d97f7694c5168b9a1a0b98759ca3b1c884db642` |
| `J5Y17LTE_KOR_OPEN.pit` | SM-J530K / J530L / J530S (J5 2017 / J5 Pro, Korea) | **different**: HIDDEN 122 880 (60 MiB) instead of 204 800 (100 MiB); CP_DEBUG/NAD_FW/NAD_REFER shift down by 81 920; USERDATA starts at 7 368 704 instead of 7 450 624 (same KOR layout as `J7Y17LTE_KOR_OPEN.pit`, own trailing signature) | full-repair-firmware.com PIT collection (mega.nz), `J5Y17LTE_KOR_OPEN.pit`, 4 128 B | `c27449e71644ce7f72065394bd6149108f2f18ec91f926ba021385495d939c19` |
| `J6LTE_KOR_OPEN.pit` | SM-J600N (J6, Korea) | **different**: ODM 409 600 (200 MiB) instead of 901 120 (440 MiB); USERDATA starts at 10 213 376 instead of 10 704 896 | PIT collection (mega.nz), `J6LTE_KOR_OPEN.pit`, 4 648 B | `7be419a84f90a2252275317d78e7439e5c6862e52227a70f166141ac9d4acb55` |
| `J6LTE_KOR_LGT.pit` | SM-J600L (J6, LG Uplus) | identical partition table to `J6LTE_KOR_OPEN.pit`; only the trailing PIT signature differs | PIT collection (mega.nz), `J6LTE_KOR_LGT.pit`, 4 648 B | `b935466a4a6f838466736596f6ca45afccc245a06faf3282c8e6f80e45e53645` |
| `J6LTE_LTN_OPEN.pit` | SM-J600GU (J6, dual-SIM, LATAM) | **different**: HIDDEN 10 240 (5 MiB) instead of 20 480 (10 MiB); OMR 61 440 (30 MiB) instead of 40 960 (20 MiB); USERDATA starts at 10 715 136 instead of 10 704 896 | PIT collection (mega.nz), `J6LTE_LTN_OPEN.pit`, 4 648 B | `e7b643b406f21214be37abcff0b764cc18850a391dbed27d4b85c7cf76165edd` |
| `ON7XELTE_LTN_OPEN.pit` | SM-G610M (J7 Prime, dual-SIM, LATAM) | identical partition table to `ON7XELTE_SWA_OPEN.pit`; only the trailing PIT signature differs (the later ZTO build ships `ON7XELTE_LTN_OPEN_HIDDEN200M.pit` instead) | PIT collection (mega.nz), `ON7XELTE_LTN_OPEN.pit`, 4 260 B | `b02425f0b206a6389a2a4972ffa5d8af8b341ba7af7aeda36b7c717c3535f5e6` |
| `GTANOTEXLLTE_KOR_OPEN_HIDDEN200M.pit` | SM-P585 / SM-P587 (Tab A 10.1 S-Pen, LTE, Korea) | **different**: HIDDEN 409 600 (200 MiB) instead of 20 480 (10 MiB); CP_DEBUG moves to 8 536 064, USERDATA to 8 546 304 (base: 8 146 944 / 8 157 184) | SM-P585 ACR `P585JXU2AQC2` / `P585OJV2AQC1` | `dbbbbf47198dac3575855b66bc6f003b86c0704ee20c8f22720a4d4dccd11b59` |
| `GTANOTEXLLTE_KOR_OPEN_HIDDEN60M.pit` | SM-P585M / P585Y (Tab A 10.1 S-Pen, LTE, Korea) | **different**: HIDDEN 122 880 (60 MiB) instead of 20 480 (10 MiB); CP_DEBUG at 8 249 344, USERDATA at 8 259 584 | SM-P585M BVO `P585MUBU2CTA1` / `P585MUUB2CTA1` | `f4f7b2ac2585c31658d36c4e4b42086e19c91f31d0cfbbd6d48cf1652865b644` |
| `GTANOTEXLWIFI_KOR_OPEN.pit` | SM-P580 (Tab A 10.1 S-Pen, Wi-Fi, Korea) | identical partition table to `GTANOTEXLLTE_KOR_OPEN.pit` (27 entries, HIDDEN 10 MiB); only the trailing PIT signature differs | PIT collection (mega.nz), `GTANOTEXLWIFI_KOR_OPEN.pit`, 3 864 B | `c510d5d4a01dbfddb3068c76a13d473390707ef170d9aa367dc650cb62825d6e` |
| `GTANOTEXLLTE_CHN_OPEN.pit` | SM-P588C (Tab A 10.1 S-Pen, LTE, China) | **different**: 28 entries instead of 27 — adds CDMA-RADIO 8 192 at 282 624 and PERSDATA 24 576 at 476 160; RADIO 180 224 at 290 816, RESERVED2 5 120 at 502 784, SYSTEM 5 947 392 at 507 904 (instead of 7 323 648 at 393 216), no HIDDEN, CP_DEBUG at 6 864 896, USERDATA at 6 875 136 | SM-P588C CHC `P588CZCU3CSI1` / `P588CCHC3CSI1` | `f5f2b8ee8a6d2372e1739c4c120b0b98334f90160dfde40e0db92e590929d63c` |
| `GTANOTEXLWIFI_CHN_OPEN.pit` | SM-P583 (Tab A 10.1 S-Pen, Wi-Fi, China) | identical partition table to `GTANOTEXLLTE_CHN_OPEN.pit` (28 entries); only the trailing PIT signature differs | SM-P583 CHN `P583ZCU3CSI1` / `P583CHN3CSI1` | `7899a701396500b126e4b7eea5d04794016a2a7f8183581f56a876081d01eb48` |
| `GTACTIVE2WIFI_EUR_OPEN.pit` | SM-T390 (Tab Active 2, Wi-Fi) | **different**: 27 entries instead of 29 — no CARRIER (2 048 at 106 496); SYSTEM at 475 136 (instead of 491 520), CACHE 409 600 at 6 766 592, HIDDEN 204 800 at 7 176 192, CP_DEBUG at 7 380 992, USERDATA at 7 432 192 | PIT collection (mega.nz), 3 864 B | `a1004661c46f7b4b8f9a32c747258ad00909cf727227aa456e88b0939c6275ab` |
| `GTACTIVE2LTE_KOR_OPEN.pit` | SM-T395N (Tab Active 2, Korea) | identical partition table to `GTACTIVE2WIFI_EUR_OPEN.pit` (27 entries); only the trailing PIT signature differs | PIT collection (mega.nz), 3 864 B | `d41b6ca2a1dd85c6cce5fd46b01c5e89c6018e6d7ed5a540e054657a8a58b89f` |
| `GTACTIVE2LTE_USA_OPEN.pit` | SM-T397U (Tab Active 2, USA) | **different**: 27 entries — no CARRIER at 106 496; CACHE 1 228 800 (600 MiB) instead of 409 600 at 6 766 592, CARRIER 30 720 at 7 995 392, CP_DEBUG at 8 026 112, USERDATA at 8 077 312 | PIT collection (mega.nz), 3 864 B | `ca4cbffb1dac1830b850dccfada06eaf773da0731502af3c096eaa4e097729fd` |
| `DEGAS2WIFI_CHN_BMW.pit` | SM-T230NW (BMW ConnectedDrive) | **different**: 29 entries instead of 31 — adds CARRIER 2 048 at 106 496 and CDMA-RADIO 8 192 at 284 672, no VENDOR/ODM/OMR; SYSTEM 7 372 800 at 507 904, CACHE 819 200 at 7 880 704, HIDDEN 122 880 at 8 699 904, USERDATA at 8 822 784 | PIT collection (mega.nz), 4 128 B | `165041246daa6d5818eeb2e2c6a151f765fe5e4629ed17961ebc05935843fc0a` |
| `ON7XREFLTE_KOR_OPEN.pit` | SM-G611K / G611L / G611S (J7 Prime 2, Korea) | **different**: HIDDEN 122 880 (60 MiB) instead of 204 800 (100 MiB); CP_DEBUG at 7 151 616, USERDATA at 7 204 864 | PIT collection (mega.nz), 3 864 B | `79f84e47b1d8a8fd319f6c5daaf91644e6a1aadac6ce635c16486753266b9656` |
| `ON7XREFLTE_LTN_OPEN_HIDDEN150M.pit` | SM-G611M (J7 Prime 2, LATAM) | **different**: HIDDEN 307 200 (150 MiB) instead of 204 800 (100 MiB); CP_DEBUG at 7 335 936, USERDATA at 7 389 184 | PIT collection (mega.nz), 3 864 B | `ce201edf3c42fd5b6ec65d3ac758dc6e7952c9cb14aaf8ac79a3d9719e3e7d19` |
| `M10LTE_MEA_OPEN.pit` | SM-M105G (M10, MEA) | **different**: ODM 344 064 instead of 425 984, HIDDEN 20 480 (10 MiB) instead of 104 448; CACHE at 6 324 224, CP_DEBUG at 6 565 888, USERDATA at 6 617 088 | PIT collection (mega.nz), 4 648 B | `d53267e2929b82b70b407e177ff16cabaaa97ed9958a68e66b3cbf2473b0498f` |
| `J7TOPLTE_USA_ATT.pit` | SM-J737A (J7 2018, AT&T) | **different**: SYSTEM 5 734 400 instead of 6 144 000, VENDOR 622 592 instead of 819 200; ODM at 6 832 128, CACHE at 7 241 728, OMR at 7 856 128, CP_DEBUG at 7 897 088, USERDATA at 7 948 288 | PIT collection (mega.nz), 4 516 B | `3ec2378c3c471c8141d1f6fec906eeca021bb27fd587a947493df509860cdf51` |
| `J7TOPLTE_USA_OPEN.pit` | SM-J737U (J7 2018, US unlocked) | identical partition table to `J7TOPLTE_USA_TMO.pit`; only the trailing PIT signature differs | PIT collection (mega.nz), 4 516 B | `7013cc9c3b283efed5d6d9c13e65064d9e24717637c80f65f46537f3a72ca112` |
| `J7TOPLTE_KOR_SKT.pit` | SM-J737S (J7 2018, Korea SKT) | **different**: 31 entries instead of 30 — adds HIDDEN 20 480 at 8 478 720; SYSTEM 5 947 392, VENDOR 1 032 192, ODM 409 600 at 7 454 720, CACHE 614 400 at 7 864 320, OMR 40 960 at 8 499 200, CP_DEBUG at 8 540 160, USERDATA at 8 591 360 | PIT collection (mega.nz), 4 648 B | `121962c5935e1cd9825e019efb3dbd2fed52d02010593ffe98d8e9fc06b2b74a` |
| `J7TOPELTE_USA_SPR.pit` | SM-J737P (J7 2018, Sprint) | **different**: 32 entries vs 30 — adds CARRIER 92 160 at 7 643 136, no HIDDEN; SYSTEM 5 537 792, VENDOR 851 968, ODM 212 992, CACHE 614 400, OMR 40 960, USERDATA at 7 827 456 | PIT collection (mega.nz), 4 780 B | `c71697b4df62c550fa8895dd6bffbb7c89764bc8130ec1b9ce7b05e156070719` |
| `J7TOPELTE_USA_USC.pit` | SM-J737R4 (J7 2018, US Cellular) | **different**: same as `J7TOPELTE_USA_SPR.pit` except ODM 409 600 (instead of 212 992) — CACHE at 7 225 344, CARRIER 92 160 at 7 839 744, USERDATA at 8 024 064 | PIT collection (mega.nz), 4 780 B | `544fde8869512958c1ba23891901d0abe13157210580da145ac1511ea568e651` |
| `J7TOPELTE_USA_VZW.pit` | SM-J737V / J737VPP (J7 2018, Verizon) | **different**: VENDOR 425 984, ODM 163 840, CACHE 966 656, CARRIER 32 768 at 7 520 256, USERDATA at 7 645 184 | PIT collection (mega.nz), 4 780 B | `f257ae77ee85acaeb190347052bfd217e1f673edbff2a61205a1a3689f9ab1d5` |
| `J7DUOLTE_SWA_OPEN.pit` | SM-J720F (J7 Duo / Wide 2) | the base layout of this family: 32 entries, SYSTEM 8 192 000, VENDOR 1 032 192, ODM 819 200, CACHE 614 400, HIDDEN 20 480, OMR 40 960, USERDATA at 11 180 032 | PIT collection (mega.nz), 4 780 B | `ecffcacc919203e2a8396091843100b9112cb94ecba78a39f3514ae1caa22542` |
| `J7DUOLTE_SWA_OPEN_OMR80M.pit` | SM-J720M (J7 Duo / Wide 2) | **different**: OMR 163 840 (80 MiB) instead of 40 960 (20 MiB); CP_DEBUG at 11 251 712, USERDATA at 11 302 912 (base: 11 128 832 / 11 180 032) | PIT collection (mega.nz), 4 780 B | `0d098bce4a57e0bc6ab886a2511732e969c1498eca15e2d896c23eb970f2eaf9` |
| `A3XPREMIUMLTE_JPN_DCM.pit` | SC-04J (Galaxy Feel, Japan) | the base layout of this family: 29 entries — SYSTEM 6 356 992, CACHE 409 600, HIDDEN 20 480, CP_DEBUG at 7 278 592, USERDATA at 7 331 840; no VENDOR/ODM/OMR/CARRIER (the A3 (2017) board layout, tagged `LSI7880`) | PIT collection (mega.nz), 4 128 B | `9614a37dc76a827ee4869662fb36b2d524b0d287da6d2b038616eb2fa4e7a95a` |

The J6, A6 and J7 Prime variants are the concrete storage-size differences:
the J6 (`J600GF`) has 240 MiB ODM + 100 MiB HIDDEN, the A6 (`A600GN`) 80 MiB
OMR, the J7 Prime (`G610M`) 200 MiB HIDDEN — using the wrong one leaves
`odm.img` / `omr.img` / `hidden.img` mismatched.

`J5Y17LTE_EUR_OPEN_HIDDEN250M.pit` (SM-J530G / J530GM, the 250 MiB HIDDEN
J5 Pro) ships in the **SM-J530GM TCE** firmware (`J530GMTCE9CUC1`) — the other
J530G/J530GM CSCs (ZTO, XSP, XNZ, XTC, TTT, BVO, PEO, TPA, ZVV, CHO) ship
`J5Y17LTE_LTN_OPEN.pit` or `J5Y17LTE_LTN_OPENM.pit`, and the 2018 EU build that
also carried it (`J530FXXU3BRL1`) is no longer served. Every J530F/J530FM EU
CSC ships the plain `J5Y17LTE_EUR_OPEN.pit`.

**The six Korean/China PITs (`GTAXLLTE_KOR_OPEN`, `GTAXLLTE_CHN_OPEN`,
`A6LTE_KOR_SINGLE`, `ON7XELTE_KOR_SKT`, `J7Y17LTE_KOR_OPEN`,
`J5Y17LTE_KOR_OPEN`) were the last missing variants of the supported models.**
Five of them are not served by FUS for the Korean carrier models and were taken
from the official 4/5-file firmware zips mirrored on firmwarefile.com
(Google Drive) and unpacked with `gdown`; `J5Y17LTE_KOR_OPEN.pit` (the
J530K/L/S KOR template, whose firmware is not downloadable anywhere) came
from the full-repair-firmware.com PIT collection on mega.nz. Every one of them
differs from its European twin in a real way except `ON7XELTE_KOR_SKT`, which
is layout-identical to `ON7XELTE_SWA_OPEN`.

**The nineteen families are now complete**: every `LSI7870` or `LSI7880` stock
PIT that full-repair-firmware.com's PIT collection lists for the supported
Exynos 7870 devices (A320X, A600X, G610X, J530X, J701X, J710X, J730X, J600X,
T580, T585, the S-Pen Tab A 10.1 2016 family
P580/P583/P585/P585M/P585Y/P585N0/P587/P588C (`GTANOTEX*`), Tab Active 2
`T390/T395/T395C/T395N/T397U` (`GTACTIVE2*`), Tab Advanced 2 `T583`
(`GTAXLAD*`), the T230 pair `SM-T230NW/NZ` (`DEGAS*`), J7 Prime 2 / On7 Prime
2018 `G611F/FF/K/L/M/MT/S` (`ON7XREF*`), M10 `M105F/G/M/Y` (`M10LTE*`), J7 2018
/ J7 Top / J7 Star `J737A/T/T1/U/V/R4/S/VPP` + `S757BL` (`J7TOP*`,
`J7TOPELTE*`), Galaxy Feel `SC-04J` (`A3XPREMIUMLTE*`) and Galaxy J7 Duo / Wide 2
`J720F/J720M` (`J7DUOLTE*`) is bundled (59 files), plus the FUS-sourced
LTN/HIDDEN250M variants that the collection does not list.

### Templates of these families that are NOT bundled (other PIT tags)

The added families also have stock PIT templates that are **not** `LSI7870` /
`LSI7880` and are therefore not part of this installer:

| PIT | Model(s) | PIT tag | Why it is not bundled |
|---|---|---|---|
| `GT58LTE_EUR_OPEN.pit` | SM-T355 / T355C (Galaxy Tab Advanced) | `MSM8916` | Snapdragon 410 |
| `GT58LTE_SEA_XSA.pit` | SM-T355Y (Galaxy Tab Advanced) | `MSM8916` | Snapdragon 410 |
| `DEGASWIFI_HIDDEN_100M.pit` | SM-T230 (Tab A 7.0) | `LSI5410` | not 7870 |
| `DEGASWIFI_USA.pit` | SM-T230NU (Tab A 7.0, USA) | `LSI5410` | not 7870 |
| `DEGASWIFIDTV_LTN_OPEN.pit` | SM-T230NT (Tab A 7.0, DTV) | `MSM8x26` | Snapdragon 400 |
| `A2CORELTE_MEA_OPEN.pit` | SM-A260F (Galaxy A2 Core) | `LSI7570` | a2corelte board, the one excluded device |

## Bundle size and the scan cap

The bundled set is 59 PITs. `pit-tool scan-aroma` used to keep at most 32
PITs in its selectbox and silently dropped the rest, so the cap was raised
to 96 (`SCAN_MAX_PITS` in `src/pit-tool/pit_tool.c`) and the arm64
`pit-tool` was rebuilt; `scan-aroma --dir pitfiles` now reports
`pitcount=59`.

## How the CSC sweep was done

FUS serves one firmware per (model, CSC) pair. The full pair list was probed
against `fota-cloud-dn.ospserver.net/firmware/<CSC>/<model>/version.xml`
(478 pairs across the 45 model variants of the original 10 families) and the PITs of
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
| SM-A600N | KOO | `A6LTE_KOR_SINGLE` (KOR template; firmwarefile.com Google Drive mirror of SM-A600N LUC) |
| SM-G610F | ACR AFG AFR BNG CAM DKR ECT EGY INS KSA LAO LYS MM1 MYM NPL PAK SIN THL THR TUN XFE XID XME XNZ XSG XSP | `ON7XELTE_SWA_OPEN` |
| SM-G610M | ANC ARO BVO CHO ICE PEO PGU TCE TGP TPA TTT ZTM ZTO ZVV | `ON7XELTE_LTN_OPEN_HIDDEN200M` (ZTO) |
| SM-G610Y | GLB SMA XTC | `ON7XELTE_SWA_OPEN` (XTC) |
| SM-G610L / G610S | — | `ON7XELTE_KOR_SKT` (PIT collection) |
| SM-G610K | KTC | `ON7XELTE_KOR_SKT` (firmwarefile.com Google Drive mirror of SM-G610K KTC) |
| SM-J530F | 35 CSCs (EU + MEA) | `J5Y17LTE_EUR_OPEN` |
| SM-J530FM | CAC SEK SER SKZ | `J5Y17LTE_EUR_OPEN_J530FM` (SER) |
| SM-J530G | BVO PEO TPA TTT ZTO ZVV | `J5Y17LTE_LTN_OPEN` (ZTO) |
| SM-J530GM | CHO TCE | `J5Y17LTE_LTN_OPENM` (CHO), `J5Y17LTE_EUR_OPEN_HIDDEN250M` (TCE) |
| SM-J530Y | CAM LAO MYM XID XME XNZ | `J5Y17LTE_EUR_OPEN` (XME) |
| SM-J530YM | THL | (pending sweep) |
| SM-J600F | 17 CSCs | `J6LTE_CIS_SER` |
| SM-J600FN | 19 CSCs | (same CIS/SER template) |
| SM-J600G | 23 CSCs | `J6LTE_CIS_SER_OMR50M` (XSP), `J6LTE_CIS_SER_ODM240M_HIDDEN100M` (INS) |
| SM-J600GU | — | `J6LTE_LTN_OPEN` (PIT collection) |
| SM-J600L | — | `J6LTE_KOR_LGT` (PIT collection) |
| SM-J600N | — | `J6LTE_KOR_OPEN` (PIT collection) |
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
| SM-T585C | CHC | `GTAXLLTE_CHN_OPEN` (firmwarefile.com Google Drive mirror of SM-T585C CHC) |
| SM-T585N0 | KOO | `GTAXLLTE_KOR_OPEN` (firmwarefile.com Google Drive mirror of SM-T585N0 KOO) |
| SM-T390 | — | `GTACTIVE2WIFI_EUR_OPEN` (PIT collection) |
| SM-T395 / T395C | — | `GTACTIVE2LTE_EUR_OPEN` (PIT collection) |
| SM-T395N | — | `GTACTIVE2LTE_KOR_OPEN` (PIT collection) |
| SM-T397U | — | `GTACTIVE2LTE_USA_OPEN` (PIT collection) |
| SM-T583 | — | `GTAXLADWIFI_KOR_OPEN` (PIT collection) |
| SM-T230NW | CHN (BMW) | `DEGAS2WIFI_CHN_BMW` (PIT collection) |
| SM-T230NZ | CIS | `DEGASY18WIFI_CIS_SER` (PIT collection) |
| SM-G611F / G611FF / G611MT | — | `ON7XREFLTE_SWA_OPEN_HIDDEN100M` (PIT collection) |
| SM-G611K / G611L / G611S | — | `ON7XREFLTE_KOR_OPEN` (PIT collection) |
| SM-G611M | — | `ON7XREFLTE_LTN_OPEN_HIDDEN150M` (PIT collection) |
| SM-M105F / M105M / M105Y | — | `M10LTE_SWA_OPEN` (PIT collection) |
| SM-M105G | — | `M10LTE_MEA_OPEN` (PIT collection) |
| SM-J737A | — | `J7TOPLTE_USA_ATT` (PIT collection) |
| SM-J737T / J737T1 / SM-S757BL | — | `J7TOPLTE_USA_TMO` (PIT collection) |
| SM-J737U | — | `J7TOPLTE_USA_OPEN` (PIT collection) |
| SM-J737S | — | `J7TOPLTE_KOR_SKT` (PIT collection) |
| SM-J737P | — | `J7TOPELTE_USA_SPR` (PIT collection) |
| SM-J737R4 | — | `J7TOPELTE_USA_USC` (PIT collection) |
| SM-J737V / J737VPP | — | `J7TOPELTE_USA_VZW` (PIT collection) |
| SM-J720F | — | `J7DUOLTE_SWA_OPEN` (PIT collection) |
| SM-J720M | — | `J7DUOLTE_SWA_OPEN_OMR80M` (PIT collection) |
| SC-04J (Galaxy Feel) | DCM (Japan) | `A3XPREMIUMLTE_JPN_DCM` (PIT collection) |
| SM-P580 | — | `GTANOTEXLWIFI_KOR_OPEN` (PIT collection, mega.nz — the only SM-P580 firmware mirror is mediafire) |
| SM-P583 | CHN | `GTANOTEXLWIFI_CHN_OPEN` (firmwarefile.com Google Drive mirror of SM-P583 CHN) |
| SM-P585 | ACR | `GTANOTEXLLTE_KOR_OPEN_HIDDEN200M` (firmwarefile.com Google Drive mirror of SM-P585 ACR) |
| SM-P585M | BVO | `GTANOTEXLLTE_KOR_OPEN_HIDDEN60M` (firmwarefile.com Google Drive mirror of SM-P585M BVO) |
| SM-P585N0 | KOO | `GTANOTEXLLTE_KOR_OPEN` (firmwarefile.com Google Drive mirror of SM-P585N0 KOO) |
| SM-P585Y | — | same `GTANOTEXLLTE_KOR_OPEN_HIDDEN60M` template (not separately sourced) |
| SM-P587 | — | same `GTANOTEXLLTE_KOR_OPEN_HIDDEN200M` template (not separately sourced) |
| SM-P588C | CHC | `GTANOTEXLLTE_CHN_OPEN` (firmwarefile.com Google Drive mirror of SM-P588C CHC) |
| SM-J530K | KTC | `J5Y17LTE_KOR_OPEN` (PIT collection, mega.nz) — firmware still not downloadable (FUS 408; Drive/AFH/DropBox/OneDrive/mediafire/samfw dead or gated) |
| SM-J530L | LUC | `J5Y17LTE_KOR_OPEN` (same PIT) |
| SM-J530S | SKC | `J5Y17LTE_KOR_OPEN` (same PIT) |
| SM-J730K | KTC | `J7Y17LTE_KOR_OPEN` (firmwarefile.com Google Drive mirror of SM-J730K KTC) |

## Where the PITs came from

All 59 bundled files are **unmodified `*.pit` extracted from Samsung's official
firmware** — the PIT lives inside the CSC tar of the firmware archive
(`CSC_<CSC>_<model>...tar.md5` → `*.pit`). Firmware was downloaded with the
GitHub downloader fork [`ananjaser1211/samloader`](https://github.com/ananjaser1211/samloader)
(`python -m samloader -m <MODEL> -r <CSC> -i <TAC|IMEI> download`, FUS
`neofussvr.sslcs.cdngc.net`; `-s <SERIAL>` for devices without a usable
IMEI), then the zip was decrypted, the `CSC*` tar unpacked and every `.pit`
inside copied out. The firmware archives were deleted afterwards.

FUS does not serve the Korean carrier models at all (408 for every TAC of
`J530K/L/S`, no KTC/LUC/SKC CSCs for the J5, and nothing for `G610K`,
`J730K`, `A600N`, `T585C`, `T585N0`), so those five PITs came from a second
route: the official 4/5-file firmware zips mirrored on **firmwarefile.com**
(Google Drive mirror, downloaded with `gdown`, archives deleted afterwards).

**Four more PITs (J6 KOR/LGT/LTN, G610M LTN) came from the same PIT
collection**: it lists one stock PIT per model family on mega.nz (public
links, no account). Every file was downloaded with an anonymous mega session,
checked with `pit-tool info` and diffed against its European twin before it
was bundled: `J6LTE_KOR_OPEN.pit` (J600N), `J6LTE_KOR_LGT.pit` (J600L),
`J6LTE_LTN_OPEN.pit` (J600GU) and `ON7XELTE_LTN_OPEN.pit` (G610M).

**Sixteen more PITs (the remaining `LSI7870` devices of the user's list) came
from the same PIT collection**, on the per-model pages of
full-repair-firmware.com: Tab Active 2 (`GTACTIVE2WIFI_EUR_OPEN`,
`GTACTIVE2LTE_EUR_OPEN`, `GTACTIVE2LTE_KOR_OPEN`, `GTACTIVE2LTE_USA_OPEN`),
Tab Advanced 2 (`GTAXLADWIFI_KOR_OPEN`), the T230 pair (`DEGASY18WIFI_CIS_SER`,
`DEGAS2WIFI_CHN_BMW`), J7 Prime 2 / On7 Prime 2018
(`ON7XREFLTE_SWA_OPEN_HIDDEN100M`, `ON7XREFLTE_KOR_OPEN`,
`ON7XREFLTE_LTN_OPEN_HIDDEN150M`), M10 (`M10LTE_SWA_OPEN`, `M10LTE_MEA_OPEN`)
and J7 2018 / J7 Top / J7 Star (`J7TOPLTE_USA_TMO`, `J7TOPLTE_USA_ATT`,
`J7TOPLTE_USA_OPEN`, `J7TOPLTE_KOR_SKT`). Every one was checked with
`pit-tool info` and is tagged `LSI7870`. Six further templates of the same
families — `A3XPREMIUMLTE_JPN_DCM` (Galaxy Feel SC-04J), `J7DUOLTE_SWA_OPEN`
and `J7DUOLTE_SWA_OPEN_OMR80M` (J7 Duo / Wide 2) and `J7TOPELTE_USA_SPR`,
`J7TOPELTE_USA_USC`, `J7TOPELTE_USA_VZW` (J7 2018, US carriers) — are tagged
`LSI7880` and are bundled too (the A3 (2017) board template is accepted next
to `LSI7870`; 53 -> 59 PITs); the templates tagged `LSI5410`, `MSM8916` or
`MSM8x26` were **not** bundled (see the "NOT bundled" table above).

Only `LSI7870` and `LSI7880` PITs ship. `pit-tool` reads either tag, so no
code change was needed for the `LSI7880` templates; the one device on the list
that is not bundled at all is the Galaxy A2 Core (`A2CORELTE_MEA_OPEN.pit`,
`LSI7570`), by request.

**The S-Pen family (SM-P580/P583/P585/P585M/P585N0/P585Y/P587/P588C,
`GTANOTEX*`)** is the other `universal7870` tablet family (`gtanotexllte` /
`gtanotexlwifi` bootloaders). Five of its six PIT templates were pulled out of
the official firmware CSC archives mirrored on firmwarefile.com (Google Drive,
`gdown`, archives deleted afterwards): `GTANOTEXLLTE_KOR_OPEN.pit` (SM-P585N0
KOO), `GTANOTEXLLTE_KOR_OPEN_HIDDEN200M.pit` (SM-P585 ACR),
`GTANOTEXLLTE_KOR_OPEN_HIDDEN60M.pit` (SM-P585M BVO),
`GTANOTEXLLTE_CHN_OPEN.pit` (SM-P588C CHC) and `GTANOTEXLWIFI_CHN_OPEN.pit`
(SM-P583 CHN). The sixth, `GTANOTEXLWIFI_KOR_OPEN.pit` (SM-P580), has no
reachable firmware (the only SM-P580 mirror is mediafire) and comes from the
collection's S-Pen page (mega.nz). The collection's copies of `HIDDEN200M`,
`HIDDEN60M` and `WIFI_CHN` have the same partition tables as the firmware
copies and differ only in the trailing 256-byte build signature (plus a 4-byte
revision field at offset 3 592 for the 27-entry templates: 2 vs 3), so the
firmware copies are bundled; the collection's `GTANOTEXLLTE_CHN_OPEN.pit` is
byte-identical to the firmware copy. All six are tagged `LSI7870`.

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
| `GTAXLLTE_KOR_OPEN.pit` | `T585N0KOU1CSC2_T585N0KOO1CSC2_KOO_4file.zip` (2 072 896 820 B) | SM-T585N0 | KOO · `T585N0KOU1CSC2` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `GTAXLLTE_CHN_OPEN.pit` | `T585CZCU5CTA1_T585CCHC5CTA1_CHC_4file.zip` (1 804 189 603 B) | SM-T585C | CHC · `T585CZCU5CTA1` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `A6LTE_KOR_SINGLE.pit` | `A600NKSU3CTD1_A600NOKR3CTD1_LUC_5file.zip` (3 754 814 841 B) | SM-A600N | LUC · `A600NKSU3CTD1` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `ON7XELTE_KOR_SKT.pit` | `G610KKKU1BQL3_G610KKTC1BQL3_KTC_4file.zip` (2 208 874 921 B) | SM-G610K | KTC · `G610KKKU1BQL3` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `J7Y17LTE_KOR_OPEN.pit` | `J730KKKU4CTF3_J730KKTC4CTF3_KTC_4file.zip` (2 924 509 135 B) | SM-J730K | KTC · `J730KKKU4CTF3` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `J5Y17LTE_KOR_OPEN.pit` | full-repair-firmware.com PIT collection (mega.nz `7RdAnYDA!4OKnUWBV0duvy_NNC4ekQt7g48iXQIk1nJnI7-DU9XM`, 4 128 B) | SM-J530K/L/S | KOR template (firmware `J530KKKU7CUD2` KTC not downloadable) | mega.nz anonymous session |
| `J6LTE_KOR_OPEN.pit` | PIT collection (mega.nz `2d8nwICY!e6K_AmwhBI1ctaj6TXGE5BGU7XRHcI8--SNiLP-U424`, 4 648 B) | SM-J600N | KOR template | mega.nz anonymous session |
| `J6LTE_KOR_LGT.pit` | PIT collection (mega.nz `OR13EK5S!wr8aCxoCiHXtRTnuLuO6kjT4H0uXPSO3OKnUQe4P5G0`, 4 648 B) | SM-J600L | LGT template | mega.nz anonymous session |
| `J6LTE_LTN_OPEN.pit` | PIT collection (mega.nz `3EsXWIAK!iA-EkkaQwGs9u08YHkMvuI5GoRGlvoq5r3NV2EuBdHc`, 4 648 B) | SM-J600GU | LTN template | mega.nz anonymous session |
| `ON7XELTE_LTN_OPEN.pit` | PIT collection (mega.nz `iIMDXQiT!ta57TRVqHBvYlM7O1pO29DN-5ul-RQqhIktTcyN_Cns`, 4 260 B) | SM-G610M | LTN template | mega.nz anonymous session |
| `GTACTIVE2WIFI_EUR_OPEN.pit` | PIT collection (mega.nz `fBMlWIyJ!Sk09cQmmomXsJe2twT5Kl-pBe3MLV5mfFNVXMKNPUtw`, 3 864 B) | SM-T390 | EUR template | mega.nz anonymous session |
| `GTACTIVE2LTE_EUR_OPEN.pit` | PIT collection (mega.nz `CEcTXYSS!YuJeWtiHzGTZSkL2MTEn5Hzyvje8Lb9X7cKDVw0PYGA`, 4 128 B) | SM-T395 / T395C | EUR template | mega.nz anonymous session |
| `GTACTIVE2LTE_KOR_OPEN.pit` | PIT collection (mega.nz `7YNDnQqQ!IkfcoWx4n0QeIc-M2dnCvjUaAPDhisyj6QibJrOleUY`, 3 864 B) | SM-T395N | KOR template | mega.nz anonymous session |
| `GTACTIVE2LTE_USA_OPEN.pit` | PIT collection (mega.nz `WU0B2KYR#gKZpms5ZpoJBwka2MBeMQK18QbnOfW9mU_p9kELR_50`, 3 864 B) | SM-T397U | USA template | mega.nz anonymous session |
| `GTAXLADWIFI_KOR_OPEN.pit` | PIT collection (mega.nz `SE8jSboA!o7d_zayAa6-EqsquhJXGfQ8y-6yxqzt8RiAayuDvyVk`, 4 648 B) | SM-T583 | KOR template | mega.nz anonymous session |
| `DEGASY18WIFI_CIS_SER.pit` | PIT collection (mega.nz `rVkQFKBC!qYUwmSlAXdsi04CxSvsKOMCw85YQruMrVJn1J23KJMo`, 4 648 B) | SM-T230NZ | CIS template | mega.nz anonymous session |
| `DEGAS2WIFI_CHN_BMW.pit` | PIT collection (mega.nz `OB0iFICJ!QDRzJ-2WTO9-6YkrFLGBXuGfdUGekutkWcvR3BTc2us`, 4 128 B) | SM-T230NW | CHN / BMW template | mega.nz anonymous session |
| `ON7XREFLTE_SWA_OPEN_HIDDEN100M.pit` | PIT collection (mega.nz `fUkUUYwa!N0Ps-XQqLva7x0Uag-jMom9qlfqMPadZk7ufNYlJV40`, 3 864 B) | SM-G611F / FF / MT | SWA template | mega.nz anonymous session |
| `ON7XREFLTE_KOR_OPEN.pit` | PIT collection (mega.nz `eBtw2I6T!qALiHjtB0tRI-ik_msYmxvlWIrx0MqNQToIDIBRRES4`, 3 864 B) | SM-G611K / L / S | KOR template | mega.nz anonymous session |
| `ON7XREFLTE_LTN_OPEN_HIDDEN150M.pit` | PIT collection (mega.nz `bAtWRCgJ!oeL_SMoLBXGEcJ05VpOL3eQmhAItl-n_S7SeOuatTWU`, 3 864 B) | SM-G611M | LTN template | mega.nz anonymous session |
| `M10LTE_SWA_OPEN.pit` | PIT collection (mega.nz `HIsARSAZ!x001ealI8WTc_U5i5T9UH2slTnEDRQ8O-a3DNgMhlYY`, 4 648 B) | SM-M105F / M105M / M105Y | SWA template | mega.nz anonymous session |
| `M10LTE_MEA_OPEN.pit` | PIT collection (mega.nz `iBtCgaLD!7gC8652agnbIb9rfBH1Wt2s-uy12RtFyK-bpDN2e8PA`, 4 648 B) | SM-M105G | MEA template | mega.nz anonymous session |
| `J7TOPLTE_USA_TMO.pit` | PIT collection (mega.nz `vRtHlSSJ!hQFBnOqFOdheEtgmZo_XXsNKlt0G5j6PAuj4CQ5eQ8E`, 4 516 B) | SM-J737T / J737T1, SM-S757BL | USA T-Mobile template | mega.nz anonymous session |
| `J7TOPLTE_USA_ATT.pit` | PIT collection (mega.nz `uN83XY4S!n8K34OvoOR7PSkN_YwemZAQSdJ4w4QndWKwqsiSoQU8`, 4 516 B) | SM-J737A | USA AT&T template | mega.nz anonymous session |
| `J7TOPLTE_USA_OPEN.pit` | PIT collection (mega.nz `eBtRlIZa!Un3i2LiVP2oc8YzyoyPpZMjhG13nXa5LZVXdqKJUuPE`, 4 516 B) | SM-J737U | USA open template | mega.nz anonymous session |
| `J7TOPLTE_KOR_SKT.pit` | PIT collection (mega.nz `OZ8z0IBa!8Fbdc0VeCTxW6twJRL5Xr7GgaFivTwlNphBTcZjxj6E`, 4 648 B) | SM-J737S | KOR SKT template | mega.nz anonymous session |
| `J7TOPELTE_USA_SPR.pit` | PIT collection (mega.nz, FRF `galaxy-j7-2018-sm-j737xx` page, 4 780 B) | SM-J737P | USA Sprint template | mega.nz anonymous session |
| `J7TOPELTE_USA_USC.pit` | PIT collection (mega.nz, FRF `galaxy-j7-2018-sm-j737xx` page, 4 780 B) | SM-J737R4 | USA US Cellular template | mega.nz anonymous session |
| `J7TOPELTE_USA_VZW.pit` | PIT collection (mega.nz, FRF `galaxy-j7-2018-sm-j737xx` page, 4 780 B) | SM-J737V / J737VPP | USA Verizon template | mega.nz anonymous session |
| `J7DUOLTE_SWA_OPEN.pit` | PIT collection (mega.nz, FRF `galaxy-j7-duo-sm-j720xx` page, 4 780 B) | SM-J720F | SWA template | mega.nz anonymous session |
| `J7DUOLTE_SWA_OPEN_OMR80M.pit` | PIT collection (mega.nz, FRF `galaxy-j7-duo-sm-j720xx` page, 4 780 B) | SM-J720M | SWA OMR 80 MiB template | mega.nz anonymous session |
| `A3XPREMIUMLTE_JPN_DCM.pit` | PIT collection (mega.nz, FRF `galaxy-feel-sc-04j` page, 4 128 B) | SC-04J | JPN DCM template | mega.nz anonymous session |
| `GTANOTEXLLTE_KOR_OPEN.pit` | `SM-P585N0_P585N0KOU1CSH2_P585N0KOO1CSH2_KOO_4file.zip` (2 128 959 778 B) | SM-P585N0 | KOO · `P585N0KOU1CSH2` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `GTANOTEXLLTE_KOR_OPEN_HIDDEN200M.pit` | `P585JXU2AQC2_P585OJV2AQC1_ACR_4file.zip` (1 944 517 821 B) | SM-P585 | ACR · `P585JXU2AQC2` / `P585OJV2AQC1` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `GTANOTEXLLTE_KOR_OPEN_HIDDEN60M.pit` | `SM-P585M_P585MUBU2CTA1_P585MUUB2CTA1_BVO_4file.zip` (2 228 279 812 B) | SM-P585M | BVO · `P585MUBU2CTA1` / `P585MUUB2CTA1` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `GTANOTEXLWIFI_KOR_OPEN.pit` | PIT collection, S-Pen page (mega.nz `PAVWgQZA!lF0eagRj1Jx6SnoUjO_qcnPfYs2B2WJkizmVVBWxwqw`, 3 864 B) | SM-P580 | KOR template (firmware only on mediafire) | mega.nz anonymous session |
| `GTANOTEXLLTE_CHN_OPEN.pit` | `SM-P588C_P588CZCU3CSI1_P588CCHC3CSI1_CHC_4file.zip` (1 821 033 387 B) | SM-P588C | CHC · `P588CZCU3CSI1` / `P588CCHC3CSI1` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |
| `GTANOTEXLWIFI_CHN_OPEN.pit` | `SM-P583_P583ZCU3CSI1_P583CHN3CSI1_CHN_4file.zip` (1 536 633 935 B) | SM-P583 | CHN · `P583ZCU3CSI1` / `P583CHN3CSI1` | firmwarefile.com Mirror 1 (Google Drive) → `gdown` |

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
  serial. None was available, so the five Korean/China PITs
  (`GTAXLLTE_KOR_OPEN`, `GTAXLLTE_CHN_OPEN`, `A6LTE_KOR_SINGLE`,
  `ON7XELTE_KOR_SKT`, `J7Y17LTE_KOR_OPEN`) were instead taken from the
  official 4/5-file firmware zips mirrored on firmwarefile.com and fetched
  with `gdown` (Google Drive mirror, no account needed).
* `J530K/L/S`, `G610L`, `J600GU`, `J600GF`, `J600L` and `J600N` have no
  FUS-served firmware, so their PITs come
  from the full-repair-firmware.com PIT collection (mega.nz). FUS returns 408
  for every TAC of `J530K/L/S` (and never served the Korean carrier CSCs
  `KTC`/`LUC`/`SKC` at all), and every public firmware mirror (Drive, AFH,
  Dropbox, OneDrive, mediafire, samfw, samfirm) is dead or gated behind a
  login / Cloudflare challenge. For `J530KKKU7CUD2` (KTC, Android 9,
  2.84 GB, MD5 `d5e2a6ca…1bc2e`) the pages exist (samfw.com, samfirm/samdb,
  sfirmware, full-repair-firmware, sammobile, addrom) but every download
  needs a login, a premium plan or a paid order; the PIT itself was recovered
  from the PIT collection instead.
* FUS has stopped answering altogether: `fota-cloud-dn.ospserver.net/firmware/<CSC>/<MODEL>/version.xml`
  returns HTTP 403 `AccessDenied` for every CSC tried (KOO/KTC/SKC/CHC/XSP for
  P580/P585, and even the previously working T580 XAR), so the five S-Pen
  firmware PITs came from the firmwarefile.com Google Drive mirrors — the only
  free route left. `mega.py` downloads needed a flush-before-move workaround
  (`shutil.move` was copying an empty buffer, giving 0-byte files on this
  tmpfs → JuiceFS sandbox).

## Scope: Exynos 7870 family (LSI7870 / LSI7880 PITs)

This installer targets the **Exynos 7870 (`universal7870`) family** and the
nineteen device families listed above (59 stock PITs: 52 × `LSI7870` + 7 ×
`LSI7880`, the A3 (2017) board template that the A3 (2017), Feel, J7 Duo /
Wide 2 and J7 2018 US carrier boards reuse). PIT files for any other device
family are not supported and are not documented here.

If you have a genuine stock `.pit` for a dual-SIM / Korean variant of the
supported models, drop it into this folder (or onto your storage before
flashing) and `scan-aroma` will pick it up automatically — no code change
needed.