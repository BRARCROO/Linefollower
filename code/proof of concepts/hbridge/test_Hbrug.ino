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
const int buttonPin = 15;

enum CycleState {
  START_FIRST,
  WAIT_FIRST,
  WAIT_AFTER_FIRST_STOP,
  START_SECOND,
  WAIT_SECOND,
  WAIT_AFTER_SECOND_STOP
};

CycleState cycleState = START_FIRST;
bool cycleRunning = false;
bool buttonLastReading = HIGH;
bool buttonState = HIGH;
unsigned long buttonDebounceTime = 0;
unsigned long stepStartedAt = 0;
const unsigned long buttonDebounceDelay = 50;

void setup() {
  // Stel de pinnen in als output
  pinMode(motorA_in1, OUTPUT);
  pinMode(motorA_in2, OUTPUT);
  pinMode(motorB_in1, OUTPUT);
  pinMode(motorB_in2, OUTPUT);
  pinMode(motorA_pwm, OUTPUT);
  pinMode(motorB_pwm, OUTPUT);
  pinMode(standbyPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  ledcAttachChannel(motorA_pwm, pwmFrequency, pwmResolution, pwmChannelA);
  ledcAttachChannel(motorB_pwm, pwmFrequency, pwmResolution, pwmChannelB);

  digitalWrite(standbyPin, HIGH); // H-brug inschakelen
  stopMotors();
  Serial.begin(115200);

  Serial.println("TB6612FNG test klaar. Druk op de knop om te starten.");
}

void loop() {
  bool buttonReading = digitalRead(buttonPin);
  if (buttonReading != buttonLastReading) {
    buttonDebounceTime = millis();
    buttonLastReading = buttonReading;
  }
  if (millis() - buttonDebounceTime >= buttonDebounceDelay &&
      buttonReading != buttonState) {
    buttonState = buttonReading;
    if (buttonState == LOW) {
      cycleRunning = !cycleRunning;
      if (cycleRunning) {
        cycleState = START_FIRST;
        Serial.println("Cyclus gestart");
      } else {
        stopMotors();
        Serial.println("Cyclus gestopt");
      }
    }
  }

  if (!cycleRunning) return;

  unsigned long now = millis();
  switch (cycleState) {
    case START_FIRST:
      driveMotorA(255);
      driveMotorB(-128);
      Serial.println("Eerste stap");
      stepStartedAt = now;
      cycleState = WAIT_FIRST;
      break;

    case WAIT_FIRST:
      if (now - stepStartedAt >= 2000) {
        stopMotors();
        Serial.println("Tweede stap");
        stepStartedAt = now;
        cycleState = WAIT_AFTER_FIRST_STOP;
      }
      break;

    case WAIT_AFTER_FIRST_STOP:
      if (now - stepStartedAt >= 1000) cycleState = START_SECOND;
      break;

    case START_SECOND:
      driveMotorA(-128);
      driveMotorB(255);
      Serial.println("Derde stap");
      stepStartedAt = now;
      cycleState = WAIT_SECOND;
      break;

    case WAIT_SECOND:
      if (now - stepStartedAt >= 2000) {
        stopMotors();
        Serial.println("Vierde stap");
        stepStartedAt = now;
        cycleState = WAIT_AFTER_SECOND_STOP;
      }
      break;

    case WAIT_AFTER_SECOND_STOP:
      if (now - stepStartedAt >= 1000) cycleState = START_FIRST;
      break;
  }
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
