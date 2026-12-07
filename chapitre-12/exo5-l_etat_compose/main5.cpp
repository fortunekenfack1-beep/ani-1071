#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    if (!(cin >>n)) return 0;

    int avancent = 0, dessines = 0, surlignes = 0;

    for (int i = 0; i < n; ++i) {
        string nom;
        int visible, actif, selectionne;
        cin >> nom >> visible >> actif >> selectionne;

        // règles : ne dépend que de actif
        bool avance = (actif == 1);
        // écran : ne dépend que de visible
        bool dessine = (visible == 1);
        // écran : sélectionné ET visible
        bool surligne = (selectionne == 1 && visible == 1);

        if (avance) ++avancent;
        if (dessine) ++dessines;
        if (surligne) ++surlignes;

        cout << nom << " "
             << (avance ?"AVANCE" : "FIGE") << " "
             <<(dessine ? "DESSINE" : "IGNORE") << " "
             <<(surligne ? "SURLIGNE" : "-") << "\n";
    }

    cout << "AVANCENT " << avancent << "\n";
    cout << "DESSINES " << dessines << "\n";
    cout << "SURLIGNES " << surlignes << "\n";
    return 0;
}
