#include <SoftwareSerial.h>
#include <EEPROM.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// ============================================================
// LINEFOLLOWER - BAANTEST MET BLUETOOTH EN EEPROM
//
// Arduino Nano ATmega328P
// QTR-8A
// DRV8833
// HC-06
//
// Functies:
// - Kalibratie van 8 analoge sensoren
// - Genormaliseerde lijnpositie
// - PID-regeling
// - Instelbare cyclustijd
// - Parameters wijzigen via Bluetooth of USB
// - Parameters bewaren in EEPROM
// - Start/stop via knop en Bluetooth
// - LED AAN wanneer zwart gedetecteerd wordt
// - Stoppen wanneer lijn verloren raakt
//
// VERSIE 2 (aanpassingen t.o.v. de evaluatiecode):
// - LOST:   bij lijnverlies niet meteen stoppen, maar LOST ms
//           verder draaien naar de kant waar de lijn het laatst
//           was (bv. in een scherpe bocht van 180 graden).
//           LOST=0 = oud gedrag (meteen stoppen).
// - SEARCH: PWM van het buitenwiel tijdens dat zoeken.
// - BACK:   binnenwiel mag tot -BACK achteruit draaien in scherpe
//           bochten en tijdens het zoeken. BACK=0 = oud gedrag.
// - WIDE:   ziet WIDE of meer sensoren zwart terwijl de lijn net
//           aan de zijkant zat (lijn langs de balk in een krappe
//           bocht), dan blijft de robot naar die kant draaien.
// - DIFF:   verdeling van de correctie over buiten-/binnenwiel,
//           zoals in de HOGENT-template (0.5 = oud gedrag).
// - DRV:    handmatig rijden (zie de instellingen-app).
// - FAST:   extra PWM op rechte stukken (lijn in het midden),
//           geleidelijk opgebouwd, meteen weg in een bocht.
// - BRAKE:  1 = rechtermotor vooruit ook met slow decay, net als de
//           linkermotor (beide remmen tussen de pulsen).
//           0 = oud gedrag (rechts fast decay).
// - Rondetijden: het kruispunt van het parcours dient als
//   tijdmeetpunt (2 passages per ronde), zie RONDETIJDEN.
//   CROSS en MID stellen de herkenning van het kruispunt in.
// - HOLD:   ziet de robot plots veel zwart, dan houdt hij eerst HOLD ms
//           zijn koers aan. Een kruispunt is dan al voorbij; pas als
//           het zwart blijft (krappe bocht), draait hij ter plaatse.
//           HOLD=0 = oud gedrag (meteen draaien).
// - SLOW:   zo lang [ms] remt de robot als na een lang recht stuk een
//           bocht begint: SPEED min FAST in plaats van SPEED plus FAST.
//           SLOW=0 = uit.
// - EEPROM-versie 8; opgeslagen instellingen van versie 3 tot 7 en
//   van de evaluatiecode (versie 1) worden overgenomen.
// ============================================================


// ============================================================
// PINNEN
// ============================================================

// QTR-8A
const byte SENSOR_PINS[8] = {
  A0, A1, A2, A3, A4, A5, A6, A7
};

const byte QTR_LEDON = 13;

// Linker motor - Gearmotor 1
const byte M1_IN4 = 2;
const byte M1_IN3 = 3;

// Rechter motor - Gearmotor 2
const byte M2_IN2 = 5;
const byte M2_IN1 = 6;

// Fysieke knop
const byte BUTTON_PIN = 10;

// Witte LED
const byte LED_PIN = 12;

// Bluetooth
SoftwareSerial bluetooth(7, 8);  // RX, TX


// ============================================================
// EEPROM-INSTELLINGEN
// ============================================================

const uint32_t EEPROM_MAGIC = 0x4C463031UL;
const uint16_t SETTINGS_VERSION = 8;

struct Settings
{
  uint32_t magic;
  uint16_t version;

  int16_t baseSpeed;
  int16_t maxSpeed;

  float kp;
  float ki;
  float kd;

  int16_t blackThreshold;
  uint16_t cycleMs;

  uint8_t debug;
  uint8_t reverseSteering;

  // Nieuw in versie 2
  uint16_t lostMs;       // zoektijd na lijnverlies [ms], 0 = meteen stoppen
  int16_t searchSpeed;   // PWM buitenwiel tijdens zoeken
  int16_t backMax;       // max. PWM achteruit voor het binnenwiel, 0 = nooit

  // Nieuw in versie 3
  uint8_t wideCount;     // vanaf zoveel zwarte sensoren: lijn ligt langs de balk, 0 = uit
  float diff;            // deel van de correctie voor het buitenwiel (0.5 = oud gedrag)

  // Nieuw in versie 4
  int16_t fastBoost;     // extra PWM op rechte stukken (lijn in het midden), 0 = uit

  // Nieuw in versie 5
  uint8_t brake;         // 1 = rechtermotor vooruit met slow decay (zoals links), 0 = oud gedrag

  // Nieuw in versie 6: herkenning van het kruispunt
  uint8_t crossMin;      // zoveel sensoren (kort na elkaar) zwart = kruispunt
  uint16_t midMs;        // lijn lag hoogstens zo lang geleden in het midden, 0 = niet controleren

  // Nieuw in versie 7
  uint8_t holdMs;        // koers aanhouden bij plots veel zwart (kruispunt) [ms], 0 = uit

  // Nieuw in versie 8
  uint8_t slowMs;        // remtijd bij het begin van een bocht na een recht stuk [ms], 0 = uit

  uint16_t checksum;
};

// Versie 3 tot 7 hebben dezelfde velden op dezelfde plaats, maar
// stoppen vroeger. Hun checksum staat waar nu het eerste nieuwe
// veld begint: FAST (versie 3), BRAKE (versie 4), CROSS (versie 5),
// HOLD (versie 6), SLOW (versie 7).
const size_t SIZE_V3 = offsetof(Settings, fastBoost);
const size_t SIZE_V4 = offsetof(Settings, brake);
const size_t SIZE_V5 = offsetof(Settings, crossMin);
const size_t SIZE_V6 = offsetof(Settings, holdMs);
const size_t SIZE_V7 = offsetof(Settings, slowMs);

// Controle bij het compileren: deze plaatsen mogen niet verschuiven.
static_assert(SIZE_V3 == 39 && SIZE_V4 == 41 &&
              SIZE_V5 == 42 && SIZE_V6 == 45 && SIZE_V7 == 46,
              "Opbouw van Settings is veranderd");

// Opbouw van versie 1 (evaluatiecode), alleen om oude
// EEPROM-instellingen over te nemen.
struct SettingsV1
{
  uint32_t magic;
  uint16_t version;
  int16_t baseSpeed;
  int16_t maxSpeed;
  float kp;
  float ki;
  float kd;
  int16_t blackThreshold;
  uint16_t cycleMs;
  uint8_t debug;
  uint8_t reverseSteering;
  uint16_t checksum;
};

Settings settings;


// ============================================================
// OVERIGE CONSTANTEN
// ============================================================

// Midden van de acht sensoren
const int LINE_CENTER = 3500;

// De individuele sensorwaarden worden na kalibratie
// genormaliseerd tussen 0 en 1000.
const int NORMALIZED_MIN_RANGE = 100;

// Debug maximaal vijfmaal per seconde
const unsigned long DEBUG_INTERVAL_MS = 200;

