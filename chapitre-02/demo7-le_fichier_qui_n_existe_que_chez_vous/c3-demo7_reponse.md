# Démonstration 7 — Le fichier qui n'existe que chez vous

Le défaut classique est de charger une ressource par un chemin relatif au
dossier de travail du poste de développement. Sur le poste, ce dossier
contient le fichier; dans l'application installée, l'arborescence et le
dossier courant ne sont pas les mêmes.

Le programme doit journaliser le chemin demandé, vérifier le résultat de
l'ouverture et signaler explicitement l'échec. Le rapport final doit
conserver trois éléments observés : la sortie de l'exécution locale, la
trace d'erreur sur l'appareil et l'emplacement réel de la ressource dans
le paquet installé. Aucun appareil étant connecté ici, ces sorties ne
sont pas simulées.

Mon hypothèse à vérifier est que l'échec vient du chemin relatif, pas du
format de l'image. Pour la tester, comparer le chemin utilisé à celui
dans le paquet, puis charger la ressource depuis l'emplacement embarqué
ou via le mécanisme de ressources du projet. Un chemin correct sur le
poste n'est pas une preuve que le fichier est inclus dans l'application.
