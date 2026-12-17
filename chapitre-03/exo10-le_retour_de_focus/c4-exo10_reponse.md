# Exercice 10 — Le retour de focus

L'accumulateur d'événements doit être vidé à chaque image, y compris
lorsque la fenêtre n'a pas le focus. Sinon, les deltas reçus pendant
l'absence de focus peuvent s'additionner et être appliqués d'un seul coup
au retour.

| Variante | Ce qu'il faut comparer après 10 s hors focus |
|---|---|
| Vidage maintenu | Le retour applique seulement les deltas de la frame courante. |
| Vidage suspendu hors focus | Tout delta conservé pendant l'absence de focus peut provoquer un saut au retour. |

Le simulateur du chapitre avertit qu'une valeur brute peut rester
disponible après le mouvement; un delta conservé n'est pas un nouvel
événement. Il faut donc distinguer l'état lu par image de la file
d'événements et vider la somme consommée.

Le résultat dépend du système de fenêtrage et de la souris. Les deux essais
de dix secondes et les déplacements réellement observés doivent être
notés sur la machine d'exécution; aucune mesure de focus n'a été effectuée
dans cette session.
