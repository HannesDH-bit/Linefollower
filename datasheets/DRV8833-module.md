# DRV8833 2-kanaals motordrivermodule: pinout

De robot gebruikt een zwart breakoutbord met de TI DRV8833-chip, 6 pinnen per zijde en een soldeerjumper J1. Chipdatasheet: [DRV8833.pdf](DRV8833.pdf).

![pinout](DRV8833-module-pinout.svg)

## Pinnen (opdruk op de achterzijde)

| zijde | pin (opdruk) | functie | chippin (DRV8833-datasheet) | aansluiting in de robot |
|---|---|---|---|---|
| links | IN4 | ingang H-brug B | BIN2 | D2 (geen PWM) |
| links | IN3 | ingang H-brug B | BIN1 | D3 (PWM) |
| links | GND | massa | GND | gemeenschappelijke GND |
| links | VCC | motorvoeding | VM (2,7–10,8 V) | VMOT = 6,0 V uit de DSN-MINI-360 |
| links | IN2 | ingang H-brug A | AIN2 | D5 (PWM) |
| links | IN1 | ingang H-brug A | AIN1 | D6 (PWM) |
| rechts | EEP | enable / sleep-ingang | nSLEEP (laag = slaapstand) | zie J1 hieronder |
| rechts | OUT1 | uitgang H-brug A | AOUT1 | rechtermotor |
| rechts | OUT2 | uitgang H-brug A | AOUT2 | rechtermotor |
| rechts | OUT3 | uitgang H-brug B | BOUT1 | linkermotor |
| rechts | OUT4 | uitgang H-brug B | BOUT2 | linkermotor |
| rechts | ULT | foutmelding | nFAULT (open drain, laag bij overstroom/oververhitting) | niet aangesloten |

- **VCC is geen 5 V-logicavoeding.** De DRV8833 heeft één voedingspin (VM) en maakt de logicaspanning intern. De ingangen IN1–IN4 accepteren de 5 V-signalen van de Nano rechtstreeks.
- **J1 ("en / sleep"):** soldeerjumper naast EEP op de print. De opdruk geeft aan dat J1 de keuze maakt tussen altijd ingeschakeld (*en*) en sturing via de EEP-pin (*sleep*). **Op deze robot:** J1 is niet zelf dichtgesoldeerd (volgens de bouwer) en EEP is niet aangesloten. Toch reed de robot 3 toeren met de evaluatiecode, dus de chip is in deze toestand ingeschakeld: de module staat af fabriek op *en*. Dat is afgeleid, niet gemeten. Controle: meet met de voeding aan de spanning tussen EEP en GND. Hoog (ongeveer VCC) = ingeschakeld, 0 V = slaapstand.
- **Links/rechts:** volgens de werkende [evaluatiecode](../code/finaal/versie%20evaluatie/readme.md) wordt de linkermotor via IN3/IN4 aangestuurd, dus zit hij op OUT3/OUT4. De rechtermotor zit op OUT1/OUT2.
- Stroom: max. 1,5 A RMS / 2 A piek per H-brug; de chip heeft overstroom-, oververhittings- en onderspanningsbeveiliging, gemeld via nFAULT (ULT).

Bron pinnamen: opdruk op de achterzijde van de module (productfoto van de gebruikte module). Bron functies: TI DRV8833-datasheet, pinbeschrijving en waarheidstabel.
