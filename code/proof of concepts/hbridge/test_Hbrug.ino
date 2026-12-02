// TB6612FNG-pinnen
const int motorA_in1 = 22; // AIN1
const int motorA_in2 = 21; // AIN2
const int motorB_in1 = 18; // BIN1
const int motorB_in2 = 17; // BIN2
const int motorA_pwm = 23;  // PWMA
const int motorB_pwm = 19;  // PWMB
const int standbyPin = 16;  // STBY

const int pwmFrequency = 5000;
const int pwmResolution = 8;
const int pwmChannelA = 0;
const int pwmChannelB = 1;

void setup() {
  // Stel de pinnen in als output
  pinMode(motorA_in1, OUTPUT);
  pinMode(motorA_in2, OUTPUT);
  pinMode(motorB_in1, OUTPUT);
  pinMode(motorB_in2, OUTPUT);
  pinMode(motorA_pwm, OUTPUT);
  pinMode(motorB_pwm, OUTPUT);
  pinMode(standbyPin, OUTPUT);

  ledcAttachChannel(motorA_pwm, pwmFrequency, pwmResolution, pwmChannelA);
  ledcAttachChannel(motorB_pwm, pwmFrequency, pwmResolution, pwmChannelB);

  digitalWrite(standbyPin, HIGH); // H-brug inschakelen
  Serial.begin(115200);

  Serial.println("TB6612FNG test gestart");
}

void loop() {
  // Voorbeeld: motor A vooruit en motor B achteruit met PWM
  driveMotorA(255);  // Volle snelheid vooruit
  driveMotorB(-128); // Halve snelheid achteruit
  Serial.println("Eerste stap");

  delay(2000); // Draai 2 seconden

  // Stop alle motoren
  stopMotors();
  Serial.println("Twee stap");
  delay(1000); // Wacht 1 seconde
 

  // Voorbeeld: motor A achteruit en motor B vooruit met PWM
  driveMotorA(-128); // Halve snelheid achteruit
  driveMotorB(255); // Volle snelheid vooruit
  Serial.println("Derde stap");

  delay(2000); // Draai 2 seconden

  // Stop alle motoren
  stopMotors();
  Serial.println("Vierde stap");
  delay(1000); // Wacht 1 seconde
  
}

// Functie om motor A aan te sturen
void driveMotorA(int speed) {
  if (speed > 0) {
    digitalWrite(motorA_in1, HIGH);
    digitalWrite(motorA_in2, LOW);
    ledcWrite(motorA_pwm, speed);
  } else if (speed < 0) {
    digitalWrite(motorA_in1, LOW);
    digitalWrite(motorA_in2, HIGH);
    ledcWrite(motorA_pwm, -speed);
  } else {
    stopMotorA();
  }
}

// Functie om motor B aan te sturen
void driveMotorB(int speed) {
  if (speed > 0) {
    digitalWrite(motorB_in1, HIGH);
    digitalWrite(motorB_in2, LOW);
    ledcWrite(motorB_pwm, speed);
  } else if (speed < 0) {
    digitalWrite(motorB_in1, LOW);
    digitalWrite(motorB_in2, HIGH);
    ledcWrite(motorB_pwm, -speed);
  } else {
    stopMotorB();
  }
}

// Functie om motor A te stoppen
void stopMotorA() {
  digitalWrite(motorA_in1, LOW);
  digitalWrite(motorA_in2, LOW);
  ledcWrite(motorA_pwm, 0);
}

// Functie om motor B te stoppen
void stopMotorB() {
  digitalWrite(motorB_in1, LOW);
  digitalWrite(motorB_in2, LOW);
  ledcWrite(motorB_pwm, 0);
}

// Functie om alle motoren te stoppen
void stopMotors() {
  stopMotorA();
  stopMotorB();
}
//