// Sensorcalibratie duurt 5 seconden
const unsigned long CALIBRATION_MS = 5000;


// ============================================================
// STATUS
// ============================================================

bool running = false;
bool lineDetected = false;
int blackCount = 0;          // aantal sensoren dat zwart ziet (versie 3)
float boostLevel = 0.0f;      // huidige extra snelheid op rechte stukken (versie 4)

// Remmen na een recht stuk (SLOW, versie 8)
const float STRAIGHT_MIN = 0.7f;  // recht stuk van minstens ongeveer 360 ms
float straightLevel = 0.0f;       // 0..1, loopt op zolang de lijn in het midden ligt
bool slowActive = false;          // remtijd loopt
unsigned long slowSinceMs = 0;
float slowPwm = 0.0f;             // zoveel PWM onder SPEED tijdens het remmen
bool brakingNow = false;          // deze cyclus remmen: ook rechts slow decay

int sensorRaw[8];
int sensorNormalized[8];

int sensorMin[8];
int sensorMax[8];

int currentPosition = LINE_CENTER;

float previousError = 0.0f;
float integral = 0.0f;

// Kant waar de lijn het laatst gezien werd (zelfde teken als de fout):
// +1 / -1, 0 = nog onbekend
int8_t lastSide = 0;

// Koers aanhouden bij plots veel zwart (HOLD)
bool manyBlack = false;
unsigned long manyBlackSinceMs = 0;

// Zoeken na lijnverlies
bool searching = false;
unsigned long lostSinceMs = 0;

// Handmatig rijden (commando DRV <links> <rechts>)
// Veiligheid: zonder nieuw DRV-commando binnen MANUAL_TIMEOUT_MS
// stoppen de motoren vanzelf (bv. als Bluetooth wegvalt).
bool manualActive = false;
unsigned long manualLastMs = 0;
const unsigned long MANUAL_TIMEOUT_MS = 400;

// Rondetijden (zie RONDETIJDEN)
const byte LINE_MAX_BLACK = 4;               // tot zoveel zwarte sensoren = gewone lijn
const unsigned long CROSS_WINDOW_MS = 25;   // sensoren die binnen deze tijd zwart zagen, tellen samen
const unsigned long CROSS_LOCKOUT_MS = 1000; // kortste tijd tussen 2 kruispunten
const byte CROSS_PER_LAP = 2;                // passages per ronde (parcours 1 en 2)
const byte LAPS_TO_TIME = 3;                 // na zoveel rondes stopt de tijdmeting

unsigned int crossCount = 0;      // aantal passages sinds START
unsigned long firstCrossMs = 0;   // eerste passage = begin van de tijdmeting
unsigned long lastCrossMs = 0;
unsigned long centeredMs = 0;     // laatste keer dat de lijn in het midden lag
unsigned long blackMs[8];         // laatste keer dat elke sensor zwart zag
bool crossActive = false;         // bezig over een breed zwart stuk
unsigned long lapStartMs = 0;
unsigned long bestLapMs = 0;

// Controle van de herkenning, getoond na STOP
byte mostBlack = 0;                 // meeste zwarte sensoren tegelijk
byte mostTogether = 0;              // idem, kort na elkaar (CROSS_WINDOW_MS)
unsigned long shortestCenterMs = 0; // kortste tijd sinds 'midden' bij een breed zwart stuk

// Bericht dat teken per teken verstuurd wordt
char lapMessage[28];
byte lapMessagePos = 0;

// Laatst aangestuurde PWM-waarden
int lastLeftSpeed = 0;
int lastRightSpeed = 0;

// Tijd
unsigned long lastCycleUs = 0;
unsigned long lastDebugMs = 0;

// Knop
bool lastButtonReading = LOW;
bool stableButtonState = LOW;

unsigned long lastButtonChangeMs = 0;
const unsigned long BUTTON_DEBOUNCE_MS = 30;

// Commando-buffers
char btBuffer[40];
byte btLength = 0;

char usbBuffer[40];
byte usbLength = 0;


// ============================================================
// STANDAARDINSTELLINGEN
// ============================================================

void setDefaultSettings()
{
  // Initialiseer alle bytes, ook eventuele padding.
  memset(&settings, 0, sizeof(settings));

  settings.magic = EEPROM_MAGIC;
  settings.version = SETTINGS_VERSION;

  settings.baseSpeed = 100;
  settings.maxSpeed = 180;

  settings.kp = 0.030f;
  settings.ki = 0.000f;
  settings.kd = 0.000f;

  // Uit jouw werkelijke QTR-metingen:
  // wit ongeveer 30
  // zwart vanaf ongeveer 150
  settings.blackThreshold = 150;

  settings.cycleMs = 5;

  settings.debug = 0;
  settings.reverseSteering = 0;

  // Nieuw in versie 2: voorstelwaarden, nog af te stellen op de baan
  settings.lostMs = 300;
  settings.searchSpeed = 60;
  settings.backMax = 60;

  // Nieuw in versie 3
  settings.wideCount = 4;   // voorstel, af te stellen (0 = uit)
  settings.diff = 0.5f;     // 0.5 = zelfde gedrag als de evaluatiecode

  // Nieuw in versie 4
  settings.fastBoost = 0;   // uit; zelfde gedrag als versie 3

  // Nieuw in versie 5
  settings.brake = 0;       // uit; zelfde gedrag als versie 4

  // Nieuw in versie 6
  settings.crossMin = 5;    // getest op de robot
  settings.midMs = 0;       // getest op de robot (60 was te streng)

  // Nieuw in versie 7
  settings.holdMs = 0;      // uit; zelfde gedrag als versie 6

  // Nieuw in versie 8
  settings.slowMs = 0;      // uit; zelfde gedrag als versie 7
}


// ============================================================
// EEPROM-CHECKSUM
// ============================================================

// count = aantal bytes voor het veld 'checksum'
uint16_t calculateChecksum(const Settings &data, size_t count)
{
  const byte *bytes = (const byte *)&data;

  uint16_t result = 0xA55A;

  for (size_t i = 0; i < count; i++)
  {
    result = (uint16_t)(
      (result << 5) |
      (result >> 11)
    );

    result ^= bytes[i];
  }

  return result;
}


// ============================================================
// INSTELLINGEN VALIDEREN
// ============================================================

bool validSettings(const Settings &data)
{
  if (data.magic != EEPROM_MAGIC)
    return false;

  if (data.version != SETTINGS_VERSION)
    return false;

  if (data.checksum != calculateChecksum(data, offsetof(Settings, checksum)))
    return false;

  if (data.baseSpeed < 0 || data.baseSpeed > 255)
    return false;

  if (data.maxSpeed < 1 || data.maxSpeed > 255)
    return false;

  if (isnan(data.kp) || isinf(data.kp) ||
      data.kp < 0 || data.kp > 1)
    return false;

  if (isnan(data.ki) || isinf(data.ki) ||
      data.ki < 0 || data.ki > 1)
    return false;

  if (isnan(data.kd) || isinf(data.kd) ||
      data.kd < 0 || data.kd > 1)
    return false;

  if (data.blackThreshold < 50 ||
      data.blackThreshold > 950)
    return false;

  if (data.cycleMs < 3 || data.cycleMs > 30)
    return false;

  if (data.debug > 1 || data.reverseSteering > 1)
    return false;

  if (data.lostMs > 2000)
    return false;

  if (data.searchSpeed < 0 || data.searchSpeed > 255)
    return false;

  if (data.backMax < 0 || data.backMax > 255)
    return false;

  if (data.wideCount == 1 || data.wideCount == 2 || data.wideCount > 8)
    return false;

  if (isnan(data.diff) || data.diff < 0 || data.diff > 1)
    return false;

  if (data.fastBoost < 0 || data.fastBoost > 150)
    return false;

  if (data.brake > 1)
    return false;

  if (data.crossMin < 4 || data.crossMin > 8)
    return false;

  if (data.midMs > 500)
    return false;

  if (data.holdMs > 200)
    return false;

  if (data.slowMs > 200)
    return false;

  return true;
}


