# Gebruiksaanwijzing

### opladen / vervangen batterijen
- De robot gebruikt **2 × DMEGC INR18650-25P in serie** (2S): 8,4 V volgeladen, 7,2 V nominaal. Laad niet verder af dan 6,6 V voor het pakket (3,3 V per cel).
- De cellen hebben **geen beveiliging** en de robot heeft geen BMS. Controleer daarom vóór elke rit de spanning met de multimeter.
- **Laden:** zet de hoofdschakelaar uit en haal de cellen uit de houder. Laad ze in een Li-ion-lader voor losse cellen (CC/CV, 4,2 V). Laad nooit onbewaakt. Gebruik altijd twee cellen met een gelijke spanning (verschil < 0,05 V).
- **Plaatsen:** let op de polariteit die in de houder aangeduid staat. Meet na het plaatsen over de volledige houder: 7,4–8,4 V. Meet je ongeveer 3,7–4,2 V, dan staan de cellen niet in serie of maakt één cel geen contact.
- Gebruik **nooit** 8,4 V rechtstreeks op de motoren; die zijn voor 6 V. De DSN-MINI-360 moet op 6,0 V ingesteld zijn.

### voeding controleren en foutzoeken
Meet stap voor stap (multimeter op DC V, zwarte pen op batterij −). Raak nooit met één meetpen twee punten tegelijk: een kortsluiting op OUT heeft al eens een converter vernield.

| stap | meetpunt | verwacht | als dat niet zo is |
|---|---|---|---|
| 1 | elke cel apart, buiten de houder | 3,6–4,2 V | cel leeg (laden) of defect (< 2,5 V: niet meer gebruiken) |
| 2 | houder: + van cel 1 tot − van cel 2 | som van beide cellen, 7,2–8,4 V | ongeveer 3,7 V: houder **parallel** bedraad of brug tussen de cellen ontbreekt; 0 V: slecht contact of cel verkeerd om |
| 3 | draden van de houder op de perfboard | zelfde als stap 2 | draad, soldeerpunt of schroefklem |
| 4 | na de hoofdschakelaar (schakelaar aan) | zelfde als stap 2 | middelste en buitenste pin verwisseld, of schakelaar defect |
| 5 | DSN-MINI-360 IN+ | zelfde als stap 2 | bedrading tussen schakelaar en converter |
| 6 | DSN-MINI-360 OUT+, **zonder** DRV8833/motoren | 6,0 V (bijregelen met de trimpotentiometer) | OUT ≈ IN en niet regelbaar: converter defect |
| 7 | OUT+ met motoren draaiend (pijltje vooruit in de app, wielen vrij) | > 5,7 V | zakt sterk: batterij leeg, slecht contact, of de motoren trekken te veel stroom |
| 8 | Nano 5V-pin | 4,8–5,1 V | VIN te laag (< 7 V) |

### draadloze communicatie
#### verbinding maken
1. Zet de robot aan. De LED van de HC-06 knippert.
2. Windows: *Instellingen → Bluetooth en apparaten → apparaat toevoegen → Bluetooth → HC-06*, pincode `1234` (of `0000`).
3. *Meer Bluetooth-instellingen → COM-poorten*: gebruik de **uitgaande** poort van HC-06 (op deze laptop: **COM4**).
4. **Eenvoudigst: de eigen [instellingen-app](../code/app/readme.md)** (Edge of Chrome): kies 9600, klik *Verbinden*, kies COM4. Knoppen voor start/stop/opslaan en een tabel met alle parameters. Of gebruik PuTTY:
   - *Session*: Connection type **Serial**, Serial line **COM4**, Speed **9600**
   - *Terminal*: **Local echo: Force on**, **Local line editing: Force on**. Zo zie je wat je typt, en wordt een regel pas bij Enter verstuurd.
   - optioneel: *Terminal → Implicit CR in every LF* aanvinken
