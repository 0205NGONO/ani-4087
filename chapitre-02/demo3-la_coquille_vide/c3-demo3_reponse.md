# Démonstration 3 — La coquille vide

Un en-tête conditionnel peut déclarer une classe seulement si le même
define est actif dans chaque unité de traduction :

```cpp
#if defined(UTILISER_MODULE)
class Service {
public:
    static int Calculer();
};
#endif
```

Sans `UTILISER_MODULE`, le préprocesseur retire la déclaration; avec le
define, le compilateur voit `Service`. Si un fichier source compile avec le
define et un autre sans, ils ne compilent pas la même interface. L'un peut
appeler `Service::Calculer`, mais aucun objet correspondant n'est lié si
l'implémentation a elle-même été exclue ou n'a pas été compilée.

Le compilateur ne peut vérifier que les déclarations visibles dans son
unité. Le lieur assemble les références déjà produites et signale
l'absence de définition; c'est pourquoi l'erreur apparaît souvent à cette
étape plutôt qu'au parsing de l'en-tête.
