# Démonstration 2 — L'inversion qui ment

Exemple de matrice dégénérée :

```text
| 1 0 0 0 |
| 0 1 0 0 |
| 0 0 1 0 |
| 0 0 0 0 |
```

Sa dernière ligne est nulle, donc son déterminant vaut `0`; son rang est
`3`, inférieur à `4`. Elle écrase une dimension et n'a pas d'inverse.

Une routine d'inversion correcte doit signaler l'échec, par exemple avec
un résultat `false` ou une erreur explicite. Retourner une matrice identité
ou laisser des `NaN` sans diagnostic serait un succès trompeur. Le résultat
exact de la routine du kit dépend de son contrat; il faut le consigner en
lançant l'appel plutôt que d'attribuer une sortie non observée à Nkentseu.

Si une matrice de caméra invalide est acceptée silencieusement, le renderer
peut afficher une image vide, déformée ou instable à chaque image tant que
cette matrice est réutilisée. Ce n'est pas nécessairement un plantage : le
programme peut continuer sans rien dire, ce qui rend le défaut plus
difficile à diagnostiquer. Je vérifierais le déterminant avant l'inversion,
refuserais la caméra invalide et journaliserais explicitement le cas.
