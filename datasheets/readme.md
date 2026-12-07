# Datasheets en componentinformatie

| Onderdeel | Datasheet / informatie | Belangrijk om op te letten |
|---|---|---|
| Gearmotor (2x) | [ASLONG JGA12-N20 gearmotor (PDF)](<./12MM Small Dc Gear Motor_PDF00.pdf>) | De eerste pagina vermeldt ASLONG en model JGA12-N20. Dit past bij de JGA12-N20-30 uit de materiaallijst. De PDF behandelt de modelreeks; let bij toerental en koppel op de juiste motoruitvoering. |
| 18650-batterijen (2x) | [LG 18650-batterij (PDF)](<./batterij.pdf>) | De materiaallijst noemt 3500 mAh en 10 A per cel. Houd de polariteit en de specificaties van de gebruikte cellen aan. |
| Batterijbeveiliging | [2S BMS voor twee 18650-cellen (PDF)](<./batterijbesherming.pdf>) | Dit is het beveiligingsbord voor de 2-cels batterijset. Volg de aansluitlabels en polariteit van de BMS. |
| Batterijhouder | [Dubbele 18650-batterijhouder (PDF)](<./batterijhouder.pdf>) | De houder is bedoeld voor twee 18650-cellen; plaats de cellen volgens de polariteitsmarkeringen. |
| Microcontroller | [ESP32-datasheet (PDF)](<./esp32_datasheet_en.pdf>) | Dit document beschrijft de ESP32-chip. De materiaallijst gebruikt een ESP32 WROOM DevKit V1; controleer voor de fysieke pinindeling ook de documentatie van het DevKit-bord. |
| Motorsturing | [TB6612FNG-motordriver (PDF)](<./TB6612FNG.pdf>) | De driver stuurt twee DC-motoren aan. Controleer de aansluitingen, voedingslimieten en STBY-pin. |
| Lijnsensoren | [Pololu QTR-8x-sensorarray (PDF)](<./QTR-8x.pdf>) | De materiaallijst gebruikt de analoge QTR-8A-versie. De array heeft acht sensorelementen; in dit project worden er zes gebruikt. |
| Spanningsregelaar | [OT253-B47 step-down converter (informatie)](<./OT253-B47>) | Ingang 4,5–24 V; de uitgang is instelbaar. De informatie vermeldt maximaal 3 A bij 5 V en 2,1 A continu. Stel de uitgangsspanning passend in. |
| Hoofdschakelaar | [Inbouw-wipschakelaar (informatie)](<./switch>) | De informatie vermeldt twee aansluitingen en een nominale waarde van 250 VAC / 3 A. Leid daar niet zonder controle een DC-belastbaarheid uit af. |
