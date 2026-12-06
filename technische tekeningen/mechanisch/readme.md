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
| [onderplaat_maattekening.pdf](onderplaat_maattekening.pdf) / [.svg](onderplaat_maattekening.svg) / [.png](onderplaat_maattekening.png) | **volledige maattekening** (boven-, zij- en 3D-aanzicht, gaten, sleuven, hoogtes), maten berekend uit de STL |
| [onderplaat_bovenaanzicht.pdf](onderplaat_bovenaanzicht.pdf) | AutoCAD-tekening, bovenaanzicht met hoofdmaten |
| [onderplaat_3D.pdf](onderplaat_3D.pdf) | AutoCAD-tekening, 3D-aanzicht met hoofdmaten en plaatdikte |
| [onderplaat_maten.svg](onderplaat_maten.svg) | bovenaanzicht met buitenmaten, gegenereerd uit de STL |
| [onderplaat_bovenaanzicht.png](onderplaat_bovenaanzicht.png) | bovenaanzicht als afbeelding, gegenereerd uit de STL (donkerder = hoger) |
| [onderplaat_sensorafstand.png](onderplaat_sensorafstand.png) | schermafbeelding uit AutoCAD met de afstand sensor tot midden van de motoras |

![maattekening van de onderplaat](onderplaat_maattekening.png)

![afstand sensor tot motoras: 124 mm](onderplaat_sensorafstand.png)

Nog toe te voegen:
- het Inventor-model (`onderplaat final (1).ipt`) en de DXF, als die nog bestaan.

## Afmetingen
| maat | waarde | bron |
|---|---|---|
| onderplaat buitenafmetingen | **78,0 × 164,5 mm**, hoogte 15,3 mm (incl. opstaande delen) | berekend uit de STL, komt overeen met de AutoCAD-tekening |
| dikte onderplaat | **2,3 mm** | onderplaat_3D.pdf en STL |
| steunen voor de perfboard | 4 stuks, hart op hart **46 × 66 mm** | berekend uit de STL |
| gaten rond de motoras | 4 × Ø2,5 mm, hart op hart **45 × 16,5 mm** | berekend uit de STL |
| afstand sensor – ondergrond | **3 mm** | opgegeven door de bouwer; max. ongeveer 6 mm volgens de QTR-8A-datasheet |
| afstand sensorrij – wielas | **124 mm** (sensor tot midden van de motoras) | AutoCAD-tekening van de bouwer; grotere afstand: vroeger reageren, maar gevoeliger voor slingeren |
| spoorbreedte (midden wiel tot midden wiel) | **88,6 mm** | berekend: 78 + 2 × 2 + 6,6 |
| wieldiameter | **28,6 mm** (breedte 6,6 mm + naaf 2,0 mm) | tekening van de verkoper, zie [rubberwiel](../../datasheets/rubberwiel.md) |
| totale breedte met wielen | **95,2 mm** | berekend: 78 + 2 × 2 + 2 × 6,6 (speling en wielbreedte aan elke kant) |
| totale hoogte | **48 mm** | opgegeven door de bouwer; de chronobrug is 12 cm breed en 12 cm hoog (opdracht controleren) |
| massa | **216 g** | gewogen door de bouwer |

Snelheidsschatting: met 1000 rpm onbelast en een wiel van 28,6 mm is de theoretische topsnelheid 1000/60 × π × 0,0286 ≈ 1,50 m/s (onbelast, bij 6 V). De gemeten gemiddelde snelheid van 0,75 m/s komt overeen met ongeveer 500 rpm aan de wielen, de helft daarvan (zonder slip).
