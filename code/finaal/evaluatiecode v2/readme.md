# Evaluatiecode versie 2: scherpe bochten

Kopie van de [evaluatiecode](../versie%20evaluatie/readme.md) met twee toevoegingen voor scherpe bochten. De oorspronkelijke evaluatiecode blijft ongewijzigd in `versie evaluatie`.

Sketch: [hoofdcode_v2/hoofdcode_v2.ino](hoofdcode_v2/hoofdcode_v2.ino). Compileert zonder waarschuwingen (15,7 kB flash, 660 B RAM).

## Probleem (vastgesteld op de baan, 2026-12-06)
In de scherpste bocht (180°) stopte de robot telkens met de melding `LIJN VERLOREN`. Dat gebeurde met deze instellingen: SPEED 50, KP 0,04, KD 0,00002, MAX 110, TH 150, CYCLE 5. Met MAX 180 en KP 0,03 ging het slechter.

Oorzaak in de code:
1. Zodra geen enkele sensor nog zwart ziet, stopt de evaluatiecode **meteen**. In een scherpe bocht schuift de lijn even onder de sensorbalk uit.
2. Het binnenwiel kan niet achteruit (minimum 0). De robot draait dus hoogstens rond het stilstaande binnenwiel.

## Wat versie 2 doet
| parameter | betekenis | voorstel (nog af te stellen) | oud gedrag |
|---|---|---|---|
| `LOST` | zoektijd na lijnverlies [ms], 0–2000 | 300 | `LOST=0` |
| `SEARCH` | PWM van het buitenwiel tijdens het zoeken, 0–255 | 60 | – |
| `BACK` | max. PWM achteruit voor het binnenwiel, 0–255 | 60 | `BACK=0` |

- **Zoeken na lijnverlies:** zat de lijn het laatst duidelijk aan de zijkant (fout groter dan 1500, dus onder de 2 buitenste sensoren), dan draait de robot `LOST` ms verder naar die kant. Het buitenwiel draait dan op `SEARCH`, het binnenwiel achteruit op −min(`BACK`, `SEARCH`). Ziet een sensor de lijn terug, dan neemt de PID het meteen weer over. Is de lijn na `LOST` ms niet terug, of verdween ze vanuit het midden, dan stopt de robot zoals vroeger met `LIJN VERLOREN`.
- **Achteruit in scherpe bochten:** de PID-uitgang van het binnenwiel wordt begrensd op −`BACK` in plaats van 0. Zo kan de robot ter plaatse draaien.
  - Linkermotor achteruit: IN4 (D2) LOW en PWM op IN3 (D3). **Op D2 wordt nooit analogWrite gebruikt.** In deze richting werkt de DRV8833 met fast decay.
  - Rechtermotor achteruit: IN2 (D5) LOW en PWM op IN1 (D6).
- **Handmatig rijden:** commando `DRV <links> <rechts>` (−255…255, negatief = achteruit, begrensd op MAX). Een rijdende robot stopt eerst. **Veiligheid:** komt er 400 ms geen nieuw `DRV`-commando binnen, dan stoppen de motoren vanzelf (bv. als Bluetooth wegvalt). Bij succes stuurt de robot geen antwoord, om Bluetooth niet te belasten. De [instellingen-app](../../app/readme.md) gebruikt dit voor de pijltjesknoppen.
- **EEPROM:** versie 2 van de instellingen. Je opgeslagen instellingen uit de evaluatiecode (SPEED, KP, …) worden bij het opstarten overgenomen. De nieuwe parameters krijgen dan de voorstelwaarden. Klik daarna op *Bewaren in EEPROM* om alles in het nieuwe formaat op te slaan.
- Al het andere (commando's, kalibratie, knop, LED, Bluetooth) is gelijk aan de evaluatiecode.

## Afstellen
De [instellingen-app](../../app/readme.md) toont `LOST`, `SEARCH` en `BACK` automatisch.

1. Upload `hoofdcode_v2.ino` (Arduino IDE, *ATmega328P (Old Bootloader)*). Bij het opstarten kalibreert de robot 5 s, zoals vroeger.
2. Verbind met de app. Je vorige waarden zouden er nog moeten staan; kijk dat na.
3. Test de 180°-bocht:
   - **draait te traag terug of stopt nog:** `LOST` hoger (500), daarna `SEARCH` hoger (80);
   - **schiet voorbij en zoekt aan de verkeerde kant:** `SEARCH` lager;
   - **slingert op rechte stukken:** `BACK` lager (30). Met `BACK=0` en `LOST=0` rijdt de robot weer exact zoals de evaluatiecode.
4. Klik op *Bewaren in EEPROM* als het goed rijdt.

**Status:** gecompileerd, **nog niet getest op de robot**. De voorstelwaarden zijn een startpunt, geen meting.
