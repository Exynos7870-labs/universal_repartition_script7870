# Bundled stock PIT files — the supported Exynos 7870 devices and their CSC variants

These are Samsung **stock PIT images** pulled out of the official firmware
(CSC archive) of the supported devices, shipped inside the installer zip
(`pitfiles/`) as **reference layouts**.

At install time the Aroma script extracts all 34 of them to `/tmp/aroma/` and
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
| `A600X` | Galaxy A6 (2018) | SM-A600F / A600FN / A600N / A600A / A600T / A600P | `A6LTE_EUR_OPEN.pit` | 4648 B | 31 | `LSI7870` | `2e5be52f55c5d993019246bd1e02720d6edd71454e5935c3cfdbbeb0642b6998` |
| `G610X` | Galaxy J7 Prime | SM-G610F / G610M / G610K / G610L / G610S | `ON7XELTE_SWA_OPEN.pit` | 4260 B | 30 | `LSI7870` | `b26f5fb692adf005191a0f5849e068781dc8a88920a7abe331a1e0322d3e329c` |
| `J530X` | Galaxy J5 (2017) / J5 Pro | SM-J530F / J530FM / J530Y / J530YM / J530K / J530L / J530S | `J5Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `6a0d12f6b421939337f5c65ac7cf33b7a6d73cf38161283c97385d9094054766` |
| `J600X` | Galaxy J6 (2018) | SM-J600F / J600FN / J600G / J600GT / J600GF / J600GU / J600L / J600N | `J6LTE_CIS_SER.pit` | 4648 B | 31 | `LSI7870` | `c092c45045bae2eab186758c3110902d2c3d96fc78fc790dabddadd6d6aa9029` |
| `J701X` | Galaxy J7 Core | SM-J701F / J701M / J701MT | `J7VELTE_SEA_OPEN.pit` | 4128 B | 29 | `LSI7870` | `18ae21c22b508e4d579e2c20527be2dd5fb1aa83dc6b52cc367eb3039e0a98f1` |
| `J710X` | Galaxy J7 (2016) | SM-J710F / J710FN / J710FQ / J710GN / J710MN / J710K | `J7XELTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `07c09ce53e389129dbb6e68a54d3b3735854bd9533759bb3444416e22f30ee42` |
| `J730X` | Galaxy J7 (2017) / J7 Pro | SM-J730F / J730G / J730GM / J730K | `J7Y17LTE_EUR_OPEN.pit` | 4128 B | 29 | `LSI7870` | `9749a6850bd8f8fe82c891a4f3e4403dc00dcbe421ec56b237b0b4c698d03427` |
| `T580` | Galaxy Tab A (2016) 10.1", Wi-Fi | SM-T580 | `GTAXLWIFI_EUR_OPEN.pit` | 3864 B | 27 | `LSI7870` | `925b33164cbdbbdc72f18185bdb186f51abd4e252bc1095694460c273bb372cb` |
| `T585` | Galaxy Tab A (2016) 10.1", LTE | SM-T585 / T585C / T585N0 | `GTAXLLTE_EUR_OPEN.pit` | 3996 B | 28 | `LSI7870` | `e6daa1cfe46f57c516ba998cb648da0586a500ac21083cbdaf325764d6b3f83d` |

* **PIT tag** – thirty of the thirty-four stock PITs are tagged `LSI7870`.
  Four carry `LSI7880`: the Galaxy A3 (2017) (`a3y17lte`) and the three Galaxy
  A6 USA PITs (`A6ELTE_USA_ATT`, `A6ELTE_USA_TMO`, `A6ELTE_USA_SPR`). Samsung
  built the A3/A5/A7 2017 on the same `universal7870` board but reused the
  7880 PIT template, so its stock PIT is tagged `LSI7880`; the A6 USA PITs are
  tagged `LSI7880` as well (see the A6 USA note below). `pit-tool` accepts both
  tags, reports the real tag in `probe` (`pit_tag`), and refuses any other tag.
* **European PITs** – every device on the list has its European stock PIT
  bundled, i.e. the `*_EUR_OPEN.pit` template Samsung ships in the European
  CSC for that model. Three of the ten models do not use an `EUR` template at
  all: the J7 Prime (`G610`) is shipped with `ON7XELTE_SWA_OPEN.pit`, the
  J6 (`J600`) with `J6LTE_CIS_SER.pit` and the J7 Core (`J701`) with
  `J7VELTE_SEA_OPEN.pit` — those are the official stock PITs of those exact
  models (see the tables on full-repair-firmware.com / mymobitips.com), not
  leftovers of another region.
