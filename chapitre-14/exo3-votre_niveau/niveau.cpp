
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int S, H;
    cin >> S >> H;

    vector<string> niveaux(H);

    // Lecture du niveau
    for (int i = 0; i < H; i++) {
        cin >> niveaux[i];
    }

    // Verification des longueurs
    int W = niveaux[0].length();
    bool malForme = false;

    for (int i = 0; i < H; i++) {
        if ((int)niveaux[i].length() != W) {
            cout << "LIGNE " << i + 1
                 << " LONGUEUR " << niveaux[i].length() << '\n';
            malForme = true;
        }
    }

    if (malForme) {
        cout << "VERDICT MAL FORME\n";
        return 0;
    }

    // Affichage des dimensions
    cout << "TAILLE " << W << " " << H << '\n';

    // Comptage des pieces
    int pieces = 0;

    for (const string &ligne : niveaux) {
        for (char c : ligne) {
            if (c == 'o') {
                pieces++;
            }
        }
    }

    cout << "PIECES " << pieces << '\n';

    // Recherche des trous
    int ligneAvantDerniere = H - 2;
    int ligneDerniere = H - 1;

    int sautsPrecis = 0;
    int trousOuverts = 0;
    bool tropLarge = false;

    int i = 0;

    while (i < W) {

        // Recherche d'un trou
        if (niveaux[ligneAvantDerniere][i] == '.') {

            int a = i;

            // Recherche de la fin du trou
            while (i < W &&
                   niveaux[ligneAvantDerniere][i] == '.') {
                i++;
            }

            int b = i - 1;

            // Verification de la derniere ligne
            bool ouvert = true;

            for (int j = a; j <= b; j++) {
                if (niveaux[ligneDerniere][j] != '.') {
                    ouvert = false;
                    break;
                }
            }

            cout << "TROU " << a << " " << b << " ";

            if (ouvert) {
                cout << "OUVERT\n";

                trousOuverts++;

                int largeur = b - a + 1;

                if (largeur == S) {
                    sautsPrecis++;
                }

                if (largeur > S) {
                    tropLarge = true;
                }

            } else {
                cout << "BOUCHE\n";
            }

        } else {
            i++;
        }
    }

    // Affichage des sauts precis
    cout << "SAUTS PRECIS " << sautsPrecis << '\n';

    // Verdict final
    if (trousOuverts == 0) {
        cout << "VERDICT SANS DANGER\n";
    }
    else if (tropLarge) {
        cout << "VERDICT INFRANCHISSABLE\n";
    }
    else {
        cout << "VERDICT FRANCHISSABLE\n";
    }

    return 0;
}
