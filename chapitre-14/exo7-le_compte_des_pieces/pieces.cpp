#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int W, H;
    cin >> W >> H;

    vector<string> niveau(H);

    int x = -1;
    int y = -1;
    int piecesRestantes = 0;

    // Lecture du niveau et recherche du joueur.
    for (int i = 0; i < H; i++) {
        cin >> niveau[i];

        for (int j = 0; j < W; j++) {
            if (niveau[i][j] == 'P') {
                x = j;
                y = i;
                niveau[i][j] = '.';
            } 
            else if (niveau[i][j] == 'o') {
                piecesRestantes++;
            }
        }
    }

    int n;
    cin >> n;

    int premierPasGagnant = 0;

    // Un niveau sans pièce est gagné au pas 0.
    if (piecesRestantes > 0) {
        premierPasGagnant = -1;
    }

    for (int pas = 1; pas <= n; pas++) {
        int dx, dy;
        cin >> dx >> dy;

        // Déplacement horizontal (axe X).
        int nouveauX = x + dx;

        if (nouveauX >= 0 && nouveauX < W &&
            niveau[y][nouveauX] != '#') {

            x = nouveauX;

            if (niveau[y][x] == 'o') {
                niveau[y][x] = '.';
                piecesRestantes--;
            }
        }

        // Déplacement vertical (axe Y).
        int nouveauY = y + dy;

        if (nouveauY >= 0 && nouveauY < H &&
            niveau[nouveauY][x] != '#') {

            y = nouveauY;

            if (niveau[y][x] == 'o') {
                niveau[y][x] = '.';
                piecesRestantes--;
            }
        }

        // Affichage de la position et des pièces restantes.
        cout << x << " " << y << " RESTE";

        if (piecesRestantes == 0) {
            cout << " AUCUNE";
        } else {
            cout << " ";
            for (int i = 0; i < piecesRestantes; i++) {
                cout << "|";
            }
        }

        cout << "\n";

        // Enregistrer uniquement le premier pas gagnant.
        if (piecesRestantes == 0 && premierPasGagnant == -1) {
            premierPasGagnant = pas;
        }
    }

    // Résultat final.
    if (premierPasGagnant == 0) {
        cout << "GAGNE AU PAS 0\n";
    } 
    else if (premierPasGagnant > 0) {
        cout << "GAGNE AU PAS " << premierPasGagnant << "\n";
    } 
    else {
        cout << "PAS ENCORE GAGNE\n";
    }

    return 0;
}
