#include <iostream>
#include <vector>
#include <string>
#include <utility>

using namespace std;

int main() {
    int W, H;
    cin >> W >> H;

    // Lecture de la grille
    vector<string> grilles(H);

    for (int i = 0; i < H; i++) {
        cin >> grilles[i];
    }

    // Lecture de la piece
    vector<string> piece(4);

    for (int i = 0; i < 4; i++) {
        cin >> piece[i];
    }

    int r;
    long long x, y;
    cin >> r >> x >> y;

    // Recuperation des coordonnees des quatre cases X
    vector<pair<int, int>> cases;

    for (int cy = 0; cy < 4; cy++) {
        for (int cx = 0; cx < 4; cx++) {
            if (piece[cy][cx] == 'X') {
                cases.push_back({cx, cy});
            }
        }
    }

    // Application des rotations
    r %= 4;

    for (int i = 0; i < r; i++) {
        for (auto &c : cases) {
            int cx = c.first;
            int cy = c.second;

            c.first = 3 - cy;
            c.second = cx;
        }
    }

    // Fonction qui verifie les collisions
    auto collision = [&](long long posY) {
        for (const auto &c : cases) {
            long long col = x + c.first;
            long long lig = posY + c.second;

            // Collision avec les murs
            if (col < 0 || col >= W) {
                return true;
            }

            // Collision avec le sol
            if (lig >= H) {
                return true;
            }

            // Collision avec la pile
            // Le plafond n'est pas solide
            if (lig >= 0 && grilles[lig][col] == '#') {
                return true;
            }
        }

        return false;
    };

    // Verification de la position initiale
    if (collision(y)) {
        cout << "COLLISION\n";
        return 0;
    }

    // Calcul de la distance de descente
    int d = 0;

    while (!collision(y + d + 1)) {
        d++;
    }

    cout << "DESCENTE " << d << '\n';

    // Copie de la grille pour dessiner le resultat
    vector<string> resultat = grilles;

    // Dessin du fantome avec '+'
    for (const auto &c : cases) {
        long long col = x + c.first;
        long long lig = y + d + c.second;

        if (lig >= 0 && lig < H) {
            resultat[lig][col] = '+';
        }
    }

    // Dessin de la piece actuelle avec '@'
    // La piece est prioritaire sur le fantome
    for (const auto &c : cases) {
        long long col = x + c.first;
        long long lig = y + c.second;

        if (lig >= 0 && lig < H) {
            resultat[lig][col] = '@';
        }
    }

    // Affichage de la grille finale
    for (int i = 0; i < H; i++) {
        cout << resultat[i] << '\n';
    }

    return 0;
}