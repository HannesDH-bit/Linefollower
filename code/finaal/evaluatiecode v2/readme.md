# Evaluatiecode versie 2: scherpe bochten

**Dit is de definitieve code van de robot** (3 toeren van 4144 mm in 16,58 s, gemiddeld 0,75 m/s).

Kopie van de [evaluatiecode](../versie%20evaluatie/readme.md) met aanpassingen voor de krappe 180°-bocht, en een commando om handmatig te rijden. De oorspronkelijke evaluatiecode blijft ongewijzigd in `versie evaluatie`.

Sketch: [hoofdcode_v2/hoofdcode_v2.ino](hoofdcode_v2/hoofdcode_v2.ino). Compileert zonder waarschuwingen (20,3 kB flash, 836 B RAM). **Getest op de robot:** zie onderaan.

## Probleem (vastgesteld op de baan, 2026-12-06)
In de krapste bocht (180°, onderaan het testparcours) verliet de robot telkens de lijn. De app meldde `LIJN VERLOREN`. Dat gebeurde met deze instellingen: SPEED 50, KP 0,04, KD 0,00002, MAX 110, TH 150, CYCLE 5. Met MAX 180 en KP 0,03 ging het slechter.

Op foto's van de robot in die bocht is te zien dat de sensorbalk **evenwijdig met de lijn** komt te liggen. De balk zit ver voor de wielen, en de bocht is ongeveer even krap als de afstand tussen de wielas en de balk. Om de balk op de lijn te houden moet de robot daar dus bijna ter plaatse draaien. Dan ligt de lijn langs de balk.

Oorzaken in de evaluatiecode:
1. Liggen veel sensoren tegelijk op zwart, dan geeft het gewogen gemiddelde ongeveer **het midden**. De robot denkt dan dat hij rechtdoor moet en rijdt de bocht uit.
2. Zodra geen enkele sensor nog zwart ziet, stopt de code **meteen**.
3. Het binnenwiel kan niet achteruit (minimum 0).
4. De correctie wordt 50/50 verdeeld: het buitenwiel **versnelt** in de bocht even sterk als het binnenwiel vertraagt.

## Nieuwe parameters
| parameter | betekenis | voorstel (nog af te stellen) | oud gedrag |
|---|---|---|---|
| `WIDE` | vanaf zoveel zwarte sensoren ligt de lijn langs de balk; 0 = uit, 3–8 | 4 | `WIDE=0` |
| `DIFF` | deel van de correctie voor het buitenwiel, 0–1 | 0,5 | `DIFF=0.5` |
| `LOST` | zoektijd na lijnverlies [ms], 0–2000 | 300 | `LOST=0` |
| `SEARCH` | PWM van het buitenwiel bij draaien ter plaatse (WIDE en LOST) | 60 | – |
| `BACK` | max. PWM achteruit voor het binnenwiel, 0–255 | 60 | `BACK=0` |
| `FAST` | extra PWM op rechte stukken, 0–150 | 0 (uit) | `FAST=0` |
| `BRAKE` | 1 = rechtermotor vooruit aangestuurd zoals de linkermotor | 0 (uit) | `BRAKE=0` |

Met `WIDE=0`, `DIFF=0.5`, `LOST=0`, `BACK=0`, `FAST=0` en `BRAKE=0` rijdt de robot exact zoals de evaluatiecode.

### Wat de code doet
- **Lijn langs de balk (`WIDE`):** de robot onthoudt aan welke kant de lijn het laatst duidelijk lag (fout groter dan 1500, dus onder de 2 buitenste sensoren aan een kant). Zien daarna `WIDE` of meer sensoren tegelijk zwart, dan draait de robot ter plaatse verder naar die kant. Het buitenwiel draait dan op `SEARCH`, het binnenwiel achteruit op −min(`BACK`, `SEARCH`). Zodra minder sensoren zwart zien, neemt de PID het weer over.
  - Kwam de lijn vanuit het midden, zoals bij een kruising, dan is de kant onbekend en rijdt de robot gewoon verder met de PID (rechtdoor).
- **`DIFF`, zoals in de HOGENT-template en bij Victor De Volder:** het verschil tussen beide wielen blijft 2 × correctie, net als vroeger. `DIFF` bepaalt hoe dat verschil verdeeld wordt:
  - buitenwiel = basis + 2·`DIFF`·c, binnenwiel = basis − 2·(1−`DIFF`)·c;
  - `DIFF 0.5`: ±c, zoals vroeger;
  - `DIFF 0.2`: het buitenwiel krijgt +0,4 c en het binnenwiel −1,6 c. De robot **remt af** in bochten in plaats van te versnellen.
- **Zoeken na lijnverlies (`LOST`):** zat de lijn het laatst aan de zijkant, dan draait de robot `LOST` ms ter plaatse verder naar die kant. Komt de lijn niet terug, of verdween ze vanuit het midden, dan stopt de robot met `LIJN VERLOREN`.
- **Achteruit (`BACK`):** het binnenwiel mag tot −`BACK`.
  - Linkermotor achteruit: IN4 (D2) LOW en PWM op IN3 (D3). **Op D2 wordt nooit analogWrite gebruikt.** In deze richting werkt de DRV8833 met fast decay.
  - Rechtermotor achteruit: IN2 (D5) LOW en PWM op IN1 (D6).
