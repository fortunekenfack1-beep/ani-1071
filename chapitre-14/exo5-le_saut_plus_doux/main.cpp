

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

// Simule un scenario de saut
void simuler(
    int I,
    int G,
    const string &nom,
    const string &touches,
    int &hauteurMax,
    int &nombreSauts
) {
    int hauteur = 0;
    int vitesse = 0;

    bool pose = true;

    hauteurMax = 0;
    nombreSauts = 0;

    // Parcours de chaque pas
    for (char touche : touches) {

        // Si le personnage est pose et appuie sur saut
        if (touche == '1' && pose) {
            vitesse = I;
            nombreSauts++;
            pose = false;
        }

        // Si le joueur relache pendant la montee
        else if (touche == '0' && vitesse > 0) {
            vitesse /= 2;
        }

        // Application de la gravite
        vitesse -= G;

        // Mise a jour de la hauteur
        hauteur += vitesse;

        // Verification du contact avec le sol
        if (hauteur <= 0) {
            hauteur = 0;
            vitesse = 0;
            pose = true;
        } else {
            pose = false;
        }

        // Conservation de la hauteur maximale
        hauteurMax = max(hauteurMax, hauteur);
    }
}

int main() {
    int I, G, n;
    cin >> I >> G >> n;

    string meilleurNom = "";
    int meilleureHauteur = -1;

    // Lecture et traitement des scenarios
    for (int i = 0; i < n; i++) {
        string nom, touches;
        cin >> nom >> touches;

        int hauteurMax = 0;
        int nombreSauts = 0;

        simuler(
            I,
            G,
            nom,
            touches,
            hauteurMax,
            nombreSauts
        );

        cout << nom
             << " HAUTEUR " << hauteurMax
             << " SAUTS " << nombreSauts << '\n';

        // On conserve le premier en cas d'egalite
        if (hauteurMax > meilleureHauteur) {
            meilleureHauteur = hauteurMax;
            meilleurNom = nom;
        }
    }

    // Affichage du meilleur scenario
    if (n == 0) {
        cout << "PLUS HAUT AUCUN\n";
    } else {
        cout << "PLUS HAUT " << meilleurNom << '\n';
    }

    return 0;
}




