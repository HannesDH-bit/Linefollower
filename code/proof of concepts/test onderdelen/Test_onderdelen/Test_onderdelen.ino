#include <SoftwareSerial.h>
#include <EEPROM.h>

SoftwareSerial bluetooth(7, 8); // RX, TX

// ==========================================================
// PINNEN
// ==========================================================

const byte M1_IN4 = 2;
const byte M1_IN3 = 3;

const byte M2_IN2 = 5;
const byte M2_IN1 = 6;

const byte BUTTON_PIN = 10;
const byte LED_PIN = 12;
const byte QTR_LEDON = 13;

const byte sensorPins[8] = {
  A0, A1, A2, A3, A4, A5, A6, A7
};


// ==========================================================
// INSTELBARE PARAMETERS
// ==========================================================

// Deze kun je via Bluetooth aanpassen
int leftBaseSpeed  = 125;
int rightBaseSpeed = 115;
int maxSpeed       = 180;

float Kp = 70.0;

// Sensorgrens uit jouw metingen
int blackThreshold = 150;


// ==========================================================
// STATUS
// ==========================================================

bool running = false;

int sensorValue[8];

String btCommand = "";


// ==========================================================
// MOTOREN
// ==========================================================

void stopMotors()
{
  digitalWrite(M1_IN4, LOW);
  digitalWrite(M1_IN3, LOW);

  digitalWrite(M2_IN2, LOW);
  digitalWrite(M2_IN1, LOW);
}


void setLeftMotor(int speedMotor)
{
  speedMotor = constrain(speedMotor, 0, 255);

  if (speedMotor > 0)
  {
    // Voorwaartse richting zoals we nu vastgesteld hebben
    digitalWrite(M1_IN4, HIGH);
    analogWrite(M1_IN3, 255 - speedMotor);
  }
  else
  {
    digitalWrite(M1_IN4, LOW);
    digitalWrite(M1_IN3, LOW);
  }
}


void setRightMotor(int speedMotor)
{
  speedMotor = constrain(speedMotor, 0, 255);

  if (speedMotor > 0)
  {
    analogWrite(M2_IN2, speedMotor);
    digitalWrite(M2_IN1, LOW);
  }
  else
  {
    digitalWrite(M2_IN2, LOW);
    digitalWrite(M2_IN1, LOW);
  }
}


// ==========================================================
// SENSOREN
// ==========================================================

void readSensors()
{
  for (int i = 0; i < 8; i++)
  {
    sensorValue[i] = analogRead(sensorPins[i]);
  }
}


bool getLinePosition(float &position)
{
  long weightedSum = 0;
  long totalWeight = 0;

  bool blackSeen = false;

  readSensors();

  for (int i = 0; i < 8; i++)
  {
    int value = sensorValue[i];

    if (value >= blackThreshold)
    {
      blackSeen = true;

      int weight = value - 30;

      if (weight < 0)
      {
        weight = 0;
      }

      weightedSum +=
        (long)weight * (i * 1000L);

      totalWeight += weight;
    }
  }

  if (!blackSeen || totalWeight == 0)
  {
    return false;
  }

  position =
    (float)weightedSum /
    (float)totalWeight;

  return true;
}


// ==========================================================
// KNOP
// ==========================================================

bool buttonPressed()
{
  static bool lastReading = LOW;
  static bool stableState = LOW;
  static unsigned long lastChange = 0;

  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading)
  {
    lastChange = millis();
    lastReading = reading;
  }

  if ((millis() - lastChange) > 40)
  {
    if (reading != stableState)
    {
      stableState = reading;

      if (stableState == HIGH)
      {
        return true;
      }
    }
  }

  return false;
}


// ==========================================================
// INSTELLINGEN TONEN
// ==========================================================

void printSettings()
{
  bluetooth.println();
  bluetooth.println("=== INSTELLINGEN ===");

  bluetooth.print("L=");
  bluetooth.println(leftBaseSpeed);

  bluetooth.print("R=");
  bluetooth.println(rightBaseSpeed);

  bluetooth.print("MAX=");
  bluetooth.println(maxSpeed);

  bluetooth.print("KP=");
  bluetooth.println(Kp);

  bluetooth.print("TH=");
  bluetooth.println(blackThreshold);

  bluetooth.println("====================");
}


// ==========================================================
// BLUETOOTH COMMANDO VERWERKEN
// ==========================================================

