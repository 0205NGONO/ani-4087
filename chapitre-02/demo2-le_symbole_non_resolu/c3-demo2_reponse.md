# Démonstration 2 — Le symbole non résolu

Retirer une dépendance du projet laisse les fichiers sources inchangés,
mais enlève au lieur la bibliothèque qui fournit une fonction appelée.
Le compilateur peut donc produire les fichiers objets; l'échec arrive à
l'édition de liens lorsque la définition de cette fonction manque.

Dans la sortie, l'information utile est le symbole non résolu (par exemple
`undefined reference to ...` ou `unresolved external symbol ...`), avec le
fichier objet qui le demande. Le long bloc qui suit répète souvent les
autres symboles et les objets concernés. Le nombre et la position exacte
des lignes varient selon le compilateur, le linker et la dépendance retirée;
ils doivent être relevés dans la sortie intégrale de la machine.

Pour diagnostiquer, je chercherais d'abord le premier symbole non résolu,
puis identifierais quelle bibliothèque le définit et vérifierais que cette
bibliothèque apparaît dans les dépendances du projet. Une sortie d'exemple
inventée ne remplacerait pas le journal du build demandé.
