# Finale code

De definitieve code van de robot is **[evaluatiecode v2](evaluatiecode%20v2/readme.md)**: [hoofdcode_v2.ino](evaluatiecode%20v2/hoofdcode_v2/hoofdcode_v2.ino). Hiermee reed de robot 3 toeren van 4144 mm in **16,58 s** (gemiddeld **0,75 m/s**, zie [parcours](../../parcours/readme.md)).

Board: **Arduino Nano**, processor **ATmega328P (Old Bootloader)**. Geen externe bibliotheken nodig: `SoftwareSerial` en `EEPROM` zitten in de AVR-core.

| map | inhoud | status |
|---|---|---|
| [evaluatiecode v2](evaluatiecode%20v2/readme.md) | **definitieve code**: PID, krappe 180°-bocht, extra snelheid op rechte stukken, handmatig rijden | getest op de robot, 0,75 m/s |
| [versie evaluatie](versie%20evaluatie/readme.md) | code van de evaluatie, met analyse | getest, 0,152 m/s |
| [linefollower](linefollower/readme.md) | modulaire versie, volledig herschreven (meerdere bestanden, fout in mm) | gecompileerd, niet op de robot getest |

## Regelkring van de definitieve code
```
elke CYCLE ms (niet-blokkerend, micros()):
  8× analogRead → normaliseren per sensor met de kalibratie
  → positie 0…7000 (gewogen gemiddelde), fout = positie − 3500
  → lijn langs de balk (WIDE)?  ter plaatse draaien naar de laatst bekende kant
  → lijn verloren?              LOST ms zoeken, daarna stoppen
  → anders: PID, correctie verdeeld met DIFF, extra snelheid op rechte stukken (FAST)
  → motoren
```

Commando's, parameters en afregelen: zie de [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md#commandos).
