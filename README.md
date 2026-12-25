# Feu tricolore avec passage piéton (STM32)

Projet sur Nucleo-C031C6, simulé avec Wokwi.
Les GPIO sont pilotés directement par les registres.

## Fonctionnement
Le feu reste au vert. Après un appui sur le bouton :
orange 3 s, rouge 1 s, piétons 6 s, rouge 2 s, puis vert (5 s minimum).

## Câblage
| Élément | Broche |
|---|---|
| LED rouge | PA0 |
| LED orange | PA1 |
| LED verte | PA4 |
| LED piéton (bleue) | PA7 |
| Bouton (vers GND, pull-up interne) | PA6 |

Chaque LED a une résistance de 220 Ω.

## Simulation
https://wokwi.com/projects/484334553918818305

## Améliorations prévues
- Mémoriser l'appui avec une interruption
- Remplacer delay() par un timer
