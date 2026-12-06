# LineFollower

Autonome linefollower voor het syntheseproject Elektromechanica – automatisering (HOGENT). De robot volgt een zwarte lijn (15 mm) op een witte ondergrond met 8 reflectiesensoren en een PID-regeling. Instellingen worden draadloos aangepast via Bluetooth en in EEPROM bewaard.

![aansluitschema](technische%20tekeningen/elektronisch/aansluitschema_planB.png)

## specifications

microcontroller: Arduino Nano V3.0 kloon (ATmega328P, 5 V, 16 MHz, CH340)

motors: 2 × N20-BT21 geborstelde DC-gearmotor, 6 V, 1000 rpm

h-bridge: DRV8833 dual H-brug (2,7–10,8 V, 1,5 A per kanaal)

sensors: Pololu QTR-8A (#960), 8 analoge reflectiesensoren, pitch 9,525 mm

batteries: 2 × DMEGC INR18650-25P in serie (2S, 7,2 V nominaal, 2500 mAh), motoren via DSN-MINI-360 step-down op 6,0 V

wireless communication: HC-06 Bluetooth Classic (SPP), 9600 baud

distance sensor - motors: 124 mm (sensor tot midden van de motoras)

weight: 216 g

speed: **0,75 m/s** gemiddeld (3 toeren van 4144 mm in 16,58 s, stopwatch, testbaan thuis, 2026-12-06, evaluatiecode v2). Bij de evaluatie was dat 0,152 m/s met de vorige code.

## inhoud

| map | inhoud |
|---|---|
| [bill of materials](bill%20of%20materials/readme.md) | onderdelen en kostprijs |
| [code/proof of concepts](code/proof%20of%20concepts/readme.md) | [H-brug](code/proof%20of%20concepts/hbridge/readme.md), [sensoren](code/proof%20of%20concepts/sensor/readme.md), [interrupt](code/proof%20of%20concepts/interrupt/readme.md), [draadloos](code/proof%20of%20concepts/wireless%20communication/readme.md) |
| [code/basis](code/basis/readme.md) | basisprogramma (template: cyclus, debug, start/stop, EEPROM, Bluetooth) |
| [code/finaal](code/finaal/readme.md) | finale firmware |
| [code/app](code/app/readme.md) | eigen instellingen-app (Edge/Chrome, draadloos via de HC-06): start/stop, parameters aanpassen, EEPROM |
| [datasheets](datasheets/readme.md) | datasheets en specificaties |
| [gebruiksaanwijzing](gebruiksaanwijzing/readme.md) | batterij, voeding, Bluetooth, commando's, kalibratie, afregelen |
| [instructable](instructable/readme.md) | stappenplan om de robot na te bouwen |
| [parcours](parcours/readme.md) | parcours en meetresultaten |
| [technische tekeningen](technische%20tekeningen/elektronisch/readme.md) | elektronisch schema en [mechanische tekeningen](technische%20tekeningen/mechanisch/readme.md) |

## status

| onderdeel | status |
|---|---|
| prototype (plan B, perfboard) | gebouwd; 3 toeren gereden |
| voeding | **open probleem (gemeten 2026-12-06):** op de 5V-pin van de Nano staat de batterijspanning (7,2–7,9 V) in plaats van 5 V; geen doorgang tussen VIN en 5V met de spanning uit, dus vermoedelijk is de spanningsregelaar van de Nano defect. Ook de HC-06 en de QTR-8A krijgen daardoor te veel spanning. Oplossing: nieuwe Nano, of een tweede DSN-MINI-360 op 5,0 V op de 5V-pin (VIN los) |
| code evaluatie | [versie evaluatie](code/finaal/versie%20evaluatie/readme.md): 3 toeren, 0,152 m/s, met analyse |
| evaluatiecode v2 | [evaluatiecode v2](code/finaal/evaluatiecode%20v2/readme.md): neemt de krappe 180°-bocht (WIDE, LOST, BACK, DIFF), handmatig rijden; beste tijd 16,58 s voor 3 toeren (0,75 m/s), zie [parcours](parcours/readme.md) |
| instellingen-app | [code/app](code/app/readme.md): draadloos instellen en rijden via Bluetooth, getest op de robot |
| finale code | nieuw geschreven en gecompileerd, nog te testen op de robot; motorrichtingen en startwaarden overgenomen uit de evaluatiecode |
| elektronisch schema | [aansluitschema](technische%20tekeningen/elektronisch/readme.md) in EDA-stijl (SVG/PNG) met netlijst |
| mechanische tekeningen | [onderplaat](technische%20tekeningen/mechanisch/readme.md) als STL/DWG/DWF en PDF, met volledige maattekening (78 × 164,5 mm) |
| plan A (PCB) | nog niet gestart |