// ============================================================
// EEPROM OPSLAAN
// ============================================================

void saveSettings()
{
  settings.magic = EEPROM_MAGIC;
  settings.version = SETTINGS_VERSION;

  settings.checksum = calculateChecksum(settings, offsetof(Settings, checksum));

  EEPROM.put(0, settings);
}


// ============================================================
// INSTELLINGEN VAN VERSIE 3 TOT 7 OVERNEMEN
//
// size = aantal bytes voor de checksum in die versie.
// De nieuwere velden houden hun standaardwaarde.
// ============================================================

bool migrateSettings(uint16_t version, size_t size)
{
  Settings migrated = settings;
  byte *bytes = (byte *)&migrated;

  for (size_t i = 0; i < size; i++)
  {
    bytes[i] = EEPROM.read(i);
  }

  uint16_t storedChecksum;
  EEPROM.get(size, storedChecksum);

  if (migrated.version != version ||
      storedChecksum != calculateChecksum(migrated, size))
    return false;

  migrated.version = SETTINGS_VERSION;
  migrated.checksum = calculateChecksum(migrated, offsetof(Settings, checksum));

  if (!validSettings(migrated))
    return false;

  settings = migrated;
  return true;
}


// ============================================================
// EEPROM INLADEN
// ============================================================

bool loadSettings()
{
  Settings loaded;

  EEPROM.get(0, loaded);

  if (validSettings(loaded))
  {
    settings = loaded;
    return true;
  }

  // Instellingen van een vorige v2-versie overnemen.
  if (migrateSettings(7, SIZE_V7) ||
      migrateSettings(6, SIZE_V6) ||
      migrateSettings(5, SIZE_V5) ||
      migrateSettings(4, SIZE_V4) ||
      migrateSettings(3, SIZE_V3))
  {
    return true;
  }

  // Oude instellingen van de evaluatiecode (versie 1) overnemen.
  // De checksum van versie 1 wordt met dezelfde formule berekend,
  // over alle bytes voor het veld 'checksum'.
  SettingsV1 old;

  EEPROM.get(0, old);

  if (old.magic != EEPROM_MAGIC || old.version != 1)
    return false;

  const byte *bytes = (const byte *)&old;
  uint16_t sum = 0xA55A;

  for (size_t i = 0; i < offsetof(SettingsV1, checksum); i++)
  {
    sum = (uint16_t)((sum << 5) | (sum >> 11));
    sum ^= bytes[i];
  }

  if (sum != old.checksum)
    return false;

  Settings migrated = settings;      // nieuwe velden: standaardwaarden

  migrated.baseSpeed = old.baseSpeed;
  migrated.maxSpeed = old.maxSpeed;
  migrated.kp = old.kp;
  migrated.ki = old.ki;
  migrated.kd = old.kd;
  migrated.blackThreshold = old.blackThreshold;
  migrated.cycleMs = old.cycleMs;
  migrated.debug = old.debug;
  migrated.reverseSteering = old.reverseSteering;
  migrated.magic = EEPROM_MAGIC;
  migrated.version = SETTINGS_VERSION;
  migrated.checksum = calculateChecksum(migrated, offsetof(Settings, checksum));

  if (!validSettings(migrated))
    return false;

  settings = migrated;

  return true;
}


// ============================================================
// MOTOREN STOPPEN
// ============================================================

void stopMotors()
{
  digitalWrite(M1_IN4, LOW);
  digitalWrite(M1_IN3, LOW);

  digitalWrite(M2_IN2, LOW);
  digitalWrite(M2_IN1, LOW);

  lastLeftSpeed = 0;
  lastRightSpeed = 0;
}


// ============================================================
// LINKER MOTOR - CORRECTE VOORUITRICHTING
//
// Links = OUT1 / OUT2
// D2 = HIGH
// D3 = inverse PWM
// ============================================================

void setLeftMotor(int speedMotor)
{
  speedMotor = constrain(speedMotor, -255, 255);

  if (speedMotor == 0)
  {
    digitalWrite(M1_IN4, LOW);
    digitalWrite(M1_IN3, LOW);
  }
  else if (speedMotor > 0)
  {
    digitalWrite(M1_IN4, HIGH);

    analogWrite(
      M1_IN3,
      255 - speedMotor
    );
  }
  else
  {
    // Achteruit (versie 2). D2 (IN4) heeft geen PWM en blijft
    // dus digitaal: IN4 LOW, PWM op IN3 (D3).
    // DRV8833: andere draairichting, fast decay.
    digitalWrite(M1_IN4, LOW);

    analogWrite(
      M1_IN3,
      -speedMotor
    );
  }

  lastLeftSpeed = speedMotor;
}


// ============================================================
// RECHTER MOTOR - CORRECTE VOORUITRICHTING
//
// Rechts = OUT3 / OUT4
// D5 = PWM
// D6 = LOW
// ============================================================

void setRightMotor(int speedMotor)
{
  speedMotor = constrain(speedMotor, -255, 255);

  if (speedMotor == 0)
  {
    digitalWrite(M2_IN2, LOW);
    digitalWrite(M2_IN1, LOW);
  }
  else if (speedMotor > 0 && (settings.brake || brakingNow))
  {
    // Versie 5, BRAKE=1: slow decay, net als de linkermotor.
    // IN2 HIGH, omgekeerde PWM op IN1 (D6).
    digitalWrite(M2_IN2, HIGH);

    analogWrite(
      M2_IN1,
      255 - speedMotor
    );
  }
  else if (speedMotor > 0)
  {
    digitalWrite(M2_IN1, LOW);

    analogWrite(
      M2_IN2,
      speedMotor
    );
  }
  else
  {
    // Achteruit (versie 2): IN2 LOW, PWM op IN1 (D6).
    digitalWrite(M2_IN2, LOW);

    analogWrite(
      M2_IN1,
      -speedMotor
    );
  }

  lastRightSpeed = speedMotor;
}


// ============================================================
// BEIDE MOTOREN
// ============================================================

void setMotors(int leftSpeed, int rightSpeed)
{
  setLeftMotor(leftSpeed);
  setRightMotor(rightSpeed);
}


// ============================================================
// PID-STATUS RESETTEN
// ============================================================

void resetPID()
{
  previousError = 0.0f;
  integral = 0.0f;

  // Versie 2: zoektoestand en handmatig rijden wissen
  lastSide = 0;
  searching = false;
  manyBlack = false;
  manualActive = false;
  boostLevel = 0.0f;
  straightLevel = 0.0f;
  slowActive = false;
  brakingNow = false;
}


