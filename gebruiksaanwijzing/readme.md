# Gebruiksaanwijzing

### opladen / vervangen batterijen
Zet eerst de hoofdschakelaar uit. Haal de batterij voorzichtig uit de
batterijhouder en plaats hem in de oplader. Na het opladen plaats je de batterij
op dezelfde manier terug in de houder en kun je de hoofdschakelaar weer
aanzetten.

Trek voorzichtig aan de batterij en niet aan de kabels erboven. Als je te hard
trekt, kunnen die kabels meekomen of losraken.

### draadloze communicatie
#### verbinding maken
Koppel je gsm eerst via de Bluetooth-instellingen met de robot `LineViking`.
Open daarna de Bluetooth Terminal-app en maak verbinding met de gekoppelde
robot. Verzend de commando's uit de volgende sectie via de app en sluit elk
commando af met een carriage return (`CR`).

#### commando's
debug  
start  
stop  
set cycle [µs]  
set power [0..255]  
set diff [0..1]  
set kp [0..]  
set ki [0..]  
set kd [0..]  
set threshold [1..999]  
calibrate black  
calibrate white  

### kalibratie
Voor zwart zet je de sensoren boven een zwart oppervlak, bijvoorbeeld de lijn,
en stuur je via Bluetooth `calibrate black`.

Voor wit zet je de auto volledig naast de lijn, met de sensoren boven het
blanco papier, en stuur je `calibrate white`. De kalibratiewaarden worden
automatisch opgeslagen.

### settings
De robot rijdt stabiel met de volgende instellingen en sensorwaarden:

- cycle: 500 µs
- threshold: 500
- power: 115
- diff: 0.10
- kp: 4.00
- ki: 0.10
- kd: 0.00
- white (sensor 1 t/m 6): 3326, 3341, 3434, 3507, 3390, 3372
- black (sensor 1 t/m 6): 3923, 3922, 3813, 3909, 3909, 3894

### start/stop button
Als je vóór de auto staat, zit de start/stopknop bijna op de linker voorhoek,
van de batterijhouder. Druk één keer op de knop om de auto te starten. Druk er
nogmaals op om hem te stoppen; elke druk wisselt tussen starten en stoppen,
afhankelijk van de huidige toestand van de auto.
