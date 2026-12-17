# Démonstration 1 — Les deux ordres

Je prends le point de départ `O = (0, 0, 0)`, une translation de 20 cm vers
l'avant `T = (0, 0, -0,20)` et un quart de tour autour de Y. La convention
est celle des vecteurs colonnes : dans un produit, l'opération la plus à
droite est appliquée en premier.

| Action physique | Matrice | Position de l'origine après l'action |
|---|---|---|
| tourner, puis avancer dans la direction du corps | `R * T` | `R * (0, 0, -0,20) = (-0,20, 0, 0)` |
| avancer, puis tourner sur place | `T * R` | `(0, 0, -0,20)` |

Les rotations sont autour de l'origine de départ dans cette illustration.
La photo ou le dessin des deux marques doit être ajouté après l'expérience
physique; les coordonnées ci-dessus sont le calcul géométrique de référence.
Les opérations ne commutent pas : `R * T != T * R`. La confusion vient
souvent de la lecture de gauche à droite; avec des vecteurs colonnes,
`T * R` applique d'abord `R`, puis `T`.
