
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <string>
#include <limits>
#include <algorithm>

using namespace std;

struct Etat {
    double x;
    double y;
    double vitesse;
    int score;
};

enum Direction {
    DROITE,
    GAUCHE,
    HAUT,
    BAS
};

struct Entree {
    Direction direction;
};

const int NOMBRE_PAS = 4000;
const int PAS_PERTURBATION = 40;

const double VITESSE_INITIALE = 0.01;
//const double PETITE_ERREUR = 0.000000026;
const double SEUIL_VISIBLE = 1.0/30.0;

// Etat initial identique pour toutes les executions
Etat creerEtatInitial() {
    return {0.0, 0.0, VITESSE_INITIALE, 0};
}

// Enregistrer les entrees de la partie
vector<Entree> enregistrerEntrees() {
    vector<Entree> entrees;
const Direction direction[] = {
    DROITE , DROITE, BAS, BAS, 
    GAUCHE, GAUCHE, HAUT, DROITE,
    BAS,GAUCHE,HAUT,HAUT
};
const int nombreDirections = 12;
for(int i= 0 ; i< NOMBRE_PAS;i++){
    Entree e ;
    e.direction = direction[ i % nombreDirections];
    entrees.push_back(e) ;
}
   
    return entrees;
}

// Appliquer une entree au jeu
void appliquerEntree(Etat& etat, const Entree& entree) {
    switch (entree.direction) {
        case DROITE:
            etat.x += etat.vitesse;
            break;

        case GAUCHE:
            etat.x -= etat.vitesse;
            break;

        case HAUT:
            etat.y -= etat.vitesse;
            break;

        case BAS:
            etat.y += etat.vitesse;
            break;
    }

    // Un point est gagne tous les 10 unites parcourues
    etat.score = static_cast<int>(etat.x / 10.0);
}
bool memeEtats(const Etat& a , const Etat& b) {
    return a.x == b.x &&
           a.y == b.y &&
           a.vitesse == b.vitesse &&
           a.score == b.score ;
}

// Creer une image PPM de la partie
void creerCapture(const Etat& etat) {
    const int largeur = 800;
    const int hauteur = 200;

    ofstream image("avant.ppm");

    image << "P3\n";
    image << largeur << " " << hauteur << "\n";
    image << "255\n";

    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            int r = 0, g = 0, b = 0;

            // Sol du couloir
            if (y >= 90 && y <= 110) {
                r = 30;
                g = 30;
                b = 90;
            }

            // Position du personnage dans le couloir
            int position = static_cast<int>(
                fmod(fabs(etat.x * 30.0), 760.0)
            ) + 20;

            int dx = x - position;
            int dy = y - 100;

            if (dx * dx + dy * dy <= 18 * 18) {
                r = 255;
                g = 220;
                b = 0;
            }

            image << r << " " << g << " " << b << "\n";
        }
    }

    image.close();
}

// Rejouer normalement et comparer chaque pas
void rejeuNormal(
    const vector<Entree>& entrees,
    ofstream& journal
) {
    Etat original = creerEtatInitial();
    Etat rejeu = creerEtatInitial();

    journal << fixed << setprecision(10);

    for (int i = 0; i < static_cast<int>(entrees.size()); i++) {
        // Partie originale
        appliquerEntree(original, entrees[i]);

        // Rejeu des memes entrees
        appliquerEntree(rejeu, entrees[i]);
bool identiques = memeEtats(original , rejeu) ;

        journal << "pas : " << i + 1
                << ", original x : " << original.x
                << ", rejeu x : " << rejeu.x
                << ", etats identiques : " << (identiques ? "oui" : "non")
                << "\n";

        // Capturer le rejeu pendant son execution
        if (i + 1 == 200) {
            creerCapture(rejeu);
        }
    }
}

// Introduire une petite divergence
void mesurerDivergence(
    const vector<Entree>& entrees,
    ofstream& fichier
) {
    Etat original = creerEtatInitial();
    Etat rejeu = creerEtatInitial();

    int premierPasDivergent = 0;
    int pasVisible = 0;
    double ecartPremier = 0.0;

    for (int i = 0; i < static_cast<int>(entrees.size()); i++) {
        int pas = i + 1;

        appliquerEntree(original, entrees[i]);

        // Une modification minuscule au pas 40
        if (pas == PAS_PERTURBATION) {
            rejeu.vitesse = std::nextafter(
            rejeu.vitesse,
            std::numeric_limits<double> ::infinity());
        }

        appliquerEntree(rejeu, entrees[i]);

        double ecart = fabs(original.x - rejeu.x);

        if (premierPasDivergent == 0 && ecart > 0.0) {
            premierPasDivergent = pas;
            ecartPremier = ecart;
        }

        if (pasVisible == 0 && ecart >= SEUIL_VISIBLE) {
            pasVisible = pas;
        }
    }

    fichier << fixed << setprecision(12);

    fichier << "premier pas divergent : "
            << premierPasDivergent << "\n";

    fichier << "pas ou ca se voit : "
            << pasVisible << "\n";

    fichier << "ecart au premier : "
            << ecartPremier << "\n";
}

int main() {
    // 1. Enregistrer les entrees
    vector<Entree> entrees = enregistrerEntrees();

    // 2. Rejouer et comparer chaque pas
    ofstream journal("journal.txt");

    if (!journal) {
        cerr << "Impossible de creer journal.txt\n";
        return 1;
    }

    rejeuNormal(entrees, journal);
    journal.close();

    // 3. Rejouer avec une petite divergence
    ofstream divergence("divergence.txt");

    if (!divergence) {
        cerr << "Impossible de creer divergence.txt\n";
        return 1;
    }

    mesurerDivergence(entrees, divergence);
    divergence.close();

    cout << "Rejeu termine.\n";
    cout << "Journal, divergence et capture crees.\n";

    return 0;
}
