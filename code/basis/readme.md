# basis programma

volgende zaken werken samen in dit template project  

* instelbare parameters mbv. SerialCommands 
  * cyclus tijd
  * debug on/off
  * start/stop
* parameters worden opgeslagen in eeprom geheugen
* start/stop kan ook geactiveerd worden mbv. een externe interrupt
* draadloze communicatie

Met behulp van de cyclus kan je bvb. een knipperende led programmeren.

## ESP32 gebruik

De sketch in `cyclus` gebruikt Bluetooth Classic (`BluetoothSerial`) met de
naam `LineFollower-Basis`. Verbind met die naam vanaf een laptop of smartphone
en sluit commando's af met een carriage return (`CR`).

- `set cycle <microseconden>` stelt de cyclustijd in en slaat die op in EEPROM.
- `debug on` en `debug off` schakelen periodieke statusinformatie in of uit.
- `start` en `stop` bedienen de cyclus via Bluetooth.
- Een drukknop tussen GPIO 15 en GND bedient start/stop via een interrupt.

EEPROM wordt in `setup()` geïnitialiseerd en wijzigingen worden met
`EEPROM.commit()` bewaard.
