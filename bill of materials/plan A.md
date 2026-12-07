# Bill of materials - plan A (print met modules)

Onderdelen voor de robot met een eigen print in plaats van de perfboard. De referenties (U1, R1, ...) zijn die van het [schema van plan A](../technische%20tekeningen/elektronisch/plan%20A/readme.md). De modules, pinnen en code zijn dezelfde als bij [plan B](readme.md).

**Status:** ontwerp. De print is nog niet besteld, gesoldeerd of getest.

## Op de print

| ref | aantal | onderdeel | waarde / type | package | footprint (KiCad) | kostprijs/stuk | subtotaal |
|---|---:|---|---|---|---|---:|---:|
| PCB | 1 | eigen print | 50 × 70 mm, 2 koperlagen | - | [linefollower_planA.kicad_pcb](../technische%20tekeningen/elektronisch/plan%20A/linefollower_planA.kicad_pcb) | nog te bepalen | nog te bepalen |
| U1 | 1 | Arduino Nano V3.0 (kloon) | ATmega328P, 5 V, 16 MHz | module, 2 × 15 pinnen, steek 2,54 mm, rijafstand 15,24 mm | `Arduino_Nano` | recup | / |
| U2 | 1 | DRV8833-module | 2-kanaals H-brug | module, 2 × 6 pinnen, steek 2,54 mm, rijafstand 15,24 mm | `DRV8833_module` (eigen) | €1,74 | €1,74 |
| U3 | 1 | DSN-MINI-360 | step-down, ingesteld op 6,0 V | module 17,27 × 11,18 mm, 4 gaten op 15,24 × 9,14 mm | `MINI-360_module` (eigen) | €1,17 | €1,17 |
| U5 | 1 | HC-06 | Bluetooth, 9600 baud | module op 4-polige female header, steek 2,54 mm | `PinSocket_1x04_P2.54mm_Vertical` | €3,44 | €3,44 |
| R1, R3 | 2 | weerstand | 1 kΩ | THT axiaal DIN0207 (0,25 W), steek 10,16 mm | `R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal` | recup | / |
| R2 | 1 | weerstand | 2 kΩ | THT axiaal DIN0207 (0,25 W), steek 10,16 mm | `R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal` | recup | / |
| R4 | 1 | weerstand | 220 Ω | THT axiaal DIN0207 (0,25 W), steek 10,16 mm | `R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal` | recup | / |
| D1 | 1 | led | wit | THT rond 5 mm, steek 2,54 mm | `LED_D5.0mm` | recup | / |
| S2 | 1 | drukknop (start/stop) | normaal open | THT 6 × 6 mm, 4 pinnen (6,5 × 4,5 mm) | `SW_PUSH_6mm` | recup | / |
| J1, J2, J3 | 3 | schroefklem 2-polig | batterij, motor M1, motor M2 | THT, steek 5,08 mm | `TerminalBlock_Phoenix_MKDS-1,5-2-5.08_1x02_P5.08mm_Horizontal` ¹ | €0,32 | €0,97 |
| J4 | 1 | pinheader 1 × 11 | kabel naar de QTR-8A | THT, steek 2,54 mm | `PinHeader_1x11_P2.54mm_Vertical` | nog te bepalen | nog te bepalen |
| bij U1 | 2 | female header 1 × 15 | Nano uitneembaar | THT, steek 2,54 mm | zelfde gaten als U1 | nog te bepalen | nog te bepalen |
| bij U2 | 2 | female header 1 × 6 | DRV8833 uitneembaar | THT, steek 2,54 mm | zelfde gaten als U2 | nog te bepalen | nog te bepalen |
| bij U5 | 1 | female header 1 × 4 | HC-06 uitneembaar | THT, steek 2,54 mm | footprint van U5 | nog te bepalen | nog te bepalen |

¹ De klemmen uit de voorraad zijn geen Phoenix-klemmen. De footprint is gekozen om de steek van 5,08 mm. Controleer de buitenmaat van de eigen klemmen op een afdruk op ware grootte.

## Naast de print

| ref | aantal | onderdeel | kostprijs/stuk | subtotaal |
|---|---:|---|---:|---:|
| BT1 | 2 | DMEGC INR18650-25P | €1,65 | €3,30 |
| BT1 | 1 | batterijhouder 2 × 18650 in serie | €3,39 | €3,39 |
| SW1 | 1 | Goobay tuimelschakelaar SPDT 1281200, in de plusdraad van de batterij | recup | / |
| M1, M2 | 2 | N20 gearmotor, 6 V, 1000 rpm | €4,14 | €8,28 |
| aan J4 | 1 | Pololu QTR-8A | €15,75 | €15,75 |
| - | 2 | rubberwiel | €0,46 | €0,92 |
| - | 2 | N20-motorbeugel | €0,33 | €0,66 |
| - | 1 | universeel kogelwiel | €1,84 | €1,84 |
| - | 1 | PLA-chassis | recup | / |
| - | 1 | 18650-lader | €15,58 | €15,58 |

**Totaal van de bekende prijzen: €57,04.** Dat is plan B (€57,59) zonder de perfboard (€0,55). De print en de headers komen daar nog bij. De prijzen komen uit de [BOM van plan B](readme.md).
