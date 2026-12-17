# Démonstration 4 — Le même projet, deux machines

Le fichier de projet doit rester identique entre les deux constructions.
Les résultats sont toutefois propres aux environnements : la cible, le
compilateur, les options et bibliothèques disponibles peuvent différer.
Dans cette session, seule une machine Windows est accessible; je ne
présente donc pas une seconde sortie comme si elle avait été obtenue.

Le rapport comparatif doit contenir, pour chaque machine, la commande et
la sortie complète de `jenga build`, puis un tableau des différences
observées :

| Élément comparé | Machine A | Machine B | Paramètre Jenga à vérifier |
|---|---|---|---|
| Fichiers compilés | À relever | À relever | filtres et fichiers |
| Options C++ | À relever | À relever | dialecte, defines, flags |
| Bibliothèques liées | À relever | À relever | `links`, modules |

`jenga info` ne suffit pas pour cette comparaison : son inventaire ne
prouve pas quels filtres et quelles bibliothèques ont effectivement été
utilisés par les deux builds.
