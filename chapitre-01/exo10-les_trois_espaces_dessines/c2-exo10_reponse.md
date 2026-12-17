# Exercice 10 — Les trois espaces, dessinés

Repère de côté (mesures en mètres, dessin schématique) :

```text
                         utilisateur debout
                              tête / yeux
                                 ●
                                 │ origine de l'espace tête
                                 │
      mur arrière               │              mur avant
          │         ┌───────────┴───────────┐        │
          │         │       plateau         │        │
          │         └───────────────────────┘        │
          └──────────────────────────────────────────┘ sol
                    ↑ origine de la pièce
                    ● (centre du sol)

  Espace local de la table : origine au centre du plateau (●)
```

Le dessin superpose les trois origines pour la lisibilité; elles sont
distinctes dans la scène. L'origine locale de la table suit l'objet,
l'origine de la pièce reste fixe au sol, et l'origine tête suit
l'utilisateur.

Placer le même point à 0,80 m dans chaque espace ne donne pas une même
position physique. En prenant `-Z` comme direction avant :

| Espace où le point vaut `(0, 0, -0,80)` | Position dans la pièce |
|---|---|
| local de la table | origine de la table + son orientation appliquée à `(0, 0, -0,80)` |
| pièce | `(0, 0, -0,80)` depuis l'origine de la pièce |
| tête | position des yeux + orientation de la tête appliquée à `(0, 0, -0,80)` |

Pour convertir un point local de table vers le monde, on applique sa pose
une fois : `p_piece = rotation_table * p_local + position_table`. Pour le
repère tête, on utilise la pose de la tête de la même façon. Les coordonnées
ne sont comparables qu'après conversion dans un même repère.
