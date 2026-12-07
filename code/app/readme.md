# Instellingen-app (draadloos via Bluetooth)

Een eigen app om de linefollower vanaf de computer te bedienen en in te stellen, zonder commando's te typen in PuTTY. Het is één HTML-bestand: [linefollower-app.html](linefollower-app.html). Er is niets te installeren. De app werkt in **Microsoft Edge** of **Google Chrome** (Web Serial API), niet in Firefox.

![voorbeeld](app-voorbeeld.png)

*Voorbeeld met de standaardwaarden van de modulaire versie (schermafbeelding van de app, niet tijdens een rit).*

## Wat de app kan
- **START / STOP** met grote knoppen. <kbd>Esc</kbd> is een noodstop.
- **Instellingen ophalen:** stuurt `show` en zet elke waarde in de tabel, kolom *op robot*.
- **Waarden aanpassen:** typ een nieuwe waarde (komma of punt mag). Het vak wordt geel tot de waarde verstuurd is. Druk op <kbd>Enter</kbd> of klik op *Gewijzigde waarden versturen*. De app controleert het bereik vóór het versturen.
- **Bewaren in EEPROM** (`save`), **Laden uit EEPROM** (`load`), **Kalibreren** en **Debug aan/uit**.
- **Handmatig rijden** (met de definitieve code, [evaluatiecode v2](../finaal/evaluatiecode%20v2/readme.md)): pijltjesknoppen of de pijltjestoetsen van het toetsenbord. Vooruit, achteruit, ter plaatse draaien, en bochten door 2 pijlen te combineren. Snelheid met een schuifregelaar. Loslaten = stoppen; valt de verbinding weg, dan stopt de robot zelf na 0,4 s.
- **Rondetijden** (met evaluatiecode v2): de robot meldt elke passage over het kruispunt. De app toont de tijd en snelheid per ronde, de beste ronde en het totaal van 3 rondes. Een ronde die niet bij de andere past, krijgt een waarschuwing (kruispunt gemist of te veel geteld). Instelbaar: de robot ziet het kruispunt 1 of 2 keer per ronde. De app is getest met nagemaakte berichten; op de robot is de herkenning van het kruispunt nog niet altijd betrouwbaar.
- **Communicatievenster:** alles wat de robot terugstuurt, met fouten in rood. Je kunt ook zelf commando's typen (bv. `SHOW`).
- **Werkt met alle versies:** de app herkent automatisch of de [evaluatiecode](../finaal/versie%20evaluatie/readme.md) (ook v2) of de [modulaire versie](../finaal/linefollower/readme.md) op de robot staat, en gebruikt dan de juiste commando's en parameters (`kp=3` of `KP=0.03`).
- De app stuurt de commando's één per één met 150 ms pauze, omdat SoftwareSerial op de Nano maar 64 bytes buffer heeft.

## Gebruik
1. **Koppel de HC-06 één keer in Windows:** *Instellingen → Bluetooth en apparaten → Apparaat toevoegen → Bluetooth*, kies de module (pincode meestal `1234`).
2. **Zoek de COM-poort:** *Bluetooth en apparaten → Apparaten → Meer Bluetooth-instellingen → tabblad COM-poorten*. Gebruik de poort met richting **Uitgaand** van de HC-06.
3. Zet de robot aan en open `linefollower-app.html` in Edge of Chrome (dubbelklikken, of slepen naar het browservenster).
4. Kies **9600 (Bluetooth HC-06)** en klik op **Verbinden**. Selecteer de COM-poort uit stap 2.
5. De app vraagt meteen de instellingen op. Pas waarden aan, test, en klik op **Bewaren in EEPROM** als ze goed zijn.

Via de USB-kabel werkt het ook: kies dan **115200** en de COM-poort van de *USB-SERIAL CH340*.

## Problemen
| probleem | oplossing |
|---|---|
| "Verbinden mislukt … open" | De COM-poort is al in gebruik. Sluit PuTTY of de seriële monitor van de Arduino IDE. |
| Verbonden, maar geen antwoord | Verkeerde snelheid (Bluetooth = 9600, USB = 115200), de robot staat uit, of je koos de *inkomende* Bluetooth-poort. Kies de *uitgaande*. |
| Rare tekens in het venster | Verkeerde snelheid. |
| Knop *Verbinden* is grijs | De browser ondersteunt geen Web Serial. Gebruik Edge of Chrome. |
| Waarde wordt rood | Buiten het toegelaten bereik (zie kolom *betekenis*). |

## Status
De app is getest in Edge: de pagina laadt, de antwoorden van de modulaire versie worden correct ingelezen en de invoer wordt gecontroleerd (met voorbeeldregels in hetzelfde formaat als de firmware). Daarna **getest op de robot via Bluetooth** (HC-06, COM4) met [evaluatiecode v2](../finaal/evaluatiecode%20v2/readme.md): verbinden, parameters aanpassen en uitlezen, en starten. De robot werd hiermee afgesteld (zie [parcours](../../parcours/readme.md)). Niet getest met de modulaire versie op de robot.
