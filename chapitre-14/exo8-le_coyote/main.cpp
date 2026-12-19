

#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int K, D, n;
    cin >> K >> D >> n;

    int coyote = 0;
    int dureeRestante = 0;

    int sauts = 0;
    int refus = 0;

    for (int pas = 1; pas <= n; pas++) {
        char terrain;
        int touche;

        cin >> terrain >> touche;

        // Si le personnage est déjà en plein saut.
        if (dureeRestante > 0) {
            cout << pas << " VOL\n";
            dureeRestante--;
            continue;
        }

        bool auSol = (terrain == 'S');

        // Mise à jour du compteur de grâce.
        if (auSol) {
            coyote = K;
        } else {
            coyote = max(0, coyote - 1);
        }

        // Tentative de saut.
        if (touche == 1) {
            if (auSol || coyote > 0) {
                cout << pas << " SAUTE\n";

                sauts++;
                coyote = 0;

                // Le saut dure les D pas suivants.
                dureeRestante = D;
            } else {
                cout << pas << " REFUSE\n";
                refus++;
            }
        } else {
            if (auSol) {
                cout << pas << " SOL\n";
            } else {
                cout << pas << " CHUTE\n";
            }
        }
    }

    cout << "SAUTS " << sauts << " REFUS " << refus << "\n";

    return 0;
}