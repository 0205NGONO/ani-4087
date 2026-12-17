# Démonstration 9 — Trois appareils, une commande

Aucun appareil réel ni émulateur n'est connecté dans cette session; je ne
présente donc pas de liste `jenga devices` ou `adb devices` inventée.

La commande `jenga devices --details` n'est pas prise en charge par la
version de Jenga disponible ici; je ne peux donc pas fournir son inventaire
ni inventer une commande de déploiement. Sur la machine de rendu, vérifier
les sous-commandes réellement disponibles avec l'aide de Jenga, puis
conserver les commandes et sorties exactes pour chaque cible.

Enfin, retirer l'autorisation USB d'un appareil ou le débrancher et
relancer les deux inventaires. Si `adb` est installé, `adb devices -l` rapporte les appareils visibles par
la liaison Android. Jenga peut présenter un sous-ensemble utilisable pour
ses cibles de déploiement. Si les listes diffèrent, elles décrivent des
couches différentes; vérifier le branchement, l'autorisation USB et la
documentation de la version utilisée avant de conclure.
