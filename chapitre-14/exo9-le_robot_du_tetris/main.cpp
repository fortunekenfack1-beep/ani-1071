#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <limits>

using namespace std;

using Grille = vector<string>;
using Cellule = pair<int, int>;

struct Resultat {
    bool valide = false;
    int rotation = 0;
    int colonne = 0;
    int lignes = 0;
    int note = numeric_limits<int>::max();
    Grille grille;
};

// Effectue une rotation de 90 degres dans le sens indique
vector<Cellule> tourner(const vector<Cellule>& piece) {
    vector<Cellule> resultat;

    for (const auto& cellule : piece) {
        int cx = cellule.first;
        int cy = cellule.second;

        resultat.push_back({3 - cy, cx});
    }

    return resultat;
}

// Verifie si la piece entre en collision avec la grille
bool collision(
    const Grille& grille,
    const vector<Cellule>& piece,
    int x,
    int y,
    int W,
    int H
) {
    for (const auto& cellule : piece) {
        int px = x + cellule.first;
        int py = y + cellule.second;

        // Collision avec les murs
        if (px < 0 || px >= W) {
            return true;
        }

        // Collision avec le sol
        if (py >= H) {
            return true;
        }

        // Le plafond n'est pas solide
        if (py < 0) {
            continue;
        }

        // Collision avec une case deja occupee
        if (grille[py][px] == '#') {
            return true;
        }
    }

    return false;
}

// Verifie qu'aucun bloc de la piece ne reste au-dessus de la grille
bool depassePlafond(
    const vector<Cellule>& piece,
    int x,
    int y
) {
    for (const auto& cellule : piece) {
        if (y + cellule.second < 0) {
            return true;
        }
    }

    return false;
}

// Pose la piece sur une copie de la grille
Grille poserPiece(
    const Grille& grille,
    const vector<Cellule>& piece,
    int x,
    int y
) {
    Grille resultat = grille;

    for (const auto& cellule : piece) {
        int px = x + cellule.first;
        int py = y + cellule.second;

        resultat[py][px] = '#';
    }

    return resultat;
}

// Supprime toutes les lignes pleines
// La ligne courante est reverifiee apres chaque suppression
int supprimerLignes(Grille& grille, int W, int H) {
    int nombreLignes = 0;
    int ligne = H - 1;

    while (ligne >= 0) {
        bool pleine = true;

        for (int colonne = 0; colonne < W; colonne++) {
            if (grille[ligne][colonne] != '#') {
                pleine = false;
                break;
            }
        }

        if (pleine) {
            nombreLignes++;

            // Faire descendre toutes les lignes du dessus
            for (int i = ligne; i > 0; i--) {
                grille[i] = grille[i - 1];
            }

            // Ajouter une ligne vide en haut
            grille[0] = string(W, '.');

            // Ne pas decrementer ligne :
            // la nouvelle ligne doit etre examinee.
        } else {
            ligne--;
        }
    }

    return nombreLignes;
}

// Calcule le nombre de trous et la hauteur de la grille
int calculerNote(const Grille& grille, int W, int H) {
    int trous = 0;
    int premiereLigneNonVide = H;

    for (int y = 0; y < H; y++) {
        bool ligneNonVide = false;

        for (int x = 0; x < W; x++) {
            if (grille[y][x] == '#') {
                ligneNonVide = true;
            }
        }

        if (ligneNonVide && premiereLigneNonVide == H) {
            premiereLigneNonVide = y;
        }
    }

    // Compter les trous sous n'importe quel bloc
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

    int hauteur = 0;

    if (premiereLigneNonVide < H) {
        hauteur = H - premiereLigneNonVide;
    }

    return trous + hauteur;
}

// Donne les points selon le nombre de lignes effacees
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

    for (int i = 0; i < H; i++) {
        cin >> grille[i];
    }

    int n;
    cin >> n;

    int totalLignes = 0;
    int score = 0;

    for (int numeroPiece = 1; numeroPiece <= n; numeroPiece++) {

        // Lire la piece originale
        vector<Cellule> pieceOriginale;

        for (int y = 0; y < 4; y++) {
            string ligne;
            cin >> ligne;

            for (int x = 0; x < 4; x++) {
                if (ligne[x] == 'X') {
                    pieceOriginale.push_back({x, y});
                }
            }
        }

        // Une piece vide ne peut pas etre posee
        if (pieceOriginale.empty()) {
            cout << "PIECE " << numeroPiece << " PERDU\n";
            break;
        }

        Resultat meilleur;

        vector<Cellule> piece = pieceOriginale;

        // Essayer les rotations dans l'ordre 0, 1, 2, 3
        for (int rotation = 0; rotation < 4; rotation++) {

            // Essayer les colonnes dans l'ordre -3 a W-1
            for (int x = -3; x <= W - 1; x++) {

                int y = -4;

                // Si la position initiale est invalide, passer
                if (collision(grille, piece, x, y, W, H)) {
                    continue;
                }

                // Faire descendre la piece
                while (!collision(grille, piece, x, y + 1, W, H)) {
                    y++;
                }

                // Refuser toute position depassant le plafond
                if (depassePlafond(piece, x, y)) {
                    continue;
                }

                // Creer une copie et poser la piece
                Grille nouvelleGrille =
                    poserPiece(grille, piece, x, y);

                // Supprimer les lignes pleines
                int lignesEffacees =
                    supprimerLignes(nouvelleGrille, W, H);

                // Calculer la note apres suppression
                int note =
                    calculerNote(nouvelleGrille, W, H);

                // Trouver la colonne la plus a gauche
                // contenant un bloc de la piece
                int minX = piece[0].first;

                for (const auto& cellule : piece) {
                    if (cellule.first < minX) {
                        minX = cellule.first;
                    }
                }

                int colonne = x + minX;

                // Strictement inferieur :
                // en cas d'egalite, garder la premiere position.
                if (!meilleur.valide || note < meilleur.note) {
                    meilleur.valide = true;
                    meilleur.rotation = rotation;
                    meilleur.colonne = colonne;
                    meilleur.lignes = lignesEffacees;
                    meilleur.note = note;
                    meilleur.grille = nouvelleGrille;
                }
            }

            // Passer a la rotation suivante
            piece = tourner(piece);
        }

        // Aucune position possible
        if (!meilleur.valide) {
            cout << "PIECE " << numeroPiece << " PERDU\n";
            break;
        }

        // Valider la meilleure position
        grille = meilleur.grille;

        totalLignes += meilleur.lignes;
        score += calculerScore(meilleur.lignes);

        cout << "PIECE " << numeroPiece
             << " ROTATION " << meilleur.rotation
             << " COLONNE " << meilleur.colonne
             << " LIGNES " << meilleur.lignes
             << " NOTE " << meilleur.note << "\n";
    }

    cout << "LIGNES " << totalLignes << "\n";
    cout << "SCORE " << score << "\n";

    return 0;
}
