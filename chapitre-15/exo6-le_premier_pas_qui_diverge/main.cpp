


#include <iostream>
#include <cstdlib>

using namespace std;

int main() {

    long long tolerance;
    int N;

    cin >> tolerance >> N;

    long long premier = 0;
    long long divergents = 0;
    long long ecartFinal = 0;

    for (int i = 1; i <= N; i++) {

        long long original, rejeu;

        cin >> original >> rejeu;

        // Calculer l'écart absolu entre les deux états
        long long ecart = abs(original - rejeu);

        // Mettre à jour l'écart du dernier pas
        ecartFinal = ecart;

        // Vérifier si le pas est divergent
        if (ecart > tolerance) {

            // Enregistrer le premier pas divergent
            if (premier == 0) {
                premier = i;
            }

            divergents++;

            // Afficher uniquement les pas divergents
            cout << i << " "
                 << original << " "
                 << rejeu << " "
                 << ecart << "\n";
        }
    }

    // Afficher le bilan final
    cout << "PREMIER " << premier << "\n";

    cout << "DIVERGENTS " << divergents << "\n";

    cout << "ECART FINAL " << ecartFinal << "\n";

    return 0;
}