- **Sneller op rechte stukken (`FAST`):** ligt de lijn minder dan 1 sensor naast het midden (fout < 1000), dan krijgt SPEED extra PWM: volledig `FAST` als de lijn precies in het midden ligt, niets bij 1 sensor ernaast. De extra snelheid bouwt geleidelijk op (ongeveer 300 ms), zodat de robot alleen op een echt recht stuk versnelt. Ze valt meteen weg zodra de lijn uit het midden gaat (begin van een bocht). Let op: SPEED + `FAST` wordt nog begrensd door `MAX`.
- **Gelijke aansturing (`BRAKE`):** vooruit werkt de linkermotor met slow decay (D2 heeft geen PWM) en de rechtermotor met fast decay. Bij dezelfde PWM draaien ze daardoor niet even snel, vooral bij lage snelheid. Vastgesteld op de robot: 9 tegen 12 toeren om zijn as in 10 s, terwijl beide motoren achteruit (allebei fast decay) ongeveer even snel draaien. Met `BRAKE=1` krijgt de rechtermotor vooruit ook slow decay: IN2 (D5) HIGH en omgekeerde PWM op IN1 (D6). *Links* en *rechts* zijn hier de namen in de code. Getest op de robot: 3 rondes gereden met `BRAKE=1` (17,63 s). Bij een eerdere test vloog hij er vaker mee uit de bocht, vermoedelijk door `BRAKE`. De beste tijd (16,58 s) is gereden met het gedrag van `BRAKE=0`.
- **Handmatig rijden:** commando `DRV <links> <rechts>` (−255…255, negatief = achteruit, begrensd op MAX). Een rijdende robot stopt eerst. **Veiligheid:** komt er 400 ms geen nieuw `DRV`-commando binnen, dan stoppen de motoren vanzelf (bv. als Bluetooth wegvalt). Bij succes stuurt de robot geen antwoord, om Bluetooth niet te belasten. De [instellingen-app](../../app/readme.md) gebruikt dit voor de pijltjesknoppen.
- **Koers aanhouden op het kruispunt (`HOLD`):** vastgesteld op de robot: komt hij uit een bocht op het kruispunt, dan neemt hij soms de verkeerde afslag. Vermoedelijke oorzaak: de robot onthoudt de kant van de lijn uit de bocht, ziet op het kruispunt `WIDE` of meer sensoren zwart en draait naar die kant, zoals in de krappe bocht. Met `HOLD` rijdt hij bij plots veel zwart eerst `HOLD` ms verder met de laatste fout van daarvoor. Een kruispunt is dan voorbij; in de krappe bocht blijft het zwart en draait hij daarna alsnog. Voorstel: 40 ms. `HOLD=0` is het oude gedrag. Getest op de robot: 3 rondes gereden met `HOLD` 10. Het effect van `HOLD` alleen is niet apart gemeten.
- **Remmen na een recht stuk (`SLOW`):** vastgesteld op de robot: met `FAST` komt hij soms te snel in de bocht na het lange rechte stuk. Lag de lijn minstens ongeveer 360 ms in het midden en schuift ze daarna meer dan 1 sensor opzij, dan rijdt de robot `SLOW` ms met `SPEED` − `FAST` in plaats van `SPEED` + `FAST`. Beide motoren gebruiken dan slow decay, ook met `BRAKE=0`. Het sturen gaat gewoon door. Voorstel: 50 ms. Getest op de robot: 3 rondes gereden met `SLOW` 200 (het maximum). In de 180°-bocht na het rechte stuk vliegt hij er soms nog uit.
- **Rondetijden:** de robot meet zijn eigen tijd op het kruispunt. Parcours 1 en 2 kruisen zichzelf één keer, dus de robot rijdt er 2 keer per ronde over. Tussen passage 1 en 3 (3 en 5, …) ligt precies één ronde. Na 3 rondes (passage 7) stopt de tijdmeting; de robot rijdt door. Een kruispunt is: `CROSS` (5) of meer sensoren zwart binnen 25 ms, aan beide kanten van de balk. Met `MID` kan ook geëist worden dat de lijn hoogstens `MID` ms eerder in het midden lag. Op de robot was `MID` 60 te streng (kruispunten gemist); met `CROSS` 5 en `MID` 0 telde hij eerst goed. Later, met andere instellingen, zag hij met `CROSS` 5 ook een vals kruispunt. Zet `CROSS` dan op 6 of 7. Na elke passage telt de robot 1 s geen nieuw kruispunt. Hij stuurt per passage `KRUIS <nummer> <ms sinds passage 1>`, en na het stoppen een overzicht (`RONDES: … TIJD: … BESTE: …`). De regel `KRUISPUNTEN: … MEESTE ZWART: … SAMEN: … MIDDEN: … ms` dient om de herkenning te controleren. Via Bluetooth gaat hoogstens één teken per regelcyclus, zodat het sturen niet hapert. Getest op de robot: drie ritten van 3 rondes gemeten, telkens 7 passages (zie [parcours](../../../parcours/readme.md)). Parcours 3 heeft 2 kruispunten en werkt hier niet mee zonder `CROSS_PER_LAP` aan te passen.
- **EEPROM:** versie 8. Bewaarde instellingen van de vorige versies (3 tot 7) en van de evaluatiecode (versie 1) worden bij het opstarten overgenomen. Nieuwe parameters krijgen hun standaardwaarde. Een controle bij het compileren (`static_assert`) bewaakt dat de oude velden op dezelfde plaats blijven. Klik na het afstellen op *Bewaren in EEPROM*.
- Al het andere (commando's, kalibratie, knop, LED, Bluetooth) is gelijk aan de evaluatiecode.

## Instellingen van Victor De Volder omgerekend
Bron: [Gebruikshandleiding linefollower.pdf](https://github.com/VictorDeVolder/Linefollower/tree/main/gebruiksaanwijzing), stap 6: cycle 2000 µs, power 145, diff 0,20, kp 10, ki 0,20, kd 0,40 (gemiddeld 0,774 m/s).

Victor rekent de fout in mm. Het verschil tussen de wielen is daar 1 × output. In deze code is de fout in posities (1000 per sensor = 9,525 mm), en het verschil tussen de wielen is 2 × correctie. Omrekening: KP = kp × 0,009525 / 2.

| Victor | deze code |
|---|---|
| kp 10 PWM/mm | KP ≈ 0,048 |
| kd 0,40 PWM/(mm/s) | KD ≈ 0,0019 |
| ki 0,20 | KI ≈ 0,001 (de I-term is in deze code beperkt; begin met 0) |
| diff 0,20 | DIFF 0,2 |
| power 145 | SPEED: begin lager (bv. 70) |
| cycle 2000 µs | minimum is hier CYCLE 3; begin met 5 |

Victors robot heeft andere motoren: 9 V, 30:1, rechtstreeks op de batterij. Deze robot heeft 6 V-motoren via de converter op 6 V. Dezelfde PWM geeft dus niet dezelfde snelheid.

## Afstellen
De [instellingen-app](../../app/readme.md) toont de nieuwe parameters automatisch.

1. Upload `hoofdcode_v2.ino` (Arduino IDE, *ATmega328P (Old Bootloader)*). Bij het opstarten kalibreert de robot 5 s, zoals vroeger.
2. Verbind met de app. Kijk na of je vorige waarden er nog staan.
3. Voorstel om mee te beginnen: `DIFF 0.2`, `KP 0.045`, `KD 0.002`, `KI 0`, `SPEED 60`, `MAX 200`, `WIDE 4`, `BACK 60`, `SEARCH 60`, `LOST 300`.
4. Test de 180°-bocht:
   - **rijdt nog rechtdoor de bocht uit:** `WIDE` lager (3);
   - **draait ook op gewone stukken ineens ter plaatse:** `WIDE` hoger (5 of 6);
   - **draait te traag rond in de bocht:** `SEARCH` hoger (80);
   - **slingert op rechte stukken:** `KD` hoger of `KP` lager.
5. Verhoog `SPEED` stap voor stap. Klik op *Bewaren in EEPROM* als het goed rijdt.

## Test op de robot (2026-12-06)
Met deze instellingen **blijft de robot in de krappe 180°-bocht op de lijn**. Eerst met SPEED 50, daarna ook met SPEED 75 en KD 0,002 (vastgesteld door de bouwer op het testparcours; daarna bewaard in EEPROM en gecontroleerd met `SHOW`):

| SPEED | KP | KI | KD | MAX | TH | CYCLE | DIFF | WIDE | LOST | SEARCH | BACK |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 50 | 0,03 | 0 | 0 | 180 | 150 | 5 ms | 0,5 | 4 | 300 | 60 | 60 |
| 75 | 0,03 | 0 | 0,002 | 180 | 150 | 5 ms | 0,5 | 4 | 300 | 60 | 60 |

DIFF staat hier nog op 0,5 (oud gedrag). De oplossing kwam dus van `WIDE` (ter plaatse draaien als de lijn langs de balk ligt), samen met `BACK` en `LOST`. Met de evaluatiecode (zonder deze parameters) verliet de robot de bocht telkens.

FAST getest op de robot: met FAST 70 daalde de beste tijd van 17,44 s naar 16,58 s (zie [parcours](../../../parcours/readme.md)). Dat is voor 3 toeren van 4144 mm, gemiddeld 0,75 m/s. Ook gereden met DIFF 0,2 (SPEED 90 en 110) en met SPEED 120 tot 140. Op 130 en 140 verloor de robot vaak de lijn; de beste tijd is gereden met SPEED 120 en DIFF 0,30. Met FAST vliegt de robot soms nog uit een bocht.
