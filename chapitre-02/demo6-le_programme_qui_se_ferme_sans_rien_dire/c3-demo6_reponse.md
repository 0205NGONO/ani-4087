# Démonstration 6 — Le programme qui se ferme sans rien dire

Cette démonstration dépend d'une application installée sur Android et de
son journal système. Aucun appareil Android ni journal de plantage réel
n'est disponible ici; je ne fournis donc ni capture ni trace inventée.

Sur l'appareil, provoquer le plantage dans une version de test, puis
filtrer immédiatement le journal par nom de processus ou PID (par
exemple avec `adb logcat --pid=<PID>`). Conserver uniquement les lignes
qui contiennent l'exception fatale, le nom du processus et la pile
d'appels utile. Noter la commande de filtrage réellement utilisée et le
temps entre le crash et l'identification de la ligne.

La fenêtre qui revient au bureau ne dit pas où le défaut se trouve.
Le journal système conserve le contexte que l'interface n'affiche pas;
sans lui, on chercherait à l'aveugle dans le code ou on attribuerait
l'arrêt à tort à la plateforme.