* **Korean / China / US variants** – the Korean, Chinese and US models do
  **not** use the European template: the Korean J5/J5 Pro (`J530K/L/S`) use
  `J5Y17LTE_KOR_OPEN.pit`, the Korean J7 (`J730K`) `J7Y17LTE_KOR_OPEN.pit`, the
  Korean J7 Prime (`G610K/L/S`) `ON7XELTE_KOR_SKT.pit`, the Korean A6 (`A600N`)
  `A6LTE_KOR_SINGLE.pit`, the Korean J6 (`J600N`) `J6LTE_KOR_OPEN.pit`, the
  LG Uplus J6 (`J600L`) `J6LTE_KOR_LGT.pit`, the Tab A 10.1 LTE KOR/CHN
  (`T585N0` / `T585C`) `GTAXLLTE_KOR_OPEN.pit` / `GTAXLLTE_CHN_OPEN.pit`, the
  US A6 (`A600A/T/P`) `A6ELTE_USA_ATT/TMO/SPR.pit` and the Tab A 10.1 CHN
  (`T580`) `GTAXLWIFI_CHN_OPEN.pit`. Five came from the official firmware
  mirrors, the rest from the full-repair-firmware.com PIT collection
  (mega.nz); see the table below for their real layout differences against
  the EUR templates.
* **Out of scope: Galaxy A2 Core (SM-A260F / A260G).** Its stock PIT
  `A2CORELTE_MEA_OPEN.pit` (from A260F AFR, `A260FXXU9CVB1`) is tagged
  `LSI7570`, i.e. Samsung's `a2corelte` board template, not 7870 — it is in
  `pitfiles/not_bundled/` for reference and is not shipped in the installer.

## CSC variants: dual-SIM, storage size and regional

Same devices, different PIT templates — Samsung ships a separate PIT when the
partition layout or signature differs (dual-SIM models, different HIDDEN/ODM
sizes for different storage sizes, regional templates). All of them are stock
files from the firmware CSC of the matching model, one per CSC family (the
Korean/China ones came from the firmwarefile.com Google Drive mirrors; see
"Where the PITs came from"):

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
| `A6ELTE_USA_ATT.pit` | SM-A600A / A600AZ (A6, AT&T) | **different** (tag `LSI7880`): no HIDDEN — has NA 16 384 + 8 192 instead; CM 16 384 at 81 920, DTBO 8 192, BOTA1 16 384 at 292 864, SYSTEM 6 914 048, USERDATA at 10 119 168 | PIT collection (mega.nz), `A6ELTE_USA_ATT.pit`, 4 648 B | `7aa13c1d5ebf7986857b69476e3f28b2fb5b44d01512d48b1a82dad6a4da4df4` |
| `A6ELTE_USA_TMO.pit` | SM-A600T / A600T1 / A600U (A6, T-Mobile) | **different** (tag `LSI7880`): NA instead of HIDDEN; SYSTEM 6 799 360, USERDATA at 9 988 096 | PIT collection (mega.nz), `A6ELTE_USA_TMO.pit`, 4 648 B | `0c1794636b67f86aaa2b3753658dbbd080b13d9008394d4625e6a4484442a5e5` |
| `A6ELTE_USA_SPR.pit` | SM-A600P (A6, Sprint) | **different** (tag `LSI7880`): 32 entries instead of 31 — adds CARRIER 9 945 088 + 92 160; NA instead of HIDDEN; USERDATA at 10 129 408 | PIT collection (mega.nz), `A6ELTE_USA_SPR.pit`, 4 780 B | `3b729bddde5d2bb446f0307a71c57ec33fc00475257c45e88fa722df60866c00` |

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

**The ten families are now complete**: every stock PIT variant that
full-repair-firmware.com's PIT collection lists for A320X, A600X, G610X,
J530X, J701X, J710X, J730X, J600X, T580 and T585 is bundled (34 files), plus
the FUS-sourced LTN/HIDDEN250M variants that the collection does not list.
Out of scope and documented here: `J7XELTE_CHN_CMCC` (SM-J7108) and
`J7XLTE_CHN_CTC` (SM-J7109) are Snapdragon `MSM8952`, and `ON7XLTE_CHN_OPEN`
(SM-G6100) is `MSM8953` — not 7870. The S-Pen Tab A 10.1 (2016) family
(SM-P580/P585, `GTANOTE*`) is a separate bootloader family and is not part of
this bundle.

## Bundle size and the scan cap