// ============================================================
// RONDETIJDEN
//
// Het parcours kruist zichzelf een keer. De robot rijdt dus twee
// keer per ronde over het kruispunt, telkens in een andere
// richting. Tussen passage 1 en 3 (3 en 5, ...) ligt precies
// een ronde. De eerste passage start de tijdmeting, na
// LAPS_TO_TIME rondes (passage 7) stopt ze. De robot rijdt door.
//
// Kruispunt = CROSS of meer sensoren zwart binnen CROSS_WINDOW_MS,
// ook aan de linker- en de rechterkant van de balk. Rijdt de robot
// wat schuin, dan worden de sensoren immers kort na elkaar zwart.
// De lijn moet hoogstens MID ms eerder in het midden gelegen hebben.
// In een krappe bocht zien ook veel sensoren zwart, maar daar komt
// de lijn van de zijkant.
//
// Bericht per passage: KRUIS <nummer> <ms sinds passage 1>
// SoftwareSerial blokkeert ongeveer 1 ms per teken. Daarom gaat
// er hoogstens een teken per regelcyclus naar Bluetooth.
// ============================================================

void resetLaps()
{
  crossCount = 0;
  bestLapMs = 0;
  mostBlack = 0;
  mostTogether = 0;
  shortestCenterMs = 9999;
  crossActive = false;

  // Alles 'lang geleden'
  centeredMs = millis() - 1000;

  for (byte i = 0; i < 8; i++)
    blackMs[i] = centeredMs;
}

void sendLapChar()
{
  char c = lapMessage[lapMessagePos];

  if (c != '\0')
  {
    bluetooth.write(c);
    lapMessagePos++;
  }
}

// Rest van het bericht meteen versturen, zodat het niet door
// een ander antwoord heen loopt.
void flushLapMessage()
{
  while (lapMessage[lapMessagePos] != '\0')
  {
    sendLapChar();
  }
}

void checkCrossing(float error)
{
  // Alle rondes gemeten
  if (crossCount > LAPS_TO_TIME * CROSS_PER_LAP)
    return;

  unsigned long now = millis();

  // Gewone lijn in het midden. Met een lage TH zien ook de
  // sensoren naast de lijn zwart, dus tot LINE_MAX_BLACK.
  if (blackCount <= LINE_MAX_BLACK && fabs(error) <= 1500.0f)
  {
    centeredMs = now;
  }

  // Sensoren tellen die nu of net daarvoor zwart zagen
  byte together = 0;
  bool leftSeen = false;
  bool rightSeen = false;

  for (byte i = 0; i < 8; i++)
  {
    if (sensorRaw[i] >= settings.blackThreshold)
      blackMs[i] = now;

    if (now - blackMs[i] <= CROSS_WINDOW_MS)
    {
      together++;

      if (i <= 1) leftSeen = true;
      if (i >= 6) rightSeen = true;
    }
  }

  if (blackCount > mostBlack)
    mostBlack = blackCount;

  if (together > mostTogether)
    mostTogether = together;

  if (together < settings.crossMin || !leftSeen || !rightSeen)
  {
    crossActive = false;
    return;
  }

  // Alleen het begin van een breed zwart stuk beoordelen
  if (crossActive)
    return;

  crossActive = true;

  unsigned long sinceCenter = now - centeredMs;

  if (sinceCenter < shortestCenterMs)
    shortestCenterMs = sinceCenter;

  if (settings.midMs > 0 && sinceCenter > settings.midMs)
    return;

  if (crossCount > 0 && now - lastCrossMs < CROSS_LOCKOUT_MS)
    return;

  lastCrossMs = now;

  if (crossCount == 0)
  {
    firstCrossMs = now;
    lapStartMs = now;
  }
  else if (crossCount % CROSS_PER_LAP == 0)
  {
    unsigned long lap = now - lapStartMs;

    if (bestLapMs == 0 || lap < bestLapMs)
      bestLapMs = lap;

    lapStartMs = now;
  }

  crossCount++;

  flushLapMessage();

  strcpy(lapMessage, "KRUIS ");
  utoa(crossCount, lapMessage + strlen(lapMessage), 10);
  strcat(lapMessage, " ");
  ultoa(now - firstCrossMs, lapMessage + strlen(lapMessage), 10);

  Serial.println(lapMessage);

  strcat(lapMessage, "\r\n");
  lapMessagePos = 0;
}

// Overzicht na het stoppen
void showLaps(Stream &port)
{
  port.print(F("KRUISPUNTEN: "));
  port.print(crossCount);

  port.print(F("  MEESTE ZWART: "));
  port.print(mostBlack);

  port.print(F("  SAMEN: "));
  port.print(mostTogether);

  port.print(F("  MIDDEN: "));
  port.print(shortestCenterMs);
  port.println(F(" ms"));

  if (crossCount <= CROSS_PER_LAP)
    return;

  port.print(F("RONDES: "));
  port.print((crossCount - 1) / CROSS_PER_LAP);

  port.print(F("  TIJD: "));
  port.print((lapStartMs - firstCrossMs) / 1000.0f, 2);

  port.print(F(" s  BESTE: "));
  port.print(bestLapMs / 1000.0f, 2);
  port.println(F(" s"));
}


// ============================================================
// ROBOT STARTEN
// ============================================================

void startRobot()
{
  // Eerst controleren of de lijn gezien wordt.
  // De regelcyclus zal daarna beslissen of rijden mag.
  resetPID();
  resetLaps();

  running = true;

  Serial.println(F("START"));
  bluetooth.println(F("START"));
}


// ============================================================
// ROBOT STOPPEN
// ============================================================

void stopRobot()
{
  bool wasRunning = running;

  running = false;

  stopMotors();
  resetPID();
  flushLapMessage();

  Serial.println(F("STOP"));
  bluetooth.println(F("STOP"));

  if (wasRunning)
  {
    showLaps(Serial);
    showLaps(bluetooth);
  }
}


// ============================================================
// SENSORWAARDEN UITLEZEN EN LIJN DETECTEREN
//
// BELANGRIJK:
// De LED volgt de RAW zwartdetectie.
// Hierdoor brandt de LED ook wanneer de robot stil staat.
// ============================================================

void readSensors()
{
  lineDetected = false;
  blackCount = 0;

  for (int i = 0; i < 8; i++)
  {
    int raw = analogRead(SENSOR_PINS[i]);

    sensorRaw[i] = raw;

    // Zwart detecteren uit jouw metingen
    if (raw >= settings.blackThreshold)
    {
      lineDetected = true;
      blackCount++;
    }

    // Genormaliseerde waarde bepalen
    int range = sensorMax[i] - sensorMin[i];

    long normalized;

    if (range >= NORMALIZED_MIN_RANGE)
    {
      normalized =
        ((long)raw - sensorMin[i]) *
        1000L / range;
    }
    else
    {
      // Veilige benadering wanneer een sensor
      // tijdens de kalibratie onvoldoende contrast zag.
      // Gebaseerd op jouw gemeten wit/zwartwaarden.
      normalized =
        ((long)raw - 30L) *
        1000L / 800L;
    }

    sensorNormalized[i] = constrain(
      normalized,
      0L,
      1000L
    );
  }

  // WITTE LED:
  // Minstens 1 sensor zwart = AAN
  // Alle sensoren wit = UIT
  digitalWrite(
    LED_PIN,
    lineDetected ? HIGH : LOW
  );
}