5. Klik *Open*. De LED van de HC-06 brandt continu. Typ `SHOW`.

Via USB werkt alles hetzelfde: Arduino seriële monitor op **115200 baud**, regeleinde naar keuze.

> Plak meerdere commando's **één regel per keer**. SoftwareSerial kan niet tegelijk zenden en ontvangen; tijdens een antwoord van de robot kunnen nieuwe tekens verloren gaan.

#### commando's
Deze commando's horen bij de definitieve code, [evaluatiecode v2](../code/finaal/evaluatiecode%20v2/readme.md). De [app](../code/app/readme.md) stuurt ze voor je. Hoofdletters zijn niet verplicht. Sluit af met Enter (behalve `1` en `0`).

| commando | functie |
|---|---|
| `START` of `1` | rijden |
| `STOP` of `0` | stoppen |
| `SHOW` | alle actuele instellingen tonen |
| `KP?` `KI?` `KD?` | één regelwaarde opvragen |
| `<param>=<waarde>` | parameter wijzigen, bv. `KP=0.045` (punt, geen komma). Antwoord: `INSTELLING AANGEPAST` |
| `SAVE` | instellingen bewaren in EEPROM |
| `LOAD` | instellingen opnieuw uit EEPROM laden |
| `DEFAULT` | standaardinstellingen (nog niet bewaard) |
| `CAL` | sensoren kalibreren (5 s) |
| `DRV <links> <rechts>` | handmatig rijden, −255…255; stopt vanzelf na 400 ms zonder nieuw commando |

| parameter | bereik | standaard | betekenis |
|---|---|---|---|
| `SPEED` | 0–255 | 100 | basissnelheid (PWM) |
| `MAX` | 1–255 | 180 | hoogste PWM per motor |
| `KP` | 0–1 | 0,03 | proportioneel |
| `KI` | 0–1 | 0 | integrerend |
| `KD` | 0–1 | 0 | differentiërend |
| `TH` | 50–950 | 150 | sensorwaarde vanaf waar een sensor zwart ziet |
| `CYCLE` | 3–30 ms | 5 | cyclustijd van de regelkring |
| `DIFF` | 0–1 | 0,5 | deel van de correctie voor het buitenwiel |
| `WIDE` | 0 (uit) of 3–8 | 4 | aantal zwarte sensoren vanaf waar de robot ter plaatse draait in de krappe bocht |
| `LOST` | 0–2000 ms | 300 | zoektijd nadat de lijn verloren is |
| `SEARCH` | 0–255 | 60 | PWM van het buitenwiel bij het ter plaatse draaien |
| `BACK` | 0–255 | 60 | hoogste PWM achteruit van het binnenwiel |
| `FAST` | 0–150 | 0 | extra PWM op rechte stukken |
| `BRAKE` | 0/1 | 0 | 1 = beide motoren vooruit op dezelfde manier aangestuurd |
| `CROSS` | 4–8 | 5 | zoveel sensoren zwart (kort na elkaar) = kruispunt, voor de rondetijden |
| `MID` | 0–500 ms | 0 | de lijn lag hoogstens zo lang voor het kruispunt in het midden; 0 = niet controleren |
| `HOLD` | 0–200 ms | 0 | zo lang koers aanhouden bij plots veel zwart, zodat de robot op het kruispunt rechtdoor rijdt; 0 = uit |
| `SLOW` | 0–200 ms | 0 | zo lang remmen als na een lang recht stuk een bocht begint (werkt alleen als `FAST` groter is dan 0); 0 = uit |
| `REV` | 0/1 | 0 | stuurrichting omkeren |
| `DEBUG` | 0/1 | 0 | meetwaarden tonen via USB |

### kalibratie
De robot kalibreert **bij elke start**: 2 seconden na het inschakelen, gedurende 5 seconden. De motoren staan dan uit. De kalibratie wordt niet in EEPROM bewaard.

