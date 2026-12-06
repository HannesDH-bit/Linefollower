# Modulaire versie (niet op de robot getest)

Alternatieve, volledig herschreven code. De **definitieve code** van de robot is [evaluatiecode v2](../evaluatiecode%20v2/readme.md).

Te openen met de Arduino IDE via `linefollower.ino`.
Board: **Arduino Nano**, processor **ATmega328P (Old Bootloader)**. Geen externe bibliotheken nodig: `SoftwareSerial` en `EEPROM` zitten in de AVR-core.

Gecompileerd en gecontroleerd met avr-gcc 7.3.0 / AVR-core 1.8.8, zonder warnings:
20,3 kB flash (66 %), 890 byte statisch RAM (43 %). **Nog niet op de robot getest.**

## Opbouw

| bestand | functie |
|---|---|
| [config.h](config.h) | hardwareconfiguratie: alle pinnen, de sensorvolgorde, PWM-pinnen en de knop (interrupt of polling) |
| [settings.h/.cpp](settings.h) | alle parameters met eenheden, standaardwaarden, bereikcontrole, EEPROM (magic + versie + CRC8, enkel bij `save`) |
| [sensors.h/.cpp](sensors.h) | uitlezen, kalibratie (wit/zwart of automatisch min/max), normalisatie 0…1000, lijnpositie in mm, detectie van kruispunten en geen lijn |
| [controller.h/.cpp](controller.h) | PID (anti-windup, gefilterde D), vertraging in bochten, toestanden bij lijnverlies |
| [motors.h/.cpp](motors.h) | DRV8833: vooruit/achteruit/rem, nooit `analogWrite()` op D2, links/rechts-balans, swap/invert |
| [SerialCommand.h/.cpp](SerialCommand.h) | commandoparser uit de HOGENT-template, verbeterd |
| [linefollower.ino](linefollower.ino) | hoofdlus met vaste cyclustijd, commando's, drukknop, LED, debug |

## Regelkring

```
elke cycleTime µs (niet-blokkerend, micros()):
  8× analogRead → normaliseren (0 = wit, 1000 = zwart, per sensor gekalibreerd)
  → positie [mm] (parabool door de zwartste sensor + buren; −33,3 … +33,3 mm)
  → toestand: volgen / kruispunt / onderbreking / herstel / verloren
  → PID: u = kp·e + ki·∫e dt + kd·de/dt   (dt = werkelijk gemeten cyclustijd)
  → basis = power · (1 − slow·|e|/33,3)
  → links/rechts volgens 'diff' (zoals de template), verschil behouden bij begrenzing
  → motoren
```

**Eenheden:** e in mm, u in PWM. kp in PWM/mm, ki in PWM/(mm·s), kd in PWM/(mm/s). Omdat de PID met seconden rekent, blijven kp/ki/kd geldig als je de cyclustijd verandert.

### Vergelijking met de evaluatieversie
De code waarmee 3 toeren gereden werden, staat in [versie evaluatie](../versie%20evaluatie/readme.md), samen met een analyse van waarom de robot traag was en de lijn verloor, en wat de nieuwe firmware anders doet. De motorrichtingen, de basissnelheid en Kp uit die versie zijn overgenomen als standaardwaarden.

## Lijnverlies, onderbrekingen en kruispunten
| situatie | detectie | reactie |
|---|---|---|
| kruispunt | ≥ 6 sensoren zwart | koers aanhouden (laatste fout), rechtdoor |
| korte onderbreking | geen zwart, lijn lag laatst binnen ±16,7 mm | rechtdoor met de laatste correctie, I-term bevroren |
| uit de bocht | geen zwart, lijn lag laatst aan de zijkant | maximaal bijsturen naar die kant op halve snelheid |
| verloren | langer dan `timeout` ms (standaard 400) geen lijn | motoren remmen, LED knippert traag, melding `STOP lijn verloren` |

