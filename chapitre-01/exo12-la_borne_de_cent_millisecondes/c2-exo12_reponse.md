# Exercice 12 — La borne de cent millisecondes

Le mouvement simulé est une rotation uniforme autour d'un axe fixe à
180°/s. Pour rendre l'approximation explicite, l'extrapolation utilise le
premier ordre du quaternion : pour un horizon `h`, elle construit, dans
l'ordre `(x, y, z, w)`,
`q_approx = normaliser((0, 0, ωh/2, 1))`. La référence est intégrée pas à
pas avec la rotation exacte `q_vrai = (0, 0, sin(ωh/2), cos(ωh/2))`.
L'erreur angulaire entre les deux orientations vaut
`ωh - 2 atan(ωh/2)`. Les angles de la formule sont en radians.

| Horizon (ms) | Angle vrai (°) | Erreur (°) |
|---:|---:|---:|
| 10 | 1,8 | 0,000148 |
| 20 | 3,6 | 0,001184 |
| 50 | 9,0 | 0,018437 |
| 100 | 18,0 | 0,145890 |
| 200 | 36,0 | 1,118811 |
| 300 | 54,0 | 3,536726 |
| 400 | 72,0 | 7,716185 |
| 500 | 90,0 | 13,707948 |
| 600 | 108,0 | 21,392385 |
| 800 | 144,0 | 41,023775 |
| 1000 | 180,0 | 64,963273 |

La progression est faible aux petits horizons puis devient rapidement
inacceptable lorsque l'approximation du premier ordre est utilisée loin
de sa pose de départ. La borne de 100 ms limite ici l'erreur de cette
approximation à environ 0,15°. Ce seuil n'est pas une garantie
universelle : une accélération réelle, du bruit ou une pose ancienne
peuvent encore augmenter l'erreur.

Contrôle important : si l'on prédit avec une rotation exacte autour du même
axe et à vitesse strictement constante, l'erreur théorique est nulle à
tous les horizons. C'est l'approximation numérique choisie ci-dessus qui
fait apparaître la courbe; la comparer à une intégration pas à pas évite de
confondre l'erreur du modèle et celle de l'intégrateur.