1. Zet de robot met de sensoren dwars over de lijn en schakel hem in.
2. Schuif hem gedurende de kalibratie langzaam heen en weer, zodat **elke** sensor boven zwart en boven wit komt.
3. Wacht op `KALIBRATIE KLAAR`. Via USB zie je per sensor de laagste en hoogste waarde, met een waarschuwing bij te weinig contrast.
4. Opnieuw kalibreren kan met `CAL` of de knop in de app.

### settings
De robot rijdt het snelst met deze parameters (3 toeren van 4144 mm in 16,58 s, zie [parcours](../parcours/readme.md)):

| SPEED | KP | KI | KD | MAX | TH | CYCLE | DIFF | WIDE | LOST | SEARCH | BACK | FAST | BRAKE | gemiddelde snelheid |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 120 | 0,045 | 0 | 0,005 | 255 | 150 | 3 | 0,30 | 3 | 600 | 100 | 60 | 70 | 0 | **0,75 m/s** |

Dit zijn niet de standaardwaarden in de code. Stel ze één keer in met de app en klik op *Bewaren in EEPROM*.

Zelf afregelen:
1. Begin met een lage `SPEED` (bv. 60) en `FAST=0`.
2. Slingert de robot op rechte stukken: `KP` lager of `KD` hoger. Reageert hij te traag: `KP` hoger.
3. Rijdt hij rechtdoor uit de krappe bocht: `WIDE` lager. Draait hij te traag rond: `SEARCH` hoger. Stopt hij voor hij de lijn terugvindt: `LOST` hoger.
4. Neemt hij op het kruispunt de verkeerde afslag: `HOLD` hoger (begin met 40). Reageert hij daardoor te laat in de krappe bocht: `HOLD` lager.
5. Gaat hij te snel in de bocht na een lang recht stuk: `SLOW` hoger (begin met 50), of `FAST` lager.
6. Verhoog `SPEED` in stappen van 10, en daarna `FAST`. Vliegt hij uit een bocht, zet dan eerst `FAST` lager.
7. `SAVE`

### rondetijden
1. Zet de robot op parcours 1 of 2 en kies dat parcours in de app. Kies ook of de robot het kruispunt **1 of 2 keer per ronde** ziet. Hij rijdt er 2 keer per ronde over, maar op de robot bleek dat hij soms maar één van de twee richtingen herkent.
2. Druk op START. De tijd begint bij het **eerste kruispunt**.
3. Laat de robot 3 rondes rijden tot de klok vanzelf stopt: na 4 meldingen (1 keer per ronde) of 7 meldingen (2 keer per ronde). De robot rijdt door.
4. Druk op STOP. De app toont de tijd per ronde en het totaal.

Na STOP toont de app wat de robot gezien heeft (`KRUISPUNTEN: … MEESTE ZWART: … SAMEN: … MIDDEN: …`). Mist hij het kruispunt, zet `CROSS` dan lager dan of gelijk aan `SAMEN`, of `MID` hoger dan `MIDDEN`. Telt hij ook een bocht mee (vals kruispunt), zet `CROSS` dan één hoger (6, daarna 7). Het maximum is 8, maar dan moeten alle sensoren zwart zien en mist hij sneller een kruispunt.

De regel `RONDES: … TIJD: …` die de robot zelf na STOP stuurt, rekent altijd met 2 meldingen per ronde. Gebruik bij 1 keer per ronde de tijden in de app.

De eerste ronde heeft een vliegende start. De tijd is dus niet precies dezelfde als met een stopwatch vanaf stilstand.

### start/stop button
- **Locatie:** de drukknop op de perfboard (D10).
- Eén keer drukken: rijden. Opnieuw drukken: stoppen. De knop werkt pas na de kalibratie.
- Start/stop kan ook met de app of met `START` en `STOP`.

### LED (D12)
| LED | betekenis |
|---|---|
| aan | minstens één sensor ziet zwart |
| uit | geen enkele sensor ziet zwart |
