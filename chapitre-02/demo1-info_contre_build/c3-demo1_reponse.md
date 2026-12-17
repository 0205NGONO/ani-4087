# Démonstration 1 — Info contre build

J'ai introduit une seule faute dans une copie jetable du fichier de projet :
un nom de module mal orthographié dans la liste des modules utilisés. Le
fichier de départ n'est pas modifié.

- `jenga build` lit les dépendances nécessaires à la génération et à la
  compilation. C'est cette commande qui peut nommer le module inconnu et
  l'endroit où il est déclaré.
- `jenga info` décrit les cibles et les paramètres que Jenga a pu charger.
  Elle ne promet pas de valider tout le graphe de dépendances.

La sortie réelle de ces deux commandes dépend de la copie et de la version
de Jenga; je ne la reproduis pas comme si elle avait été exécutée dans ce
dossier. Pour compléter la preuve demandée, coller les sorties intégrales,
puis citer la ligne de `build` qui identifie le module fautif. Le fait que
`info` ne le signale pas ne signifie pas que le module existe : cette
commande ne réalise pas la même vérification.