void processBluetoothCommand(String command)
{
  command.trim();

  // START
  if (command == "START" || command == "1")
  {
    running = true;

    bluetooth.println("START");
    Serial.println("START via Bluetooth");

    return;
  }

  // STOP
  if (command == "STOP" || command == "0")
  {
    running = false;

    stopMotors();

    bluetooth.println("STOP");
    Serial.println("STOP via Bluetooth");

    return;
  }

  // INSTELLINGEN TONEN
  if (command == "SHOW")
  {
    printSettings();
    return;
  }


  // ========================================================
  // LINKER SNELHEID
  // voorbeeld: L=125
  // ========================================================

  if (command.startsWith("L="))
  {
    int value = command.substring(2).toInt();

    value = constrain(value, 0, 255);

    leftBaseSpeed = value;

    bluetooth.print("L=");
    bluetooth.println(leftBaseSpeed);

    return;
  }


  // ========================================================
  // RECHTER SNELHEID
  // voorbeeld: R=115
  // ========================================================

  if (command.startsWith("R="))
  {
    int value = command.substring(2).toInt();

    value = constrain(value, 0, 255);

    rightBaseSpeed = value;

    bluetooth.print("R=");
    bluetooth.println(rightBaseSpeed);

    return;
  }


  // ========================================================
  // MAX SNELHEID
  // voorbeeld: MAX=180
  // ========================================================

  if (command.startsWith("MAX="))
  {
    int value = command.substring(4).toInt();

    value = constrain(value, 0, 255);

    maxSpeed = value;

    bluetooth.print("MAX=");
    bluetooth.println(maxSpeed);

    return;
  }


  // ========================================================
  // KP
  // voorbeeld: KP=70
  // ========================================================

  if (command.startsWith("KP="))
  {
    float value = command.substring(3).toFloat();

    if (value >= 0)
    {
      Kp = value;
    }

    bluetooth.print("KP=");
    bluetooth.println(Kp);

    return;
  }


  // ========================================================
  // ZWARTGRENS
  // voorbeeld: TH=150
  // ========================================================

  if (command.startsWith("TH="))
  {
    int value = command.substring(3).toInt();

    value = constrain(value, 0, 1023);

    blackThreshold = value;

    bluetooth.print("TH=");
    bluetooth.println(blackThreshold);

    return;
  }


  // ========================================================
  // OPSLAAN IN EEPROM
  // ========================================================

  if (command == "SAVE")
  {
    EEPROM.put(0, leftBaseSpeed);
    EEPROM.put(10, rightBaseSpeed);
    EEPROM.put(20, maxSpeed);
    EEPROM.put(30, Kp);
    EEPROM.put(40, blackThreshold);

    bluetooth.println("INSTELLINGEN OPGESLAGEN");

    return;
  }


  bluetooth.print("ONBEKEND COMMANDO: ");
  bluetooth.println(command);
}


// ==========================================================
// BLUETOOTH INLEZEN
// ==========================================================

void checkBluetooth()
{
  while (bluetooth.available())
  {
    char c = bluetooth.read();

    // Enter / nieuwe regel = commando klaar
    if (c == '\n' || c == '\r')
    {
      if (btCommand.length() > 0)
      {
        processBluetoothCommand(btCommand);
        btCommand = "";
      }
    }
    else
    {
      btCommand += c;

      // Beveiliging tegen te lange tekst
      if (btCommand.length() > 30)
      {
        btCommand = "";
      }
    }
  }
}


// ==========================================================
// EEPROM INLADEN
// ==========================================================

void loadSettings()
{
  int tempInt;
  float tempFloat;

  EEPROM.get(0, tempInt);

  if (tempInt >= 0 && tempInt <= 255)
  {
    leftBaseSpeed = tempInt;
  }

  EEPROM.get(10, tempInt);

  if (tempInt >= 0 && tempInt <= 255)
  {
    rightBaseSpeed = tempInt;
  }

  EEPROM.get(20, tempInt);

  if (tempInt >= 0 && tempInt <= 255)
  {
    maxSpeed = tempInt;
  }

  EEPROM.get(30, tempFloat);

  if (tempFloat >= 0 && tempFloat < 1000)
  {
    Kp = tempFloat;
  }

  EEPROM.get(40, tempInt);

  if (tempInt >= 0 && tempInt <= 1023)
  {
    blackThreshold = tempInt;
  }
}


// ==========================================================
// SETUP
// ==========================================================

void setup()
{
  Serial.begin(115200);

  bluetooth.begin(9600);

  pinMode(M1_IN4, OUTPUT);
  pinMode(M1_IN3, OUTPUT);

  pinMode(M2_IN2, OUTPUT);
  pinMode(M2_IN1, OUTPUT);

  pinMode(BUTTON_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);

  pinMode(QTR_LEDON, OUTPUT);
  digitalWrite(QTR_LEDON, HIGH);

  stopMotors();

  loadSettings();

  Serial.println("LINEFOLLOWER KLAAR");

  bluetooth.println();
  bluetooth.println("LINEFOLLOWER KLAAR");
  bluetooth.println("Commando's:");
  bluetooth.println("START");
  bluetooth.println("STOP");
  bluetooth.println("L=125");
  bluetooth.println("R=115");
  bluetooth.println("MAX=180");
  bluetooth.println("KP=70");
  bluetooth.println("TH=150");
  bluetooth.println("SHOW");
  bluetooth.println("SAVE");

  printSettings();
}


// ==========================================================
// LOOP
// ==========================================================

void loop()
{
  checkBluetooth();


  // Start/Stop knop
  if (buttonPressed())
  {
    running = !running;

    if (!running)
    {
      stopMotors();
    }
  }


  if (!running)
  {
    stopMotors();
    return;
  }


  float position;

  if (!getLinePosition(position))
  {
    stopMotors();

    running = false;

    bluetooth.println("LIJN VERLOREN -> STOP");

    return;
  }


  // ========================================================
  // P-REGELING
  // ========================================================

  float error =
    (position - 3500.0) /
    3500.0;

  int correction =
    (int)(Kp * error);


  int leftSpeed =
    leftBaseSpeed + correction;

  int rightSpeed =
    rightBaseSpeed - correction;


  leftSpeed =
    constrain(
      leftSpeed,
      0,
      maxSpeed
    );

  rightSpeed =
    constrain(
      rightSpeed,
      0,
      maxSpeed
    );


  setLeftMotor(leftSpeed);
  setRightMotor(rightSpeed);

  delay(5);
}

