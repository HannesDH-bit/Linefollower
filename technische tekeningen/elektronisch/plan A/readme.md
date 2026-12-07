# Plan A - eigen print met modules

De perfboard van plan B is vervangen door een eigen print. De Arduino Nano, DRV8833 en HC-06 steken in headers en de MINI-360 wordt op de print gesoldeerd. Alle pinnen zijn dezelfde als bij [plan B](../readme.md), dus de [definitieve code](../../../code/finaal/evaluatiecode%20v2/readme.md) hoeft niet te veranderen.

**Status:** ontworpen in KiCad 10. Nog niet besteld, gesoldeerd of getest.

| controle | resultaat |
|---|---|
| ERC (schema) | 0 fouten, 0 waarschuwingen |
| DRC (print) | 0 fouten, 0 waarschuwingen |
| niet-verbonden pads | 0 |
| print gelijk aan schema | ja, 0 verschillen |

## Schema

![schema plan A](schema_planA.png)

[schema_planA.pdf](schema_planA.pdf) · elk onderdeel heeft een footprint, zie de [BOM van plan A](../../../bill%20of%20materials/plan%20A.md).

## Print

| bovenkant | onderkant |
|---|---|
| ![bovenkant](print_planA_boven.png) | ![onderkant](print_planA_onder.png) |

De modules staan niet in het 3D-beeld, alleen hun omtrek. De led is in het beeld rood, maar op de robot wit. Alle lagen: [print_planA_lagen.pdf](print_planA_lagen.pdf).

| eigenschap | waarde | reden |
|---|---|---|
| afmetingen | 50 × 70 mm | zelfde maat als de perfboard |
| bevestiging | 4 gaten van 2,2 mm, hart op hart 46 × 66 mm | past op de steunen van de [onderplaat](../../mechanisch/readme.md) |
| koperlagen | 2, met een massavlak (GND) op beide lagen | korte weg naar de massa |
| VBAT en VMOT | 1,2 mm breed | stroom van de motoren |
| motoruitgangen | 1,0 mm breed | stroom van één motor |
| +5V | 0,6 mm breed | sensoren en Bluetooth |
| signalen | 0,35 mm breed | past tussen twee pinnen |
| kleinste afstand tussen koper | 0,2 mm | |

## Aansluitingen

| klem / header | aansluiting |
|---|---|
| J1 | batterij, **+ links en − rechts** (staat op de print), met de hoofdschakelaar in de plusdraad |
| J2 | motor M1 (OUT1/OUT2) |
| J3 | motor M2 (OUT3/OUT4) |
| J4 | QTR-8A: 1 = LEDON, 2-9 = OUT1-OUT8, 10 = VCC, 11 = GND |
| U5 | HC-06: VCC, GND, TXD, RXD (van boven naar onder) |

Draait een motor verkeerd om, wissel dan zijn twee draden in de klem.

## Controleren voor het bestellen

1. Druk de print af op **ware grootte (100 %)** en leg de modules erop. De print moet 50 × 70 mm meten.
2. **MINI-360:** de gaten (15,24 × 9,14 mm) en de plaats van IN en OUT komen van [components101](https://components101.com/modules/mini360-dc-dc-buck-converter-module). Vergelijk met de opdruk van de eigen module, want er bestaan andere uitvoeringen.
3. **DRV8833:** de rijafstand van 15,24 mm is afgeleid uit foto's. De module zit met de chip naar boven.
4. **HC-06:** controleer de volgorde VCC, GND, TXD, RXD op de eigen module.
5. **Schroefklemmen:** controleer de buitenmaat.

## Opbouwen en eerste test

1. Soldeer eerst de weerstanden, dan de headers, de knop en de led, en als laatste de klemmen en de MINI-360.
2. Steek de Nano, DRV8833 en HC-06 er **nog niet** in. Meet dat er geen kortsluiting is tussen VBAT, VMOT, +5V en GND.
3. Sluit de batterij aan en stel de MINI-360 in op **6,0 V** (meten tussen VCC en GND van U2).
4. Schakel uit, steek de modules erin en test eerst met de wielen van de grond.

## Bestanden

| bestand | inhoud |
|---|---|
| [linefollower_planA.kicad_pro](linefollower_planA.kicad_pro) | KiCad-project, open dit bestand |
| [linefollower_planA.kicad_sch](linefollower_planA.kicad_sch) | schema |
| [linefollower_planA.kicad_pcb](linefollower_planA.kicad_pcb) | print |
| [linefollower.kicad_sym](linefollower.kicad_sym), [linefollower.pretty](linefollower.pretty) | symbolen en footprints. De footprints van de DRV8833 en MINI-360 zijn zelf gemaakt, de andere komen uit de KiCad-bibliotheek |
| [gerbers](gerbers) | productiebestanden: zip deze map om de print te bestellen |
