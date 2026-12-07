# Draadloze communicatie en EEPROM proof of concept

Deze proof of concept gebruikt de Bluetooth Classic-radio en EEPROM-opslag die in
een geschikte ESP32 aanwezig zijn. Er zijn geen extra communicatie- of
EEPROM-componenten nodig.

## Configuratie

Open `poc_communicati.ino` als Arduino-sketch en selecteer een ESP32-bord dat
`BluetoothSerial` ondersteunt. De benodigde `EEPROMAnything.h` en
`SerialCommand.h/.cpp` staan naast de sketch. Koppel vanaf een laptop of
smartphone met het Bluetooth-apparaat `LineViking`.

## Gebruik

Stuur commando's via Bluetooth en sluit ze af met een carriage return (`CR`):

- `help` toont de beschikbare commando's.
- `debug` toont de actuele parameters die uit EEPROM zijn geladen.
- `set <parameter> <waarde>` wijzigt een parameter en slaat die direct op in
  EEPROM. Ondersteunde parameters zijn `cycle`, `power`, `threshold`, `diff`,
  `kp`, `ki` en `kd`.

Na een herstart kun je met `debug` controleren of de ingestelde waarden bewaard
zijn gebleven.

