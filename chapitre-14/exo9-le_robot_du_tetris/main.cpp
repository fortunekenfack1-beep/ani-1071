

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

using Grille = vector<string>;
using Piece = vector<pair<int, int>>;

// Effectue une rotation de 90 degrés dans le sens horaire.
void tourner(Piece& piece) {
    for (auto& bloc : piece) {
        int cx = bloc.first;
        int cy = bloc.second;

        bloc.first = 3 - cy;
        bloc.second = cx;
    }
}

// Vérifie si la pièce entre en collision avec la grille.
bool collision(const Grille& grille, const Piece& piece,
               int x, int y, int W, int H) {

    for (const auto& bloc : piece) {
        int gx = x + bloc.first;
        int gy = y + bloc.second;

        // Collision avec les murs ou le sol.
        if (gx < 0 || gx >= W || gy >= H) {
            return true;
        }

        // Le plafond est traversable.
        if (gy >= 0 && grille[gy][gx] == '#') {
            return true;
        }
    }

    return false;
}

// Vérifie si une ligne est entièrement remplie.
bool lignePleine(const string& ligne) {
    return ligne.find('.') == string::npos;
}

// Efface toutes les lignes pleines, y compris celles
// qui deviennent pleines après la descente des lignes du dessus.
int effacerLignes(Grille& grille, int W, int H) {
    int lignesEffacees = 0;

    int y = H - 1;

    while (y >= 0) {
        if (lignePleine(grille[y])) {

            // Faire descendre toutes les lignes supérieures.
            for (int ligne = y; ligne > 0; ligne--) {
                grille[ligne] = grille[ligne - 1];
            }

            // Créer une nouvelle ligne vide en haut.
            grille[0] = string(W, '.');

            lignesEffacees++;

            // Ne pas diminuer y : il faut examiner
            // à nouveau la ligne qui vient de recevoir le dessus.
        } else {
            y--;
        }
    }

    return lignesEffacees;
}

// Calcule le nombre de trous dans la grille.
int compterTrous(const Grille& grille, int W, int H) {
    int trous = 0;

    for (int x = 0; x < W; x++) {
        bool blocAuDessus = false;

        for (int y = 0; y < H; y++) {
            if (grille[y][x] == '#') {
                blocAuDessus = true;
            } else if (blocAuDessus) {
                trous++;
            }
        }
    }

    return trous;
}

// Calcule la hauteur de la pile.
int calculerHauteur(const Grille& grille, int H) {
    for (int y = 0; y < H; y++) {
        for (char caseGrille : grille[y]) {
            if (caseGrille == '#') {
                return H - y;
            }
        }
    }

    return 0;
}

// Calcule la note d'une grille.
int calculerNote(const Grille& grille, int W, int H) {
    int trous = compterTrous(grille, W, H);
    int hauteur = calculerHauteur(grille, H);

    return trous + hauteur;
}

// Donne le score selon le nombre de lignes effacées.
int calculerScore(int lignes) {
    switch (lignes) {
        case 1: return 40;
        case 2: return 100;
        case 3: return 300;
        case 4: return 1200;
        default: return 0;
    }
}

int main() {
    int W, H;
    cin >> W >> H;

    Grille grille(H);

    for (int y = 0; y < H; y++) {
        cin >> grille[y];
    }

    int n;
    cin >> n;

    int totalLignes = 0;
    int scoreTotal = 0;

    for (int numero = 1; numero <= n; numero++) {

        // Lire la pièce dans sa boîte 4x4.
        vector<string> boite(4);

        for (int i = 0; i < 4; i++) {
            cin >> boite[i];
        }

        Piece piece;

        for (int cy = 0; cy < 4; cy++) {
            for (int cx = 0; cx < 4; cx++) {
                if (boite[cy][cx] == 'X') {
                    piece.push_back({cx, cy});
                }
            }
        }

        bool positionTrouvee = false;

        int meilleureRotation = 0;
        int meilleureColonne = 0;
        int meilleuresLignes = 0;
        int meilleureNote = 0;

        Grille meilleureGrille;

        // Tester les quatre rotations dans l'ordre.
        for (int rotation = 0; rotation < 4; rotation++) {

            // Tester les colonnes de -3 à W-1.
            for (int x = -3; x <= W - 1; x++) {

                int y = -4;

                // Si la pièce entre déjà en collision,
                // cette position est impossible.
                if (collision(grille, piece, x, y, W, H)) {
                    continue;
                }

                // Faire descendre la pièce au maximum.
                while (!collision(grille, piece, x, y + 1, W, H)) {
                    y++;
                }

                // Interdire une pièce qui dépasse encore le plafond.
                bool depassement = false;

                for (const auto& bloc : piece) {
                    if (y + bloc.second < 0) {
                        depassement = true;
                        break;
                    }
                }

                if (depassement) {
                    continue;
                }

                // Poser la pièce sur une copie de la grille.
                Grille simulation = grille;

                for (const auto& bloc : piece) {
                    int gx = x + bloc.first;
                    int gy = y + bloc.second;

                    simulation[gy][gx] = '#';
                }

                // Effacer les lignes pleines.
                int lignes = effacerLignes(simulation, W, H);

                // Calculer la note après l'effacement.
                int note = calculerNote(simulation, W, H);

                // Garder uniquement la meilleure note.
                // Le test strict < conserve la première égalité.
                if (!positionTrouvee || note < meilleureNote) {
                    positionTrouvee = true;

                    meilleureRotation = rotation;
                    meilleureColonne = x;
                    meilleuresLignes = lignes;
                    meilleureNote = note;

                    meilleureGrille = simulation;
                }
            }

            // Préparer la rotation suivante.
            tourner(piece);
        }

        // Aucune position possible : la partie est perdue.
        if (!positionTrouvee) {
            cout << "PIECE " << numero << " PERDU\n";
            break;
        }

        // Adopter la meilleure grille.
        grille = meilleureGrille;

        totalLignes += meilleuresLignes;
        scoreTotal += calculerScore(meilleuresLignes);

        cout << "PIECE " << numero
             << " ROTATION " << meilleureRotation
             << " COLONNE " << meilleureColonne
             << " LIGNES " << meilleuresLignes
             << " NOTE " << meilleureNote << "\n";
    }

    cout << "LIGNES " << totalLignes << "\n";
    cout << "SCORE " << scoreTotal << "\n";

    return 0;
}
