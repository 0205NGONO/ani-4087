# Exercice 3 — L'ordre inverse

On note `p` le point dans le repère local, `R` la rotation et `t` la
translation de la pose.

- Rotation puis translation : `p1 = R * p + t`.
- Translation puis rotation : `p2 = R * (p + t) = R * p + R * t`.

L'écart ne dépend donc pas du point : `p2 - p1 = R * t - t`. Les deux
résultats coïncident si la translation est nulle, si la rotation est
l'identité, ou plus généralement si `t` est invariant par `R` (translation
sur l'axe de la rotation).

Exemple avec le quaternion unitaire `q = (0, sin(45°), 0, cos(45°)`,
une rotation de 90° autour de Y, la translation `t = (2, 5, 8)` et le
point `p = (1, 0, 0)` :

| Opération | Résultat |
|---|---|
| `R * p + t` | `(2, 5, 7)` |
| `R * (p + t)` | `(8, 5, -3)` |

Ils diffèrent de `(6, 0, -10)`, soit `R * t - t`. Pour une pose qui donne
le même résultat quel que soit le point, on peut prendre une translation
nulle. On peut aussi garder la translation précédente et choisir une
rotation autour de Y : `t = (0, 5, 0)` reste alors inchangé par cette
rotation.

Le calcul quaternion suppose ici une rotation unitaire. Pour un quaternion
non normalisé, le conjugué seul n'est pas son inverse : il faut normaliser
la rotation ou utiliser `q⁻¹ = conjugue(q) / ||q||²`.
