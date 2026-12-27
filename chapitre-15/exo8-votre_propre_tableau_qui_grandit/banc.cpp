
#include <iostream>
#include <fstream>
#include "tableau.h"

using namespace std;

void mesurer(const string& nomRegle, bool doubler, ofstream& fichier) {
    Tableau tableau(doubler);

    const int N = 10000;

    for (int i = 0; i < N; i++) {
        tableau.ajouter(i);
    }

    fichier << "regle : " << nomRegle
            << ", insertions : " << N
            << ", agrandissements : "
            << tableau.nombreAgrandissements()
            << ", copies : "
            << tableau.nombreDeCopies()
            << "\n";
}

int main() {
    ofstream fichier("mesures.txt");

    if (!fichier) {
        cerr << "Erreur : impossible de creer mesures.txt\n";
        return 1;
    }

    mesurer("double", true, fichier);
    mesurer("pas de dix", false, fichier);

    fichier.close();

    cout << "Mesures effectuees avec succes.\n";

    return 0;
}
