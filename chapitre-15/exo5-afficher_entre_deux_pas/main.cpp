



#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>

using namespace std;

int main() {

    long long pasSimulation, pasAffichage;

    cin >> pasSimulation >> pasAffichage;

    int N;
    cin >> N;

    vector<long long> positions(N);

    // Lire les positions de simulation
    for (int i = 0; i < N; i++) {
        cin >> positions[i];
    }

    long long nombreImages = 0;
    long long plusGrandSaut = 0;

    // Calculer le plus grand saut sans interpolation
    if (N >= 2) {

        for (int i = 0; i < N - 1; i++) {

            long long saut = abs(positions[i + 1] - positions[i]);

            plusGrandSaut = max(plusGrandSaut, saut);
        }
    }

    // Générer les images uniquement s'il existe au moins deux positions
    if (N >= 2 && pasSimulation > 0 && pasAffichage > 0) {

        long long dureeTotale = (N - 1) * pasSimulation;

        long long numeroImage = 0;

        while (numeroImage * pasAffichage < dureeTotale) {

            long long instant = numeroImage * pasAffichage;

            // Déterminer le pas de simulation courant
            long long indice = instant / pasSimulation;

            // Calculer la fraction en millièmes
            long long reste = instant % pasSimulation;

            long long fraction = (reste * 1000) / pasSimulation;

            // Interpoler la position
            long long depart = positions[indice];
            long long arrivee = positions[indice + 1];

            long long positionAffichee =
                depart + (arrivee - depart) * fraction / 1000;

            // Afficher les informations de l'image
            cout << numeroImage << " "
                 << instant << " "
                 << fraction << " "
                 << positionAffichee << "\n";

            nombreImages++;

            numeroImage++;
        }
    }

    // Afficher le bilan
    cout << "IMAGES " << nombreImages << "\n";

    cout << "SANS INTERPOLATION "
         << plusGrandSaut << "\n";

    return 0;
}