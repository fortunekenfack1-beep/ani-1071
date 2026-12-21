#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    long long I, G;
    int p;

    cin >> I >> G >> p;

    // Lecture des hauteurs des plateformes.
    vector<long long> plateformes(p);

    for (int i = 0; i < p; i++) {
        cin >> plateformes[i];
    }

    int n;
    cin >> n;

    string touches;

    if (n > 0) {
        cin >> touches;
    }

    // État initial du personnage.
    long long hauteur = 0;
    long long vitesse = 0;

    bool pose = true;

    // Plus haute plateforme sur laquelle le personnage s'est posé.
    long long plusHaute = 0;
    bool plateformeAtteinte = false;

    for (int pas = 1; pas <= n; pas++) {

        // Si le personnage est posé et appuie sur saut.
        if (touches[pas - 1] == '1' && pose) {
            vitesse = I;
            pose = false;
        }

        // Application de la gravité.
        vitesse -= G;

        // Mémoriser la hauteur avant le déplacement.
        long long ancienneHauteur = hauteur;

        // Calculer la nouvelle hauteur.
        hauteur += vitesse;

        pose = false;

        // Détection des plateformes uniquement en descente.
        if (vitesse < 0) {

            long long plateformeChoisie = 0;

            for (long long q : plateformes) {

                if (ancienneHauteur >= q && hauteur <= q) {

                    // Choisir la plateforme la plus haute.
                    plateformeChoisie = max(plateformeChoisie, q);
                }
            }

            if (plateformeChoisie > 0) {
                hauteur = plateformeChoisie;
                vitesse = 0;
                pose = true;

                if (!plateformeAtteinte || plateformeChoisie > plusHaute) {
                    plusHaute = plateformeChoisie;
                    plateformeAtteinte = true;
                }
            }
        }

        // Détection du sol.
        if (!pose && hauteur <= 0) {
            hauteur = 0;
            vitesse = 0;
            pose = true;
        }

        // Affichage du résultat de ce pas.
        cout << pas << " " << hauteur << " ";

        if (pose) {
            cout << "POSE\n";
        } else {
            cout << "AIR\n";
        }
    }

    // Affichage de la plus haute plateforme atteinte.
    if (plateformeAtteinte) {
        cout << "PLUS HAUTE " << plusHaute << "\n";
    } else {
        cout << "PLUS HAUTE AUCUNE\n";
    }

    return 0;
}
