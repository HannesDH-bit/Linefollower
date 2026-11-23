# Test onderdelen

[Test_onderdelen/Test_onderdelen.ino](Test_onderdelen/Test_onderdelen.ino) is een vroeg testprogramma, waarmee alle onderdelen samen getest werden:

- motoren met afzonderlijke basissnelheden links/rechts (`L=125`, `R=115`) om het snelheidsverschil te compenseren
- QTR-8A met een ruwe drempel (`TH=150`) en gewogen lijnpositie
- eenvoudige P-regeling (`KP=70` op een genormaliseerde fout −1…+1)
- drukknop op D10 met debounce, LED op D12
- commando's via de HC-06 en EEPROM-opslag (`SAVE`)

Hieruit zijn de motorrichtingen bepaald die later in de [evaluatieversie](../../finaal/versie%20evaluatie/readme.md) en de [finale code](../../finaal/readme.md) gebruikt worden. Dit programma is geen afzonderlijke proof of concept volgens de opdracht. Daarvoor dienen de PoC's [H-brug](../hbridge/readme.md), [sensor](../sensor/readme.md), [interrupt](../interrupt/readme.md) en [draadloos](../wireless%20communication/readme.md).