## Start/stop en interrupt
In de huidige bedrading zit de knop op D10. Dat is geen INT0/INT1-pin, en de pin-change interrupt van D10 kan niet samen met SoftwareSerial (beide claimen `PCINT0_vect`; bevestigd met een linktest). Deze code leest de knop daarom **elke lus met 50 ms debounce**. Omdat de lus in microseconden draait, merk je in de praktijk geen verschil.
Het [basisprogramma](../../basis/readme.md#interrupt-op-d10-samen-met-bluetooth) toont dat een echte hardware-interrupt op D10 wel kan samen met de HC-06, via `BtSerial` (kopie van SoftwareSerial die alleen `PCINT2_vect` gebruikt). Diezelfde aanpak kan later in deze code overgenomen worden.
Wordt een externe interrupt officieel geëist, wissel dan twee draden (knop naar D2, IN4 naar D10) en pas `config.h` aan. De code schakelt dan automatisch over op `attachInterrupt()` (INT0). Zie [technische tekeningen](../../../technische%20tekeningen/elektronisch/readme.md#aandachtspunten-en-openstaande-controles). De [interrupt-PoC](../../proof%20of%20concepts/interrupt/readme.md) toont de pin-change interrupt op D10 zonder SoftwareSerial.

## Commando's
Alle commando's zijn niet hoofdlettergevoelig. Elk commando krijgt een antwoord: `OK …` of `ERR …`.

| commando | functie |
|---|---|
| `help` | overzicht van de commando's en parameters |
| `start` of `run` | rijden |
| `stop` | stoppen (motoren remmen) |
| `show` (of `debug` zonder argument) | alle actuele instellingen, kalibratie, EEPROM-status, de maximale rekentijd en cyclustijd, het aantal overschrijdingen |
| `debug on` / `debug off` | elke `dbgint` ms een regel: `e` fout [mm], `P` `I` `D` bijdragen, `u` correctie, `L` `R` PWM, toestand, `ct` rekentijd [µs] |
| `raw` | eenmalig: ruwe en genormaliseerde sensorwaarden, positie, aantal zwarte sensoren |
| `set <param> <waarde>` | parameter wijzigen (alleen in RAM) |
| `<param>=<waarde>` of `<param> <waarde>` | idem, korte vorm (bv. `kp=2.5`, `power 120`) |
| `<param>` | alleen de waarde van die parameter tonen |
| `calibrate white` | 32 metingen middelen met alle sensoren boven WIT |
| `calibrate black` | 32 metingen middelen met alle sensoren boven ZWART |
| `calibrate auto [s]` | gedurende s seconden (standaard 5) per sensor min/max meten terwijl je de robot heen en weer over de lijn beweegt |
| `calibrate check` | controleren of elke sensor genoeg bereik heeft (≥ 150 ADC-eenheden) |
| `save` | alle parameters + kalibratie in EEPROM bewaren |
| `load` | opnieuw uit EEPROM laden |
| `eeprom` | de inhoud van de EEPROM tonen |
| `defaults` | veilige standaardwaarden laden (niet bewaard) |
| `test left\|right\|both <pwm> [ms]` | motor(en) laten draaien, na swap/invert (standaard 1000 ms) |
| `test a\|b <pwm> [ms]` | DRV8833-kanaal A (OUT1/OUT2) of B (OUT3/OUT4) rechtstreeks |

| parameter | eenheid / bereik | standaard | betekenis |
|---|---|---|---|
| `cycle` | µs, 500–50000 | 2500 | cyclustijd van de regelkring |
| `power` | 0–255 | 100 | basissnelheid (PWM) |
| `max` | 0–255 | 255 | absolute PWM-limiet per motor |
| `diff` | 0–1 | 0,5 | deel van de correctie dat bij het buitenwiel opgeteld wordt (zoals in de template) |
| `slow` | 0–1 | 0,3 | vertraging in bochten: power × (1 − slow × \|e\|/33,3 mm) |
| `kp` | PWM/mm | 3,0 | proportioneel |
| `ki` | PWM/(mm·s) | 0 | integrerend |
| `kd` | PWM/(mm/s) | 0,05 | differentiërend |
| `dfilter` | 0–0,99 | 0,5 | laagdoorlaatfilter op de D-term (0 = geen filter) |
| `ilimit` | PWM | 60 | maximale bijdrage van de I-term (anti-windup) |
| `balance` | %, −50…50 | 0 | + vertraagt de rechtermotor, − de linkermotor |
| `timeout` | ms | 400 | hoe lang zoeken naar een verloren lijn voor de robot stopt |
| `threshold` | 50–950 | 500 | genormaliseerde waarde vanaf waar een sensor "zwart" is |
| `swap` | 0/1 | 1 | 0: linkermotor op kanaal A (IN1/IN2), 1: op kanaal B (IN3/IN4) |
| `invleft` / `invright` | 0/1 | 1 / 1 | draairichting van de motor omkeren |
| `reverse` | 0/1 | 1 | binnenwiel mag achteruit in scherpe bochten |
| `fastdecay` | 0/1 | 0 | DRV8833 fast decay waar mogelijk (0 = slow decay) |
| `ambient` | 0/1 | 0 | omgevingslichtcompensatie (meting met de IR-leds uit/aan; experimenteel) |
| `echo` | 0/1 | 1 | ontvangen regel terugsturen als `> …` |
| `dbgint` | ms | 100 | interval van de debugregels |

## kalibratie
Kalibreer telkens op de ondergrond waarop gereden wordt, en opnieuw bij ander licht.

**Methode 1, automatisch (aanbevolen):**
1. Zet de robot met de sensorarray dwars over de lijn.
2. Typ `calibrate auto 5`. De LED knippert.
3. Schuif de robot gedurende 5 s langzaam heen en weer, zodat **elke** sensor minstens één keer boven het midden van de zwarte lijn en boven wit komt.
4. Lees het resultaat. Bij `WARN sensor x` heeft die sensor te weinig bereik: herhaal de kalibratie, of controleer de hoogte van de sensor (doel ongeveer 3 mm).
5. `save`

**Methode 2, wit/zwart apart:** zet alle sensoren boven wit, `calibrate white`, dan alle sensoren boven een zwart vlak, `calibrate black`, en daarna `save`.

**Controle:** `raw` met de lijn onder het midden geeft een positie van ongeveer 0 mm. Schuif de lijn naar **links** (in rijrichting): de positie moet **negatief** worden. Is ze positief, keer dan `SENSOR_PINS` om in `config.h`.

## settings
Afregelprocedure (controleer eerst de [voeding](../../../gebruiksaanwijzing/readme.md#voeding-controleren-en-foutzoeken)):
1. **Motoren:** de standaardwaarden (`swap 1`, `invleft 1`, `invright 1`) komen uit de werkende evaluatiecode. Controleer ze toch: `test left 120`: het linkerwiel moet vooruit draaien. Draait het rechterwiel, verander dan `swap` (0 ↔ 1). Draait het achteruit, verander `invleft` (0 ↔ 1). Doe hetzelfde voor `test right 120`. Dan `save`.
2. **Rechtuit:** `test both 150 3000` op de vloer. Wijkt de robot af, pas dan `balance` aan, in stappen van 2. Bij een eerdere meting was de rechtermotor ongeveer 3 % sneller (30 tegen 29 omwentelingen); meet dat eerst opnieuw.
3. **Teken van de regeling:** `power 0`, `start`, en duw de robot met de hand zijwaarts van de lijn. De wielen moeten de robot terug naar de lijn sturen. Gebeurt het omgekeerde, dan klopt de sensorvolgorde niet (zie Controle hierboven).
4. **Kp:** `power 80`, `kd 0`, `ki 0`. Begin met `kp 1`. Verhoog tot de robot de lijn in lichte bochten volgt en net begint te slingeren. Neem dan ongeveer 70 % van die waarde.
5. **Kd:** verhoog `kd` in stappen van 0,02 tot het slingeren verdwijnt. Wordt de robot schokkerig, verhoog dan `dfilter`.
6. **Snelheid:** verhoog `power` in stappen van 10. Vliegt de robot uit de bocht, verhoog dan `slow` of `kp`.
7. **Ki** is meestal niet nodig. Gebruik het alleen als de robot op lange rechte stukken blijvend naast de lijn rijdt.
8. `save`

De robot rijdt stabiel met volgende parameters (in te vullen na het testen):

| power | kp | ki | kd | diff | slow | cycle | gemeten snelheid |
|---|---|---|---|---|---|---|---|
| | | | | | | | |

## start/stop button
- **Locatie:** de drukknop op de perfboard (D10). Vul de exacte plaats in na controle op de robot.
- Eén keer drukken: rijden. Opnieuw drukken: stoppen. De knop wordt gedebounced, en elke druk wordt ook via Bluetooth gemeld.
- Start/stop kan ook met de commando's `start` en `stop`.

## LED (D12)
| LED | betekenis |
|---|---|
| continu aan | voeding aan, robot klaar, geen zwart onder de sensoren |
| snel knipperen (10 Hz) | stilstaand en minstens één sensor ziet zwart |
| aan tijdens het rijden | lijn wordt gezien |
| uit tijdens het rijden | lijn even kwijt (onderbreking of herstel) |
| traag knipperen (1 Hz) | gestopt omdat de lijn verloren was |
| knipperen (4 Hz) tijdens kalibratie | `calibrate auto` loopt |
