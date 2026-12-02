#define MOISTURE1 A0
#define MOISTURE2 A1

#define VALVE1 6
#define VALVE2 7
#define MOTOR 5

int sensor1;
int sensor2;

int threshold = 500;

void setup()
{
  Serial.begin(9600);

  pinMode(MOISTURE1, INPUT);
  pinMode(MOISTURE2, INPUT);

  pinMode(VALVE1, OUTPUT);
  pinMode(VALVE2, OUTPUT);
  pinMode(MOTOR, OUTPUT);

  // All active-LOW relays OFF initially
  digitalWrite(VALVE1, HIGH);
  digitalWrite(VALVE2, HIGH);
  digitalWrite(MOTOR, LOW);

  Serial.println("AUTOMATIC AQUFER RECHARGE SYSTEM");
}

void loop()
{
  sensor1 = analogRead(MOISTURE1);
  sensor2 = analogRead(MOISTURE2);

  Serial.print("Sensor 1: ");
  Serial.println(sensor1);

  Serial.print("Sensor 2: ");
  Serial.println(sensor2);

  // Control Valve 1
  if (sensor1 > threshold)
  {
    digitalWrite(VALVE1, LOW);
    Serial.println("SOIL 1 DRY - VALVE 1 OPEN");
  }
  else
  {
    digitalWrite(VALVE1, HIGH);
    Serial.println("SOIL 1 WET - VALVE 1 CLOSED");
  }

  // Control Valve 2
  if (sensor2 > threshold)
  {
    digitalWrite(VALVE2, LOW);
    Serial.println("SOIL 2 DRY - VALVE 2 OPEN");
  }
  else
  {
    digitalWrite(VALVE2, HIGH);
    Serial.println("SOIL 2 WET - VALVE 2 CLOSED");
  }

  // Control Water Pump
  if ((sensor1 > threshold) || (sensor2 > threshold))
  {
    digitalWrite(MOTOR, LOW);
    Serial.println("PUMP ON - WATER SUPPLYING");
  }
  else
  {
    digitalWrite(MOTOR, HIGH);
    Serial.println("PUMP OFF - BOTH SOILS WET");
  }

  Serial.println("--------------------------");

  delay(1000);
}

