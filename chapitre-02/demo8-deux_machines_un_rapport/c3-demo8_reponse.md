# Démonstration 8 — Deux machines, un rapport

Une mesure sur une seule machine n'est pas disponible pour les deux
appareils demandés. Le rapport ci-dessous définit le calcul sans inventer
de chronométrage : exécuter dix fois exactement la même boucle, garder les
dix durées en millisecondes, puis calculer la médiane de chaque machine.

| Machine | Dix durées (ms) | Médiane (ms) |
|---|---|---:|
| Ordinateur | À relever | À calculer |
| Appareil | À relever | À calculer |

Le rapport de lenteur est `médiane_appareil / médiane_ordinateur`. La
médiane est préférable à la moyenne lorsque quelques mesures sont
perturbées par le démarrage, une tâche de fond ou une interruption : une
valeur extrême affecte moins le centre de la série.

Si la scène tient sur la machine rapide mais pas sur l'autre, trois pistes
à tester sont : réduire le nombre de matériaux (moins de changements
d'état, avec un peu moins de variété); simplifier les modèles éloignés
(moins de triangles, silhouette parfois moins détaillée); réduire la
résolution des ombres (moins de pixels traités, contours moins fins).
Choisir entre elles demande d'abord de mesurer les durées réelles et de
profiler le coût.
