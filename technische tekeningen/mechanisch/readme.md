# Mechanische tekeningen

## Constructie (bevestigd)
- 3D-geprint PLA-chassis (onderplaat)
- 2× N20-motor in N20-motorbeugels, D-as rubberwielen
- universeel kogelwiel als derde steunpunt
- Pololu QTR-8A op de smalle balk van de onderplaat
- elektronica op perfboard (5 × 7 cm), 2S 18650-houder

## Bestanden
| bestand | inhoud |
|---|---|
| [Onderplaat_Linefollower.stl](Onderplaat_Linefollower.stl) | printbestand van de onderplaat (GitHub toont een 3D-voorbeeld) |
| [Onderplaat_Linefollower.dwg](Onderplaat_Linefollower.dwg) | AutoCAD-tekening van de onderplaat |
| [Onderplaat_Linefollower2.dwf](Onderplaat_Linefollower2.dwf) | DWF-export (te openen met de [Autodesk Viewer](https://viewer.autodesk.com/)) |
| [onderplaat_maten.svg](onderplaat_maten.svg) | bovenaanzicht met buitenmaten, gegenereerd uit de STL |
| [onderplaat_bovenaanzicht.png](onderplaat_bovenaanzicht.png) | bovenaanzicht als afbeelding, gegenereerd uit de STL (donkerder = hoger) |
| [onderplaat_sensorafstand.png](onderplaat_sensorafstand.png) | schermafbeelding uit AutoCAD met de afstand sensor tot midden van de motoras |

![onderplaat met buitenmaten](onderplaat_maten.svg)

![afstand sensor tot motoras: 124 mm](onderplaat_sensorafstand.png)

Nog toe te voegen:
- het Inventor-model (`onderplaat final (1).ipt`) en de DXF, als die nog bestaan;
- een **PDF-tekening met volledige maatvoering** (gatposities, uitsparingen), te exporteren uit [Onderplaat_Linefollower.dwg](Onderplaat_Linefollower.dwg) in AutoCAD. De maattekening hierboven toont enkel de buitenmaten die uit de STL berekend kunnen worden.

## Afmetingen
| maat | waarde | bron |
|---|---|---|
| onderplaat buitenafmetingen | **78,0 × 164,5 mm**, hoogte 15,3 mm (incl. opstaande delen) | berekend uit de STL (eenheid mm verondersteld) |
| afstand sensor – ondergrond | doel ongeveer 3 mm (max. ongeveer 6 mm, QTR-8A-datasheet) | *te meten op de robot* |
| afstand sensorrij – wielas | **124 mm** (sensor tot midden van de motoras) | AutoCAD-tekening van de bouwer; grotere afstand: vroeger reageren, maar gevoeliger voor slingeren |
| spoorbreedte (wiel tot wiel) | *te meten* | draaicirkel; min. bochtstraal parcours 10 cm |
| wieldiameter | *te meten* | snelheid = rpm × π × d |
| totale breedte / hoogte met wielen | *te meten* | de chronobrug is 12 cm breed en 12 cm hoog (opdracht controleren); de onderplaat zelf is 7,8 cm breed |
| massa | **216 g** | gewogen door de bouwer |

Snelheidsschatting: met 1000 rpm onbelast en een wiel van bijvoorbeeld 30 mm is de theoretische topsnelheid 1000/60 × π × 0,030 ≈ 1,57 m/s (onbelast, bij 6 V). Vul de werkelijke wieldiameter in.
