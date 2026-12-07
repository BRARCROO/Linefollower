#include <Arduino.h>
#include <BluetoothSerial.h>
#include <EEPROM.h>
#include <stdlib.h>
#include <string.h>

#include "EEPROMAnything.h"
#include "SerialCommand.h"

#define SENSOR_COUNT 6
#define EEPROM_MAGIC 0x4C463032UL
#define EEPROM_SIZE sizeof(param_t)

BluetoothSerial SerialBT;
SerialCommand sCmd(SerialBT);
bool eepromReady = false;

struct param_t {
  uint32_t magic;
  unsigned long cycleTime;
  int white[SENSOR_COUNT], black[SENSOR_COUNT], threshold, power;
  float diff, kp, ki, kd;
} params;

struct legacy_param_t {
  unsigned long cycleTime;
  int black, white[8], power, maxWhite;
  float diff, kp, ki, kd;
};

bool saveParams() {
  if (!eepromReady) return false;
  params.magic = EEPROM_MAGIC;
  EEPROM_writeAnything(0, params);
  return EEPROM.commit();
}

void setDefaultParams() {
  memset(&params, 0, sizeof(params));
  params.magic = EEPROM_MAGIC;
  params.cycleTime = 1000;
  params.threshold = 500;
  params.power = 100;
  params.kp = 1.0f;
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    params.white[i] = 4095;
    params.black[i] = 0;
  }
}

void loadParams() {
  if (!eepromReady) {
    setDefaultParams();
    return;
  }

  EEPROM_readAnything(0, params);

  if (params.magic == EEPROM_MAGIC &&
      params.cycleTime > 0 && params.cycleTime <= 1000000UL &&
      params.threshold >= 1 && params.threshold < 1000 &&
      params.power >= 0 && params.power <= 255) {
    return;
  }

  legacy_param_t legacy;
  EEPROM_readAnything(0, legacy);

  setDefaultParams();
  if (legacy.cycleTime > 0 && legacy.cycleTime <= 1000000UL &&
      legacy.power >= 0 && legacy.power <= 255) {
    params.cycleTime = legacy.cycleTime;
    params.power = legacy.power;
    params.diff = legacy.diff;
    params.kp = legacy.kp;
    params.ki = legacy.ki;
    params.kd = legacy.kd;
  }
  if (!saveParams()) {
    SerialBT.println("Could not save default parameters to EEPROM.");
  }
}

void onHelp() {
  SerialBT.println();
  SerialBT.println("Commands (send with carriage return):");
  SerialBT.println("help");
  SerialBT.println("debug");
  SerialBT.println("set cycle <1-1000000>");
  SerialBT.println("set power <0-255>");
  SerialBT.println("set threshold <1-999>");
  SerialBT.println("set diff <value>");
  SerialBT.println("set kp <value>");
  SerialBT.println("set ki <value>");
  SerialBT.println("set kd <value>");
}

void onDebug() {
  SerialBT.println();
  SerialBT.print("cycle:"); SerialBT.println(params.cycleTime);
  SerialBT.print("threshold:"); SerialBT.println(params.threshold);
  SerialBT.print("white:");
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    SerialBT.print(params.white[i]); SerialBT.print(' ');
  }
  SerialBT.println();
  SerialBT.print("black:");
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    SerialBT.print(params.black[i]); SerialBT.print(' ');
  }
  SerialBT.println();
  SerialBT.print("power:"); SerialBT.println(params.power);
  SerialBT.print("diff:"); SerialBT.println(params.diff, 2);
  SerialBT.print("kp:"); SerialBT.println(params.kp, 2);
  float cycleSec = params.cycleTime * 1e-6f;
  SerialBT.print("ki:"); SerialBT.println(params.ki / cycleSec, 2);
  SerialBT.print("kd:"); SerialBT.println(params.kd * cycleSec, 2);
}

void onSet() {
  char* param = sCmd.next();
  char* value = sCmd.next();
  if (!param || !value) {
    SerialBT.println("Use: set <parameter> <value>");
    return;
  }

  if (strcmp(param, "cycle") == 0) {
    long newCycle = atol(value);
    if (newCycle <= 0 || newCycle > 1000000L) {
      SerialBT.println("Cycle must be between 1 and 1000000.");
      return;
    }
    float ratio = (float)newCycle / params.cycleTime;
    params.ki *= ratio;
    params.kd /= ratio;
    params.cycleTime = newCycle;
  } else if (strcmp(param, "power") == 0) {
    params.power = constrain(atoi(value), 0, 255);
  } else if (strcmp(param, "threshold") == 0) {
    int threshold = atoi(value);
    if (threshold < 1 || threshold >= 1000) {
      SerialBT.println("Threshold must be between 1 and 999.");
      return;
    }
    params.threshold = threshold;
  } else if (strcmp(param, "diff") == 0) {
    params.diff = atof(value);
  } else if (strcmp(param, "kp") == 0) {
    params.kp = atof(value);
  } else if (strcmp(param, "ki") == 0) {
    params.ki = atof(value) * (params.cycleTime * 1e-6f);
  } else if (strcmp(param, "kd") == 0) {
    params.kd = atof(value) / (params.cycleTime * 1e-6f);
  } else {
    SerialBT.print("Unknown parameter: ");
    SerialBT.println(param);
    return;
  }

  if (saveParams()) {
    SerialBT.println("Parameter saved to EEPROM.");
  } else {
    SerialBT.println("Parameter changed, but could not be saved to EEPROM.");
  }
}

void onUnknownCommand(char* command) {
  SerialBT.print("Unknown command: ");
  SerialBT.println(command);
  SerialBT.println("Send 'help' for available commands.");
}

void setup() {
  SerialBT.begin("LineViking");

  sCmd.addCommand("help", onHelp);
  sCmd.addCommand("debug", onDebug);
  sCmd.addCommand("set", onSet);
  sCmd.setDefaultHandler(onUnknownCommand);

  eepromReady = EEPROM.begin(EEPROM_SIZE);
  if (!eepromReady) {
    setDefaultParams();
    SerialBT.println("EEPROM initialization failed; settings will not persist.");
  } else {
    loadParams();
  }
  SerialBT.println("EEPROM and Bluetooth communication ready.");
}

void loop() {
  sCmd.readSerial();
}