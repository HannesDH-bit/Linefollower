# Evaluatieversie (3 toeren gereden)

[hoofdcodereadme/hoofdcodereadme.ino](hoofdcodereadme/hoofdcodereadme.ino) is de code waarmee de robot bij de evaluatie 3 toeren reed op het parcours van 4144 mm, in 81,68 s (gemiddeld **0,152 m/s**). Deze versie blijft ter vergelijking in de repository staan. De nieuwe firmware staat in [../linefollower](../linefollower/).

## Wat deze code doet
- 8 sensoren, automatische min/max-kalibratie van 5 s **bij elke opstart**
- lijnpositie: gewogen gemiddelde 0…7000 (A0 = 0, A7 = 7000), midden 3500
- PID met dt in seconden: `correctie = KP·e + KI·∫e + KD·de/dt`, e in "duizendsten van een sensorafstand"
- `links = SPEED + correctie`, `rechts = SPEED − correctie`, begrensd tussen 0 en MAX
- stopt meteen zodra geen enkele sensor boven `TH` (ruw, standaard 150) zit
- commando's `KP=`, `SPEED=`, `MAX=`, `TH=`, `CYCLE=`, `SAVE`, `LOAD`, `SHOW`, `CAL`, `1`/`0`; EEPROM met magic, versie en checksum

## Bevestigde hardwaregegevens uit deze code
| gegeven | waarde |
|---|---|
| linkermotor vooruit | D2 (IN4) HOOG, D3 (IN3) PWM geïnverteerd (255 − s) = slow decay |
| rechtermotor vooruit | D6 (IN1) LAAG, D5 (IN2) PWM = fast decay |
| stuurrichting | `REV=0`: lijn richting A7 → linkermotor sneller. A0 zit dus links en A7 rechts, zolang er geen `REV=1` in de EEPROM stond (niet gecontroleerd) |
| sensorwaarden | wit ≈ 30, zwart "vanaf ongeveer 150" (opmerking in de code) |
| gebruikte instellingen | standaard SPEED 100, MAX 180, KP 0,030, KI 0, KD 0, CYCLE 5 ms. De waarden die effectief in de EEPROM stonden, zijn niet bekend. |

> De linkermotor wordt aangestuurd via IN3/IN4. Volgens de DRV8833-logica sturen IN3/IN4 de uitgangen **OUT3/OUT4** aan, niet OUT1/OUT2 zoals in het commentaar van de code staat. Controleer op de module aan welke OUT-klemmen de linkermotor zit.

## Waarom de robot traag was en de lijn verloor
1. **Stoppen bij het minste lijnverlies.** Zodra de lijn in een bocht net buiten de buitenste sensor kwam, stopte de robot. Er was geen herstel naar de kant waar de lijn verdween, en geen tolerantie voor een onderbreking.
2. **De stuurcorrectie werd afgekapt.** Met SPEED 100 en MAX 180 kon het buitenwiel maximaal +80 krijgen, en het binnenwiel kon niet onder 0 (geen achteruit). Een correctie van meer dan 80 PWM werd dus gedeeltelijk weggegooid. In krappe bochten was er te weinig stuurvermogen.
3. **Geen demping (KD = 0).** Een P-regelaar alleen slingert of reageert te laat. Hoe hoger KP, hoe meer slingeren. Dat verklaart dat aanpassen "weinig verschil" maakte: de robot wisselde tussen te traag sturen en slingeren.
4. **Ongelijke motoren in software.** Links liep in slow decay op 490 Hz (Timer2, D3), rechts in fast decay op 976 Hz (Timer0, D5). Bij dezelfde PWM-waarde geven die een verschillend toerental. In [Test_onderdelen](../../proof%20of%20concepts/test%20onderdelen/Test_onderdelen/Test_onderdelen.ino) moest dat met L=125 / R=115 gecompenseerd worden.
5. **De lijnpositie gebruikte alleen sensoren boven de ruwe drempel van 150.** Daardoor sprong de positie zodra een sensor de drempel passeerde (geen vloeiende interpolatie). De D-term kan zo'n sprong niet goed verwerken.
6. **Kalibratie bij elke opstart:** wordt de robot in die 5 s niet over de lijn bewogen, dan krijgen sensoren te weinig bereik en valt de code terug op vaste waarden (30…830).
7. **Zelf typen in PuTTY:** backspace (0x7F) en andere stuurtekens kwamen mee in de buffer, waardoor `KP=0.04` met een verbeterde tikfout als `ONGELDIGE WAARDE` geweigerd werd. Geplakte tekst bevat geen correcties en werkte daarom wel.
8. **Voeding:** met de gemeten 3,5 V op de converter krijgen de motoren veel te weinig spanning. Dat verklaart wellicht grotendeels de lage snelheid.

## Wat de nieuwe firmware anders doet
| probleem | oplossing in [../linefollower](../linefollower/) |
|---|---|
| 1 | toestanden *onderbreking* / *herstel* / *verloren* met instelbare `timeout`; kruispuntdetectie |
| 2 | `reverse 1` (binnenwiel mag achteruit); bij begrenzing blijft het verschil tussen de wielen behouden |
| 3 | `kd` met gefilterde D-term (`dfilter`) |
| 4 | beide motoren slow decay en beide op 976 Hz; extra `balance`-instelling |
| 5 | genormaliseerde waarden 0…1000 per sensor + parabolische interpolatie rond de zwartste sensor |
| 6 | kalibratie alleen op commando (`calibrate auto`), opgeslagen in EEPROM met `save` |
| 7 | parser verwerkt backspace en `\r`/`\n`; elk commando krijgt `OK` of `ERR` |

Instellingen overgenomen in de nieuwe standaardwaarden: de motorrichtingen (`swap 1`, `invleft 1`, `invright 1`), `power 100`, en `kp 3.0` PWM/mm. Die laatste is KP 0,030 omgerekend van posities 0…7000 naar mm: 0,030 × 1000 / 9,525 ≈ 3,15.