// ============================================================
// LIJNPOSITIE BEPALEN
//
// A0 =    0
// A1 = 1000
// A2 = 2000
// A3 = 3000
// A4 = 4000
// A5 = 5000
// A6 = 6000
// A7 = 7000
//
// Gewenste positie = 3500
// ============================================================

int calculateLinePosition()
{
  long weightedSum = 0;
  long totalWeight = 0;

  for (int i = 0; i < 8; i++)
  {
    // Alleen sensoren die echt voldoende zwart zien
    // gebruiken voor de lijnpositie.
    if (sensorRaw[i] >= settings.blackThreshold)
    {
      long weight = sensorNormalized[i];

      weightedSum +=
        weight * (i * 1000L);

      totalWeight += weight;
    }
  }

  if (totalWeight == 0)
  {
    return LINE_CENTER;
  }

  return (int)(weightedSum / totalWeight);
}


// ============================================================
// SENSOREN KALIBREREN
//
// Beweeg gedurende 5 seconden alle sensoren
// over wit en zwart.
//
// Motoren zijn tijdens kalibratie uitgeschakeld.
// ============================================================

void calibrateSensors()
{
  running = false;
  stopMotors();
  resetPID();

  Serial.println(F("KALIBRATIE GESTART"));
  bluetooth.println(F("KALIBRATIE GESTART"));

  for (int i = 0; i < 8; i++)
  {
    sensorMin[i] = 1023;
    sensorMax[i] = 0;
  }

  unsigned long startTime = millis();

  while (millis() - startTime < CALIBRATION_MS)
  {
    bool blackNow = false;

    for (int i = 0; i < 8; i++)
    {
      int raw = analogRead(SENSOR_PINS[i]);

      if (raw < sensorMin[i])
        sensorMin[i] = raw;

      if (raw > sensorMax[i])
        sensorMax[i] = raw;

      if (raw >= settings.blackThreshold)
        blackNow = true;
    }

    // Ook tijdens kalibratie:
    // LED aan als zwart gezien wordt.
    digitalWrite(
      LED_PIN,
      blackNow ? HIGH : LOW
    );

    delay(2);
  }

  Serial.println(F("KALIBRATIE KLAAR"));

  for (int i = 0; i < 8; i++)
  {
    Serial.print(F("Sensor "));
    Serial.print(i + 1);

    Serial.print(F(": MIN="));
    Serial.print(sensorMin[i]);

    Serial.print(F(" MAX="));
    Serial.println(sensorMax[i]);

    if ((sensorMax[i] - sensorMin[i]) < 100)
    {
      Serial.println(
        F("WAARSCHUWING: sensor zag weinig contrast")
      );
    }
  }

  bluetooth.println(F("KALIBRATIE KLAAR"));

  lastCycleUs = micros();
}


// ============================================================
// HUIDIGE INSTELLINGEN TONEN
// ============================================================

void showSettings(Stream &port)
{
  port.println();
  port.println(F("=== INSTELLINGEN ==="));

  port.print(F("KP="));
  port.println(settings.kp, 5);

  port.print(F("KI="));
  port.println(settings.ki, 5);

  port.print(F("KD="));
  port.println(settings.kd, 5);

  port.print(F("SPEED="));
  port.println(settings.baseSpeed);

  port.print(F("MAX="));
  port.println(settings.maxSpeed);

  port.print(F("TH="));
  port.println(settings.blackThreshold);

  port.print(F("CYCLE="));
  port.println(settings.cycleMs);

  port.print(F("DEBUG="));
  port.println(settings.debug);

  port.print(F("REV="));
  port.println(settings.reverseSteering);

  port.print(F("LOST="));
  port.println(settings.lostMs);

  port.print(F("SEARCH="));
  port.println(settings.searchSpeed);

  port.print(F("BACK="));
  port.println(settings.backMax);

  port.print(F("WIDE="));
  port.println(settings.wideCount);

  port.print(F("DIFF="));
  port.println(settings.diff, 2);

  port.print(F("FAST="));
  port.println(settings.fastBoost);

  port.print(F("BRAKE="));
  port.println(settings.brake);

  port.print(F("CROSS="));
  port.println(settings.crossMin);

  port.print(F("MID="));
  port.println(settings.midMs);

  port.print(F("HOLD="));
  port.println(settings.holdMs);

  port.print(F("SLOW="));
  port.println(settings.slowMs);

  port.print(F("RUNNING="));
  port.println(running ? 1 : 0);

  port.print(F("BLACK="));
  port.println(lineDetected ? 1 : 0);

  port.println(F("===================="));
}


// ============================================================
// HULPFUNCTIE: GETAL LEZEN
//
// Controleert ook of het volledige getal geldig is.
// ============================================================

bool parseNumber(const char *text, float &result)
{
  if (text == NULL || text[0] == '\0')
    return false;

  char *endPointer;

  double value = strtod(text, &endPointer);

  if (endPointer == text)
    return false;

  if (*endPointer != '\0')
    return false;

  if (isnan(value) || isinf(value))
    return false;

  result = (float)value;

  return true;
}


// ============================================================
// COMMANDO VERWERKEN
// ============================================================

