#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Rotation d'une case de la piece
void tourner(vector<pair<int, int>> &cases) {
    for (auto &c : cases) {
        int cx = c.first;
        int cy = c.second;

        c.first = 3 - cy;
        c.second = cx;
    }
}

// Verifie si la piece est en collision
bool collision(
    const vector<string> &grille,
    const vector<pair<int, int>> &cases,
    int x,
    int y,
    int W,
    int H
) {
    for (const auto &c : cases) {
        int col = x + c.first;
        int lig = y + c.second;

        // Collision avec les murs
        if (col < 0 || col >= W) {
            return true;
        }

        // Collision avec le sol
        if (lig >= H) {
            return true;
        }

        // Le plafond n'est pas solide
        if (lig >= 0 && grille[lig][col] == '#') {
            return true;
        }
    }

    return false;
}

int main() {
    int W, H;
    cin >> W >> H;

    // Lecture de la grille
    vector<string> grille(H);

    for (int i = 0; i < H; i++) {
        cin >> grille[i];
    }

    // Lecture de la piece
    vector<string> forme(4);

    for (int i = 0; i < 4; i++) {
        cin >> forme[i];
    }

    // Recuperation des cases X
    vector<pair<int, int>> cases;

    for (int cy = 0; cy < 4; cy++) {
        for (int cx = 0; cx < 4; cx++) {
            if (forme[cy][cx] == 'X') {
                cases.push_back({cx, cy});
            }
        }
    }

    // Lecture de la position initiale
    int r, x, y;
    cin >> r >> x >> y;

    r %= 4;

    // Application de la rotation initiale
    for (int i = 0; i < r; i++) {
        tourner(cases);
    }

    // Lecture des actions
    int n;
    cin >> n;

    int secours = 0;

    for (int i = 0; i < n; i++) {
        char action;
        cin >> action;

        if (action == 'R') {

            // Calcul de la nouvelle rotation
            vector<pair<int, int>> nouvellePiece = cases;
            tourner(nouvellePiece);

            int nouvelleRotation = (r + 1) % 4;

            // Essai DIRECT
            if (!collision(grille, nouvellePiece, x, y, W, H)) {
                cases = nouvellePiece;
                r = nouvelleRotation;

                cout << "R DIRECT\n";
            }

            // Essai GAUCHE
            else if (!collision(grille, nouvellePiece, x - 1, y, W, H)) {
                cases = nouvellePiece;
                x--;
                r = nouvelleRotation;
                secours++;

                cout << "R GAUCHE\n";
            }

            // Essai DROITE
            else if (!collision(grille, nouvellePiece, x + 1, y, W, H)) {
                cases = nouvellePiece;
                x++;
                r = nouvelleRotation;
                secours++;

                cout << "R DROITE\n";
            }

            // Aucun essai possible
            else {
                cout << "R REFUSE\n";
            }
        }

        else if (action == 'G') {
            if (!collision(grille, cases, x - 1, y, W, H)) {
                x--;
                cout << "G OK\n";
            } else {
                cout << "G REFUSE\n";
            }
        }

        else if (action == 'D') {
            if (!collision(grille, cases, x + 1, y, W, H)) {
                x++;
                cout << "D OK\n";
            } else {
                cout << "D REFUSE\n";
            }
        }

        else if (action == 'B') {
            if (!collision(grille, cases, x, y + 1, W, H)) {
                y++;
                cout << "B OK\n";
            } else {
                cout << "B REFUSE\n";
            }
        }
    }

    // Affichage de la position finale
    cout << "ROTATION " << r
         << " X " << x
         << " Y " << y << '\n';

    cout << "SECOURS " << secours << '\n';

    return 0;
}