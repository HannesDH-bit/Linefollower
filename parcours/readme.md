# Parcours

| bestand | inhoud |
|---|---|
| [parcours1.pdf](parcours1.pdf) | parcours 1 |
| [parcours2.pdf](parcours2.pdf) | parcours 2 |
| [parcours3.pdf](parcours3.pdf) / [parcours3.svg](parcours3.svg) | parcours 3 |
| [testbaan.pdf](testbaan.pdf) | testbaan |

Bij de evaluatie werd gereden op een parcours van **4144 mm** per toer.

## Resultaten
| datum | parcours | toeren | totale tijd | gemiddelde snelheid | instellingen (power / kp / kd) | opmerking |
|---|---|---|---|---|---|---|
| (evaluatie) | 4144 mm | 3 | 81,68 s | 0,152 m/s | oude code | 3 toeren gereden, onder 0,3 m/s |
| 2026-12-06 | 4144 mm (testbaan thuis) | nog te bevestigen | 17,44 s | volgt zodra het aantal toeren bevestigd is | evaluatiecode v2: SPEED 120 / KP 0,045 / KD 0,005 (volledige set hieronder) | stopwatch |
| 2026-12-06 | 4144 mm (testbaan thuis) | nog te bevestigen | **16,58 s** | volgt zodra het aantal toeren bevestigd is | evaluatiecode v2: SPEED 120 / KP 0,045 / KD 0,005 / **FAST 70** | **beste tijd tot nu toe**, stopwatch |

### Instellingen (evaluatiecode v2, 2026-12-06)
| tijd | SPEED | KP | KI | KD | MAX | TH | CYCLE | DIFF | WIDE | LOST | SEARCH | BACK | FAST |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 17,44 s | 120 | 0,045 | 0 | 0,005 | 255 | 150 | 3 ms | 0,30 | 3 | 600 | 100 | 60 | – (versie zonder FAST) |
| **16,58 s** | 120 | 0,045 | 0 | 0,005 | 255 | 150 | 3 ms | 0,30 | 3 | 600 | 100 | 60 | **70** |

Gemeten met de [instellingen-app](../code/app/readme.md) (waarden uit de kolom *op robot*) en een stopwatch. Verloop van de beste tijd tijdens het afstellen: 18,37 s (CYCLE 5) → 18,11 s (CYCLE 3) → 17,67 s (sneller ter plaatse draaien in de 180°-bocht) → 17,44 s → **16,58 s** (FAST 70: extra snelheid op rechte stukken). Een stopwatch heeft ongeveer 0,2 s onnauwkeurigheid. Code: [evaluatiecode v2](../code/finaal/evaluatiecode%20v2/readme.md).

Snelheid = 3 × 4144 mm / tijd. Voor snelheidspunten is minimaal 0,3 m/s nodig (feedback evaluatie). In de eerder besproken specificaties staat 0,5 m/s als minimale snelheid (te controleren in de officiële opdracht).