void processCommand(char *command, Stream &port)
{
  // Spaties aan het begin overslaan
  while (*command == ' ' || *command == '\t')
  {
    command++;
  }

  // Hoofdletters
  for (char *p = command; *p; p++)
  {
    if (*p >= 'a' && *p <= 'z')
      *p -= 32;
  }

  // Spaties achteraan verwijderen
  int len = strlen(command);

  while (len > 0 &&
         (command[len - 1] == ' ' ||
          command[len - 1] == '\t'))
  {
    command[--len] = '\0';
  }

  if (len == 0)
    return;

  flushLapMessage();


  // ----------------------------------------------------------
  // START / STOP
  // ----------------------------------------------------------

  if (strcmp(command, "START") == 0 ||
      strcmp(command, "1") == 0)
  {
    startRobot();
    return;
  }

  if (strcmp(command, "STOP") == 0 ||
      strcmp(command, "0") == 0)
  {
    stopRobot();
    return;
  }


  // ----------------------------------------------------------
  // SHOW
  // ----------------------------------------------------------

  if (strcmp(command, "SHOW") == 0)
  {
    showSettings(port);
    return;
  }


  // ----------------------------------------------------------
  // LOSSE PARAMETER OPVRAGEN
  // ----------------------------------------------------------

  if (strcmp(command, "KP?") == 0)
  {
    port.print(F("KP="));
    port.println(settings.kp, 5);
    return;
  }

  if (strcmp(command, "KI?") == 0)
  {
    port.print(F("KI="));
    port.println(settings.ki, 5);
    return;
  }

  if (strcmp(command, "KD?") == 0)
  {
    port.print(F("KD="));
    port.println(settings.kd, 5);
    return;
  }


  // ----------------------------------------------------------
  // SAVE
  // ----------------------------------------------------------

  if (strcmp(command, "SAVE") == 0)
  {
    saveSettings();

    port.println(F("OPGESLAGEN IN EEPROM"));
    return;
  }


  // ----------------------------------------------------------
  // LOAD
  // ----------------------------------------------------------

  if (strcmp(command, "LOAD") == 0)
  {
    // Eerst veilig stoppen.
    running = false;
    stopMotors();
    resetPID();

    if (loadSettings())
    {
      port.println(F("EEPROM INSTELLINGEN GELADEN"));
    }
    else
    {
      port.println(F("GEEN GELDIGE EEPROM INSTELLINGEN"));
    }

    return;
  }


  // ----------------------------------------------------------
  // DEFAULT
  // ----------------------------------------------------------

  if (strcmp(command, "DEFAULT") == 0)
  {
    running = false;
    stopMotors();
    resetPID();

    setDefaultSettings();

    port.println(F("STANDAARDINSTELLINGEN HERSTELD"));
    port.println(F("Gebruik SAVE om ze te bewaren."));

    return;
  }


  // ----------------------------------------------------------
  // CALIBRATIE
  // ----------------------------------------------------------

  if (strcmp(command, "CAL") == 0)
  {
    calibrateSensors();
    return;
  }


  // ----------------------------------------------------------
  // HANDMATIG RIJDEN: DRV <links> <rechts>
  //
  // Waarden -255..255 (negatief = achteruit), begrensd op MAX.
  // Geen antwoord bij succes, om Bluetooth niet te belasten.
  // ----------------------------------------------------------

  if (strncmp(command, "DRV ", 4) == 0)
  {
    char *end;
    long left = strtol(command + 4, &end, 10);
    char *next = end;
    long right = strtol(next, &end, 10);

    if (next == command + 4 || end == next || *end != '\0')
    {
      port.println(F("GEBRUIK: DRV <links> <rechts>"));
      return;
    }

    // Een rijdende robot eerst stoppen (PID uit).
    if (running)
    {
      stopRobot();
    }

    int limit = settings.maxSpeed;

    left = constrain(left, -limit, limit);
    right = constrain(right, -limit, limit);

    manualActive = (left != 0 || right != 0);
    manualLastMs = millis();

    setMotors((int)left, (int)right);
    return;
  }


  // ----------------------------------------------------------
  // NUMERIEKE PARAMETER
  // ----------------------------------------------------------

  char *equalSign = strchr(command, '=');

  if (equalSign == NULL)
  {
    port.println(F("ONBEKEND COMMANDO"));
    return;
  }

  *equalSign = '\0';

  const char *name = command;
  const char *valueText = equalSign + 1;

  float value;

  if (!parseNumber(valueText, value))
  {
    port.println(F("ONGELDIGE WAARDE"));
    return;
  }


  // ----------------------------------------------------------
  // KP
  // ----------------------------------------------------------

  if (strcmp(name, "KP") == 0)
  {
    if (value < 0 || value > 1)
    {
      port.println(F("KP BUITEN BEREIK 0..1"));
      return;
    }

    settings.kp = value;
  }


  // ----------------------------------------------------------
  // KI
  // ----------------------------------------------------------

  else if (strcmp(name, "KI") == 0)
  {
    if (value < 0 || value > 1)
    {
      port.println(F("KI BUITEN BEREIK 0..1"));
      return;
    }

    settings.ki = value;
    resetPID();
  }


  // ----------------------------------------------------------
  // KD
  // ----------------------------------------------------------

  else if (strcmp(name, "KD") == 0)
  {
    if (value < 0 || value > 1)
    {
      port.println(F("KD BUITEN BEREIK 0..1"));
      return;
    }

    settings.kd = value;
    resetPID();
  }


  // ----------------------------------------------------------
  // SNELHEID
  // ----------------------------------------------------------

  else if (strcmp(name, "SPEED") == 0)
  {
    if (value < 0 || value > 255 ||
        value != (int)value)
    {
      port.println(F("SPEED MOET 0..255 ZIJN"));
      return;
    }

    settings.baseSpeed = (int)value;
  }


  // ----------------------------------------------------------
  // MAXIMALE SNELHEID
  // ----------------------------------------------------------

  else if (strcmp(name, "MAX") == 0)
  {
    if (value < 1 || value > 255 ||
        value != (int)value)
    {
      port.println(F("MAX MOET 1..255 ZIJN"));
      return;
    }

    settings.maxSpeed = (int)value;
  }


  // ----------------------------------------------------------
  // ZWARTDETECTIEGRENS
  // ----------------------------------------------------------

  else if (strcmp(name, "TH") == 0)
  {
    if (value < 50 || value > 950 ||
        value != (int)value)
    {
      port.println(F("TH MOET 50..950 ZIJN"));
      return;
    }

    settings.blackThreshold = (int)value;
  }


  // ----------------------------------------------------------
  // CYCLUSTIJD
  // ----------------------------------------------------------

  else if (strcmp(name, "CYCLE") == 0)
  {
    if (value < 3 || value > 30 ||
        value != (int)value)
    {
      port.println(F("CYCLE MOET 3..30 MS ZIJN"));
      return;
    }

    settings.cycleMs = (int)value;
    resetPID();
    lastCycleUs = micros();
  }


  // ----------------------------------------------------------
  // DEBUG
  // ----------------------------------------------------------

  else if (strcmp(name, "DEBUG") == 0)
  {
    if (value != 0 && value != 1)
    {
      port.println(F("DEBUG = 0 OF 1"));
      return;
    }

    settings.debug = (byte)value;
  }


  // ----------------------------------------------------------
  // STUURRICHTING
  // ----------------------------------------------------------

  else if (strcmp(name, "REV") == 0)
  {
    if (value != 0 && value != 1)
    {
      port.println(F("REV = 0 OF 1"));
      return;
    }

    settings.reverseSteering = (byte)value;
  }


  // ----------------------------------------------------------
  // VERSIE 2: ZOEKEN NA LIJNVERLIES EN ACHTERUIT
  // ----------------------------------------------------------

  else if (strcmp(name, "LOST") == 0)
  {
    if (value < 0 || value > 2000 ||
        value != (int)value)
    {
      port.println(F("LOST MOET 0..2000 MS ZIJN"));
      return;
    }

    settings.lostMs = (uint16_t)value;
  }

  else if (strcmp(name, "SEARCH") == 0)
  {
    if (value < 0 || value > 255 ||
        value != (int)value)
    {
      port.println(F("SEARCH MOET 0..255 ZIJN"));
      return;
    }

    settings.searchSpeed = (int)value;
  }

  else if (strcmp(name, "BACK") == 0)
  {
    if (value < 0 || value > 255 ||
        value != (int)value)
    {
      port.println(F("BACK MOET 0..255 ZIJN"));
      return;
    }

    settings.backMax = (int)value;
  }

  else if (strcmp(name, "WIDE") == 0)
  {
    if (value != (int)value || value < 0 || value > 8 ||
        value == 1 || value == 2)
    {
      port.println(F("WIDE = 0 (UIT) OF 3..8"));
      return;
    }

    settings.wideCount = (uint8_t)value;
  }

  else if (strcmp(name, "DIFF") == 0)
  {
    if (value < 0 || value > 1)
    {
      port.println(F("DIFF MOET 0..1 ZIJN"));
      return;
    }

    settings.diff = value;
  }

  else if (strcmp(name, "FAST") == 0)
  {
    if (value < 0 || value > 150 ||
        value != (int)value)
    {
      port.println(F("FAST MOET 0..150 ZIJN"));
      return;
    }

    settings.fastBoost = (int)value;
  }

  else if (strcmp(name, "BRAKE") == 0)
  {
    if (value != 0 && value != 1)
    {
      port.println(F("BRAKE = 0 OF 1"));
      return;
    }

    settings.brake = (uint8_t)value;
  }

  else if (strcmp(name, "CROSS") == 0)
  {
    if (value < 4 || value > 8 ||
        value != (int)value)
    {
      port.println(F("CROSS MOET 4..8 ZIJN"));
      return;
    }

    settings.crossMin = (uint8_t)value;
  }

  else if (strcmp(name, "MID") == 0)
  {
    if (value < 0 || value > 500 ||
        value != (int)value)
    {
      port.println(F("MID MOET 0..500 MS ZIJN"));
      return;
    }

    settings.midMs = (uint16_t)value;
  }

  else if (strcmp(name, "HOLD") == 0)
  {
    if (value < 0 || value > 200 ||
        value != (int)value)
    {
      port.println(F("HOLD MOET 0..200 MS ZIJN"));
      return;
    }

    settings.holdMs = (uint8_t)value;
  }

  else if (strcmp(name, "SLOW") == 0)
  {
    if (value < 0 || value > 200 ||
        value != (int)value)
    {
      port.println(F("SLOW MOET 0..200 MS ZIJN"));
      return;
    }

    settings.slowMs = (uint8_t)value;
  }

  else
  {
    port.println(F("ONBEKENDE PARAMETER"));
    return;
  }


  // Bevestiging
  port.println(F("INSTELLING AANGEPAST"));
  showSettings(port);
}