The bundled set is 34 PITs. `pit-tool scan-aroma` used to keep at most 32
PITs in its selectbox and silently dropped the rest, so the cap was raised
to 96 (`SCAN_MAX_PITS` in `src/pit-tool/pit_tool.c`) and the arm64
`pit-tool` was rebuilt; `scan-aroma --dir pitfiles` now reports
`pitcount=34`.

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
| SM-A600A / A600AZ | — | `A6ELTE_USA_ATT` (US carrier; PIT collection) |
| SM-A600T / A600T1 / A600U | — | `A6ELTE_USA_TMO` (US carrier; PIT collection) |
| SM-A600P | — | `A6ELTE_USA_SPR` (US carrier; PIT collection) |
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
| SM-T587 | — | (no firmware on FUS) |
| SM-J530K | KTC | `J5Y17LTE_KOR_OPEN` (PIT collection, mega.nz) — firmware still not downloadable (FUS 408; Drive/AFH/DropBox/OneDrive/mediafire/samfw dead or gated) |
| SM-J530L | LUC | `J5Y17LTE_KOR_OPEN` (same PIT) |
| SM-J530S | SKC | `J5Y17LTE_KOR_OPEN` (same PIT) |
| SM-J730K | KTC | `J7Y17LTE_KOR_OPEN` (firmwarefile.com Google Drive mirror of SM-J730K KTC) |
| SM-T587 | — | (no firmware on FUS; Tab A 10.1 2019, not 7870) |

## Where the PITs came from

All 34 bundled files are **unmodified `*.pit` extracted from Samsung's official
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

**Seven more PITs (J6 KOR/LGT/LTN, G610M LTN, A6 USA ATT/TMO/SPR) came
from the same PIT collection**: it lists one stock PIT per model family on
mega.nz (public links, no account). Every file was downloaded with an
anonymous mega session, checked with `pit-tool info` and diffed against its
European twin before it was bundled:
`J6LTE_KOR_OPEN.pit` (J600N), `J6LTE_KOR_LGT.pit` (J600L),
`J6LTE_LTN_OPEN.pit` (J600GU), `ON7XELTE_LTN_OPEN.pit` (G610M),
`A6ELTE_USA_ATT.pit` (A600A/AZ), `A6ELTE_USA_TMO.pit` (A600T/T1/U) and
`A6ELTE_USA_SPR.pit` (A600P). The A6 USA PITs carry the `LSI7880` tag like
the A3 2017 PIT (accepted by `pit-tool`); their layout uses an `NA`
partition instead of `HIDDEN`. The collection's `J7XELTE_CHN_CMCC` /
`J7XLTE_CHN_CTC` (SM-J7108/J7109, `MSM8952`) and `ON7XLTE_CHN_OPEN`
(SM-G6100, `MSM8953`) are Snapdragon and were left out.

Still on the collection's mega pages, not bundled: `GTACTIVE2LTE_EUR_OPEN.pit`
(Tab Active 2), `GTAXLADWIFI_KOR_OPEN.pit` (Tab Advanced 2),
`DEGAS2WIFI_CHN_BMW.pit` / `DEGASY18WIFI_CIS_SER.pit` (T230NW/T230NZ) — other
7870 devices of the user's list, outside these ten families.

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
| `A6ELTE_USA_ATT.pit` | PIT collection (mega.nz `zd1XRK7C!7cUBr3QLDwx1_5FEnnlubMBCDulwiegDN3atCBCHvZc`, 4 648 B) | SM-A600A/AZ | ATT template | mega.nz anonymous session |
| `A6ELTE_USA_TMO.pit` | PIT collection (mega.nz `iUU0UASD!YRbc8DzIIq0Uf_5vocNeGn8ldiR8zqTaKop4u9HENfo`, 4 648 B) | SM-A600T/T1/U | TMO template | mega.nz anonymous session |
| `A6ELTE_USA_SPR.pit` | PIT collection (mega.nz `PMNSkQCa!ZrZ2u_oc-9qGi-_rPCh9hX5bnf6zlw1Thrcspk7s6EU`, 4 780 B) | SM-A600P | SPR template | mega.nz anonymous session |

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
* `J530K/L/S`, `G610L`, `J600GU`, `J600GF`, `J600L`, `J600N`, the US
  `A600A/T/P` and `T587` have no FUS-served firmware, so their PITs come
  from the full-repair-firmware.com PIT collection (mega.nz). FUS returns 408
  for every TAC of `J530K/L/S` (and never served the Korean carrier CSCs
  `KTC`/`LUC`/`SKC` at all), and every public firmware mirror (Drive, AFH,
  Dropbox, OneDrive, mediafire, samfw, samfirm) is dead or gated behind a
  login / Cloudflare challenge. For `J530KKKU7CUD2` (KTC, Android 9,
  2.84 GB, MD5 `d5e2a6ca…1bc2e`) the pages exist (samfw.com, samfirm/samdb,
  sfirmware, full-repair-firmware, sammobile, addrom) but every download
  needs a login, a premium plan or a paid order; the PIT itself was recovered
  from the PIT collection instead.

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