#include <Arduino.h>
#include <BluetoothSerial.h>
#include <EEPROM.h>

#include "SerialCommand.h"
#include "EEPROMAnything.h"

const uint8_t ledPin = 13;
const uint8_t buttonPin = 15;
const uint32_t EEPROM_MAGIC = 0x43594331UL;

BluetoothSerial SerialBT;
SerialCommand sCmd(SerialBT);

struct param_t {
  unsigned long cycleTime;
  uint32_t magic;
} params;

bool debug = false;
bool run = false;
bool eepromReady = false;
volatile bool buttonInterruptFlag = false;
unsigned long previous = 0;
unsigned long calculationTime = 0;
unsigned long lastButtonTime = 0;
unsigned long lastDebugTime = 0;

void onSet();
void onHelp();
void onDebug();
void onStart();
void onStop();
void onUnknownCommand(char* command);
void handleButtonInterrupt();
void setRunState(bool state);
bool saveParams();

void setup() {
  SerialBT.begin("LineFollower-Basis");

  sCmd.addCommand("set", onSet);
  sCmd.addCommand("help", onHelp);
  sCmd.addCommand("debug", onDebug);
  sCmd.addCommand("start", onStart);
  sCmd.addCommand("stop", onStop);
  sCmd.setDefaultHandler(onUnknownCommand);

  eepromReady = EEPROM.begin(sizeof(params));
  if (eepromReady) {
    EEPROM_readAnything(0, params);
    if (params.magic != EEPROM_MAGIC ||
        params.cycleTime == 0 || params.cycleTime > 1000000UL) {
      params.cycleTime = 500000UL;
      params.magic = EEPROM_MAGIC;
      if (!saveParams()) {
        SerialBT.println("EEPROM initialization succeeded, but defaults could not be saved.");
      }
    }
  } else {
    params.cycleTime = 500000UL;
    params.magic = EEPROM_MAGIC;
    SerialBT.println("EEPROM initialization failed; settings will not persist.");
  }

  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  lastButtonTime = millis() - 200UL;
  attachInterrupt(digitalPinToInterrupt(buttonPin), handleButtonInterrupt, FALLING);

  SerialBT.println("ready");
  SerialBT.println("Bluetooth: LineFollower-Basis");
  SerialBT.println("Send 'help' for commands.");
}

void loop() {
  sCmd.readSerial();

  bool buttonPressed;
  noInterrupts();
  buttonPressed = buttonInterruptFlag;
  buttonInterruptFlag = false;
  interrupts();

  unsigned long now = millis();
  if (buttonPressed && now - lastButtonTime >= 200UL) {
    lastButtonTime = now;
    if (digitalRead(buttonPin) == LOW) {
      setRunState(!run);
    }
  }

  unsigned long current = micros();
  if (current - previous >= params.cycleTime) {
    previous = current;

    if (run) {
      digitalWrite(ledPin, !digitalRead(ledPin));
    } else {
      digitalWrite(ledPin, LOW);
    }
  }

  unsigned long difference = micros() - current;
  if (difference > calculationTime) calculationTime = difference;

  if (debug && now - lastDebugTime >= 1000UL) {
    lastDebugTime = now;
    SerialBT.print("cycle:");
    SerialBT.print(params.cycleTime);
    SerialBT.print(" us, run:");
    SerialBT.print(run ? "on" : "off");
    SerialBT.print(", calculation:");
    SerialBT.print(calculationTime);
    SerialBT.println(" us");
    calculationTime = 0;
  }
}

void handleButtonInterrupt() {
  buttonInterruptFlag = true;
}

void setRunState(bool state) {
  run = state;
  SerialBT.println(run ? "started" : "stopped");
}

bool saveParams() {
  if (!eepromReady) return false;
  params.magic = EEPROM_MAGIC;
  EEPROM_writeAnything(0, params);
  return EEPROM.commit();
}

void onUnknownCommand(char* command) {
  SerialBT.print("Unknown command: \"");
  SerialBT.print(command);
  SerialBT.println("\"");
  SerialBT.println("Commands: help, set cycle <microseconds>, debug on|off, start, stop");
}

void onHelp() {
  SerialBT.println("Commands:");
  SerialBT.println("set cycle <microseconds>");
  SerialBT.println("debug on|off");
  SerialBT.println("start");
  SerialBT.println("stop");
}

void onSet() {
  char* param = sCmd.next();
  char* value = sCmd.next();
  if (!param || !value) {
    SerialBT.println("Use: set cycle <microseconds>");
    return;
  }

  if (strcmp(param, "cycle") != 0) {
    SerialBT.println("Unknown parameter. Supported parameter: cycle.");
    return;
  }

  long cycleTime = atol(value);
  if (cycleTime <= 0 || cycleTime > 1000000L) {
    SerialBT.println("Cycle time must be between 1 and 1000000 microseconds.");
    return;
  }

  params.cycleTime = (unsigned long)cycleTime;
  if (saveParams()) {
    SerialBT.println("Cycle time saved to EEPROM.");
  } else {
    SerialBT.println("Cycle time changed, but could not be saved to EEPROM.");
  }
}

void onDebug() {
  char* state = sCmd.next();
  if (!state) {
    SerialBT.print("debug:");
    SerialBT.println(debug ? "on" : "off");
    SerialBT.print("cycle:");
    SerialBT.print(params.cycleTime);
    SerialBT.println(" us");
    return;
  }

  if (strcmp(state, "on") == 0) {
    debug = true;
    lastDebugTime = millis();
    SerialBT.println("debug on");
  } else if (strcmp(state, "off") == 0) {
    debug = false;
    SerialBT.println("debug off");
  } else {
    SerialBT.println("Use: debug on or debug off");
  }
}

void onStart() {
  setRunState(true);
}

void onStop() {
  setRunState(false);
}