// ============================================================
// COMMANDO'S INLEZEN
//
// Werkt voor zowel USB als Bluetooth.
//
// '1' en '0' worden onmiddellijk verwerkt.
// Andere commando's worden verwerkt na Enter.
// ============================================================

void readCommands(
  Stream &port,
  char *buffer,
  byte &length
)
{
  while (port.available())
  {
    char c = port.read();

    // Start/stop met één toets
    if (length == 0 && (c == '1' || c == '0'))
    {
      char singleCommand[2] = {c, '\0'};

      processCommand(singleCommand, port);
      continue;
    }

    // Enter / nieuwe regel
    if (c == '\r' || c == '\n')
    {
      if (length > 0)
      {
        buffer[length] = '\0';

        processCommand(buffer, port);

        length = 0;
      }

      continue;
    }

    // Gewone tekst
    if (length < 39)
    {
      buffer[length++] = c;
    }
    else
    {
      length = 0;

      port.println(F("COMMANDO TE LANG"));
    }
  }
}


// ============================================================
// FYSIEKE KNOP MET DEBOUNCE
// ============================================================

void checkButton()
{
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonReading)
  {
    lastButtonChangeMs = millis();
  }

  if ((millis() - lastButtonChangeMs) >
      BUTTON_DEBOUNCE_MS)
  {
    if (reading != stableButtonState)
    {
      stableButtonState = reading;

      if (stableButtonState == HIGH)
      {
        if (running)
        {
          stopRobot();
        }
        else
        {
          startRobot();
        }
      }
    }
  }

  lastButtonReading = reading;
}


// ============================================================
// REGELCYCLUS
// ============================================================

void controlCycle()
{
  // Sensoren ALTIJD lezen:
  // ook als de robot stilstaat.
  readSensors();

  brakingNow = false;

  // De LED wordt in readSensors() al aangepast.


  // ----------------------------------------------------------
  // ROBOT STAAT STIL
  // ----------------------------------------------------------

  if (!running)
  {
    // Handmatig rijden: motoren laten draaien zolang er
    // op tijd nieuwe DRV-commando's binnenkomen.
    if (manualActive &&
        millis() - manualLastMs < MANUAL_TIMEOUT_MS)
    {
      return;
    }

    manualActive = false;
    stopMotors();
    return;
  }


  // ----------------------------------------------------------
  // LIJN VERLOREN
  // ----------------------------------------------------------

  if (!lineDetected)
  {
    manyBlack = false;
    straightLevel = 0.0f;
    slowActive = false;

    // Versie 2: eerst LOST ms verder draaien naar de kant
    // waar de lijn het laatst was. Alleen als die kant
    // bekend is en LOST > 0; anders oud gedrag.
    if (settings.lostMs > 0 && lastSide != 0)
    {
      if (!searching)
      {
        searching = true;
        lostSinceMs = millis();
      }

      if (millis() - lostSinceMs < settings.lostMs)
      {
        int outer = settings.searchSpeed;
        int inner = -min(settings.backMax, settings.searchSpeed);

        // Zelfde tekenafspraak als de PID:
        // fout > 0 -> linkerwiel sneller.
        if (lastSide > 0)
          setMotors(outer, inner);
        else
          setMotors(inner, outer);

        return;
      }
    }

    stopRobot();

    Serial.println(F("LIJN VERLOREN"));
    bluetooth.println(F("LIJN VERLOREN"));

    return;
  }

  searching = false;


  // ----------------------------------------------------------
  // LIJNPOSITIE
  // ----------------------------------------------------------

  currentPosition = calculateLinePosition();


  // ----------------------------------------------------------
  // FOUT
  // ----------------------------------------------------------

  float error =
    (float)(currentPosition - LINE_CENTER);

  if (settings.reverseSteering)
  {
    error = -error;
  }

  // Kant onthouden voor het zoeken na lijnverlies.
  // Alleen als de lijn duidelijk aan de zijkant zit (buitenste
  // 2 sensoren aan elke kant). Verdwijnt de lijn vanuit het
  // midden, dan is de kant onbekend en stopt de robot zoals vroeger.
  //
  // Versie 3: zien WIDE of meer sensoren zwart, dan ligt de lijn
  // (bijna) langs de sensorbalk, bv. in een krappe 180-gradenbocht
  // waar de balk ver voor de wielen zit. Het gewogen gemiddelde
  // geeft dan "midden" en de robot zou rechtdoor rijden. Kwam de
  // lijn van de zijkant (lastSide bekend), dan blijft de robot
  // ter plaatse naar die kant draaien. Kwam ze vanuit het midden
  // (bv. een kruising), dan gewoon verder met de PID.
  checkCrossing(error);

  bool wide = settings.wideCount > 0 &&
              blackCount >= settings.wideCount;

  if (!wide)
  {
    if (error > 1500.0f) lastSide = 1;
    else if (error < -1500.0f) lastSide = -1;
    else lastSide = 0;
  }

  // Versie 7: HOLD. Komt de robot uit een bocht op het kruispunt, dan
  // is lastSide nog bekend en zou hij hieronder de verkeerde afslag
  // nemen. Daarom rijdt hij eerst HOLD ms verder met de laatste fout
  // van voor het zwarte stuk (de D-term is dan 0).
  bool many = (wide && lastSide != 0) ||
              blackCount >= settings.crossMin;

  if (many && !manyBlack)
    manyBlackSinceMs = millis();

  manyBlack = many;

  if (many && millis() - manyBlackSinceMs < settings.holdMs)
  {
    error = previousError;
  }
  else if (wide && lastSide != 0)
  {
    int outer = settings.searchSpeed;
    int inner = -min(settings.backMax, settings.searchSpeed);

    if (lastSide > 0)
      setMotors(outer, inner);
    else
      setMotors(inner, outer);

    previousError = error;     // geen D-sprong bij het verlaten
    straightLevel = 0.0f;
    slowActive = false;
    return;
  }


  // ----------------------------------------------------------
  // PID MET TIJD IN SECONDEN
  // ----------------------------------------------------------

  float dt = settings.cycleMs / 1000.0f;

  integral += error * dt;

  // Anti-windup
  integral = constrain(
    integral,
    -2000.0f,
    2000.0f
  );

  float derivative =
    (error - previousError) / dt;

  float correction =
      settings.kp * error
    + settings.ki * integral
    + settings.kd * derivative;

  previousError = error;


  // ----------------------------------------------------------
  // MOTORUITGANGEN
  //
  // Klassieke PID:
  // links  = basis + correctie
  // rechts = basis - correctie
  // ----------------------------------------------------------

  // Versie 3: DIFF verdeelt de correctie over buiten- en binnenwiel.
  // Het verschil tussen beide wielen blijft 2 x correctie, zoals
  // vroeger. DIFF 0.5: links = basis + c, rechts = basis - c (oud).
  // DIFF 0.2: buitenwiel + 0.4 c, binnenwiel - 1.6 c (remt in bochten).
  // Versie 4: FAST. Ligt de lijn in het midden (fout < 1000, dus
  // minder dan 1 sensor naast het midden), dan krijgt de basis-
  // snelheid extra PWM: volledig bij fout 0, niets bij fout 1000.
  // Opbouwen gaat geleidelijk (ongeveer 300 ms), zodat de robot
  // alleen op een echt recht stuk versnelt. Afbouwen gebeurt
  // meteen, zodra de lijn uit het midden gaat (begin van een bocht).
  float boostTarget = 0.0f;

  if (settings.fastBoost > 0)
  {
    float a = fabs(error);

    if (a < 1000.0f)
      boostTarget = settings.fastBoost * (1.0f - a / 1000.0f);
  }

  if (boostTarget < boostLevel)
    boostLevel = boostTarget;
  else
    boostLevel += (boostTarget - boostLevel) * (settings.cycleMs / 300.0f);

  int base = settings.baseSpeed + (int)boostLevel;

  // Versie 8: SLOW. straightLevel loopt op zoals FAST (ongeveer
  // 300 ms). Schuift de lijn na een lang recht stuk uit het midden,
  // dan begint een bocht: SLOW ms lang SPEED min FAST. Het sturen
  // gaat gewoon door. Veel zwart (kruispunt) telt niet als bocht.
  if (fabs(error) < 1000.0f)
  {
    straightLevel += (1.0f - straightLevel) * (settings.cycleMs / 300.0f);
  }
  else if (!many)
  {
    if (settings.slowMs > 0 && straightLevel >= STRAIGHT_MIN)
    {
      slowActive = true;
      slowSinceMs = millis();
      slowPwm = settings.fastBoost * straightLevel;
    }

    straightLevel = 0.0f;
  }

  if (slowActive)
  {
    if (millis() - slowSinceMs < settings.slowMs)
    {
      base = max(settings.baseSpeed - (int)slowPwm, 0);
      boostLevel = 0.0f;
      brakingNow = true;
    }
    else
    {
      slowActive = false;
    }
  }

  float outerPart = 2.0f * settings.diff * correction;
  float innerPart = 2.0f * (1.0f - settings.diff) * correction;

  int leftSpeed;
  int rightSpeed;

  if (correction >= 0)
  {
    leftSpeed = base + (int)outerPart;
    rightSpeed = base - (int)innerPart;
  }
  else
  {
    leftSpeed = base + (int)innerPart;
    rightSpeed = base - (int)outerPart;
  }


  // Versie 2: het binnenwiel mag tot -BACK achteruit
  // (BACK = 0: geen achteruitrijden, zoals de evaluatiecode).
  int backLimit = min(settings.backMax, settings.maxSpeed);

  leftSpeed = constrain(
    leftSpeed,
    -backLimit,
    settings.maxSpeed
  );

  rightSpeed = constrain(
    rightSpeed,
    -backLimit,
    settings.maxSpeed
  );

  setMotors(leftSpeed, rightSpeed);


  // ----------------------------------------------------------
  // DEBUG VIA USB
  //
  // Geen continue Bluetooth-debug om SoftwareSerial
  // niet te overbelasten.
  // ----------------------------------------------------------

  if (settings.debug &&
      millis() - lastDebugMs >= DEBUG_INTERVAL_MS)
  {
    lastDebugMs = millis();

    Serial.print(F("POS="));
    Serial.print(currentPosition);

    Serial.print(F(" ERR="));
    Serial.print(error);

    Serial.print(F(" COR="));
    Serial.print(correction);

    Serial.print(F(" L="));
    Serial.print(leftSpeed);

    Serial.print(F(" R="));
    Serial.println(rightSpeed);
  }
}


