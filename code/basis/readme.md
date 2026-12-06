# Basisprogramma

Map: [basis/](basis/) (`basis.ino` + `SerialCommand.h/.cpp` + `BtSerial.h/.cpp`). Gebaseerd op de HOGENT-basistemplate, aangepast aan de pinnen van deze robot. Gecompileerd zonder warnings (6,5 kB flash).

Volgende zaken werken samen in dit project:

* instelbare parameters met SerialCommand
  * cyclustijd: `set cycle <µs>`
  * debug: `debug on` / `debug off`, en `debug` toont alle parameters + de maximale rekentijd
  * start/stop: `run` (of `start`) / `stop`
* parameters worden in het EEPROM-geheugen opgeslagen met `save`, en bij het opstarten automatisch geladen. Is de EEPROM leeg of ongeldig, dan worden standaardwaarden gebruikt.
* start/stop ook met de drukknop, via een **hardware-interrupt**: de knop op D10 gebruikt de pin-change interrupt `PCINT0_vect` (D10 = PB2 = PCINT2). De ISR zet enkel een vlag en ontdendert (50 ms); de hoofdlus voert start/stop uit. Staat de knop op D2 of D3, dan gebruikt dezelfde code automatisch `attachInterrupt()` (INT0/INT1).
* draadloze communicatie: dezelfde commando's via USB (115200 baud) en de HC-06 (9600 baud).

Met de cyclus wordt een knipperende LED (D12) gemaakt. Tijdens `run` wisselt de LED elke `blink` cycli van toestand. Standaard is dat `cycle` 10000 µs × `blink` 25 = 250 ms aan, 250 ms uit.

## Interrupt op D10 samen met Bluetooth
De standaardbibliotheek `SoftwareSerial` definieert **alle** pin-change vectoren (`PCINT0_vect`, `PCINT1_vect`, `PCINT2_vect`), ook al gebruikt de HC-06 alleen D7. Een eigen ISR voor D10 geeft dan een linkfout (`multiple definition of __vector_3`).
Oplossing zonder herbedrading: [BtSerial.h](basis/BtSerial.h) / [BtSerial.cpp](basis/BtSerial.cpp) is een kopie van `SoftwareSerial` (Arduino AVR core 1.8.8, LGPL 2.1), hernoemd naar `BtSerial`. De enige functionele wijziging is dat alleen `PCINT2_vect` (poort D, D0–D7) gedefinieerd wordt. De RX-pin van de HC-06 (D7) ligt op poort D, dus de ontvangst werkt ongewijzigd, en `PCINT0_vect` (poort B, D8–D13) is vrij voor de knop.
Controle na het compileren (`avr-nm`): `__vector_3` (PCINT0) = knop-ISR, `__vector_5` (PCINT2) = BtSerial.

| vector | poort | gebruikt door |
|---|---|---|
| `PCINT0_vect` | B (D8–D13) | start/stopknop D10 |
| `PCINT1_vect` | C (A0–A5) | niet gebruikt |
| `PCINT2_vect` | D (D0–D7) | BtSerial, HC-06 TX op D7 |

Verschillen met de originele template:
- De parser reageert op `\r` én `\n`, verwerkt backspace, verwerpt te lange regels en is niet hoofdlettergevoelig.
- De knop werkt via een hardware-interrupt op D10 (zie hierboven), zonder de bedrading te wijzigen.
- `set` schrijft niet meer bij elke wijziging naar EEPROM, alleen bij `save`. Dat spaart de EEPROM (ongeveer 100 000 schrijfcycli).
- De EEPROM-structuur heeft een magic number en een versieveld, zodat een lege EEPROM (alle bytes 0xFF) herkend wordt.
