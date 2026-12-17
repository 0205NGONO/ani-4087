# Exercice 9 — Le défaut, corrigé

L'accumulateur doit recevoir les deltas dans le rappel de
`NkMouseRawEvent`, puis être consommé une seule fois par image et remis
à zéro :

```cpp
int32 pendingX = 0;
while (events.PollEvent(event)) {
    if (const auto* raw = event->As<NkMouseRawEvent>())
        pendingX += raw->GetDeltaX();
}

const int32 deltaThisFrame = pendingX;
pendingX = 0;
```

La série correcte après l'arrêt de la souris doit cesser d'augmenter :
aucun nouvel événement n'arrive, donc `deltaThisFrame` devient nul. La
série fautive qui relit `NkInput.MouseRawDeltaX()` peut continuer à
répéter son dernier échantillon. Les deux séries doivent être enregistrées
sur la même fenêtre d'essai et les vingt lignes suivant l'arrêt reportées
depuis l'exécution; elles ne sont pas remplacées ici par des valeurs
simulées.

Il faut également remettre à zéro l'accumulateur même si le delta vaut
zéro. Le vider seulement lorsqu'un événement arrive conserverait une
ancienne valeur et reproduirait la dérive.