// ============================================================
// SETUP
// ============================================================

void setup()
{
  Serial.begin(115200);
  bluetooth.begin(9600);

  // Motoren
  pinMode(M1_IN4, OUTPUT);
  pinMode(M1_IN3, OUTPUT);

  pinMode(M2_IN2, OUTPUT);
  pinMode(M2_IN1, OUTPUT);

  // Start/stopknop
  pinMode(BUTTON_PIN, INPUT);

  // Witte LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // QTR infrarood-LEDs
  pinMode(QTR_LEDON, OUTPUT);
  digitalWrite(QTR_LEDON, HIGH);

  // Motoren veilig uit
  stopMotors();

  // Standaardwaarden
  setDefaultSettings();

  // Opgeslagen waarden laden indien geldig
  bool eepromOK = loadSettings();

  Serial.println();
  Serial.println(F("=============================="));
  Serial.println(F("LINEFOLLOWER - BLUETOOTH PID V2"));
  Serial.println(F("=============================="));

  if (eepromOK)
  {
    Serial.println(F("EEPROM INSTELLINGEN GELADEN"));
  }
  else
  {
    Serial.println(F("STANDAARDINSTELLINGEN ACTIEF"));
  }

  showSettings(Serial);

  Serial.println(F("Kalibratie start over 2 seconden."));

  delay(2000);

  // Sensoren kalibreren
  calibrateSensors();

  Serial.println();
  Serial.println(F("ROBOT KLAAR"));
  Serial.println(F("Druk op knop of stuur START / 1"));
  Serial.println(F("Gebruik SHOW voor instellingen"));

  bluetooth.println();
  bluetooth.println(F("LINEFOLLOWER V2 KLAAR"));
  bluetooth.println(F("SHOW = instellingen"));
  bluetooth.println(F("KP? = Kp opvragen"));
  bluetooth.println(F("1 = START"));
  bluetooth.println(F("0 = STOP"));

  lastCycleUs = micros();
}


// ============================================================
// LOOP
// ============================================================

void loop()
{
  // Fysieke start/stop
  checkButton();

  // USB-commando's
  readCommands(
    Serial,
    usbBuffer,
    usbLength
  );

  // Bluetooth-commando's
  readCommands(
    bluetooth,
    btBuffer,
    btLength
  );


  // ----------------------------------------------------------
  // VASTE CYCLUSTIJD
  // ----------------------------------------------------------

  unsigned long now = micros();

  unsigned long interval =
    (unsigned long)settings.cycleMs * 1000UL;

  if ((unsigned long)(now - lastCycleUs) >= interval)
  {
    lastCycleUs += interval;

    // Als de software te ver achterloopt,
    // geen meerdere oude cycli inhalen.
    if ((unsigned long)(now - lastCycleUs) >= interval)
    {
      lastCycleUs = now;
    }

    controlCycle();

    // Rondetijd versturen, hoogstens 1 teken per cyclus
    sendLapChar();
  }
}