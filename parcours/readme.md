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
| 2026-12-06 | 4144 mm (testbaan thuis) | 3 | 17,44 s | 0,713 m/s | evaluatiecode v2: SPEED 120 / KP 0,045 / KD 0,005 (volledige set hieronder) | stopwatch |
| 2026-12-06 | 4144 mm (testbaan thuis) | 3 | **16,58 s** | **0,750 m/s** | evaluatiecode v2: SPEED 120 / KP 0,045 / KD 0,005 / **FAST 70** | **beste tijd tot nu toe**, stopwatch |
| 2026-12-07 | 4144 mm (parcours 1) | 3 | 17,63 s | 0,705 m/s | evaluatiecode v2: SPEED 150 / KP 0,045 / KD 0,005 / FAST 100 (volledige set hieronder) | gemeten door de robot |
| 2026-12-07 | 4144 mm (parcours 1) | 3 | 16,87 s | 0,737 m/s | niet genoteerd | gemeten door de robot; vliegt soms nog uit de 180°-bocht na het rechte stuk |
| 2026-12-07 | 4144 mm (parcours 1) | 3 | 16,67 s | 0,746 m/s | niet genoteerd | gemeten door de robot; snelste ronde **5,25 s (0,79 m/s)** |

### Instellingen (evaluatiecode v2, 2026-12-06)
| tijd | SPEED | KP | KI | KD | MAX | TH | CYCLE | DIFF | WIDE | LOST | SEARCH | BACK | FAST |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 17,44 s | 120 | 0,045 | 0 | 0,005 | 255 | 150 | 3 ms | 0,30 | 3 | 600 | 100 | 60 | – (versie zonder FAST) |
| **16,58 s** | 120 | 0,045 | 0 | 0,005 | 255 | 150 | 3 ms | 0,30 | 3 | 600 | 100 | 60 | **70** |

Gemeten met de [instellingen-app](../code/app/readme.md) (waarden uit de kolom *op robot*) en een stopwatch. Verloop van de beste tijd tijdens het afstellen: 18,37 s (CYCLE 5) → 18,11 s (CYCLE 3) → 17,67 s (sneller ter plaatse draaien in de 180°-bocht) → 17,44 s → **16,58 s** (FAST 70: extra snelheid op rechte stukken). Een stopwatch heeft ongeveer 0,2 s onnauwkeurigheid. Code: [evaluatiecode v2](../code/finaal/evaluatiecode%20v2/readme.md).

### Rondetijden gemeten door de robot (2026-12-07)
De robot meet de tijd zelf op het kruispunt en de app toont ze ([uitleg](../code/finaal/evaluatiecode%20v2/readme.md)). De klok start pas bij het eerste kruispunt, dus de robot rijdt dan al. Een stopwatch die bij het vertrek start, meet niet precies hetzelfde.

| totaal | ronde 1 | ronde 2 | ronde 3 |
|---|---|---|---|
| 17,63 s | 5,91 s | **5,80 s** | 5,91 s |
| 16,87 s | 5,73 s | **5,57 s** | **5,57 s** |
| 16,67 s | **5,25 s** | 5,68 s | 5,73 s |

Instellingen bij 17,63 s: SPEED 150, KP 0,045, KI 0, KD 0,005, MAX 255, TH 150, CYCLE 3, LOST 600, SEARCH 105, BACK 110, WIDE 3, DIFF 0,20, FAST 100, BRAKE 1, CROSS 5, MID 0, HOLD 10, SLOW 200. Daarna is verder afgesteld; de instellingen bij 16,87 s en 16,67 s zijn niet genoteerd.

Snelheid = 3 × 4144 mm / tijd. Voor snelheidspunten is minimaal 0,3 m/s nodig (feedback evaluatie). In de eerder besproken specificaties staat 0,5 m/s als minimale snelheid (te controleren in de officiële opdracht).
