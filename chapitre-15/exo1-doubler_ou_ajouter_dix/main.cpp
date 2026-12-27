#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Resultat {
    string nom;
    long long agrandissements = 0;
    long long copies = 0;
    long long capaciteFinale = 0;
};

Resultat simuler(long long insertions, long long capaciteInitiale,
                 string regle, long long k = 0) {

    Resultat resultat;

    resultat.nom = regle;

    if (regle == "PAS") {
        resultat.nom += to_string(k);
    }

    long long capacite = capaciteInitiale;
    long long elements = 0;

    for (long long i = 0; i < insertions; i++) {

        // Vérifier si le tableau est plein
        if (elements == capacite) {

            // Le pas nul ne permet aucun agrandissement
            if (regle == "PAS" && k == 0) {
                break;
            }

            // Compter les éléments réellement recopiés
            resultat.copies += elements;

            // Compter l'agrandissement
            resultat.agrandissements++;

            // Appliquer la règle de croissance
            if (regle == "DOUBLE") {

                if (capacite == 0) {
                    capacite = 1;
                } else {
                    capacite *= 2;
                }

            } else {
                capacite += k;
            }
        }

        // Effectuer l'insertion
        elements++;
    }

    resultat.capaciteFinale = capacite;

    return resultat;
}

int main() {

    long long insertions, capaciteInitiale;
    cin >> insertions >> capaciteInitiale;

    int N;
    cin >> N;

    vector<Resultat> resultats;

    long long plusPetit = -1;
    long long plusGrand = 0;

    for (int i = 0; i < N; i++) {

        string regle;
        cin >> regle;

        long long k = 0;

        if (regle == "PAS") {
            cin >> k;
        }

        Resultat r = simuler(insertions, capaciteInitiale, regle, k);

        resultats.push_back(r);

        if (plusPetit == -1 || r.copies < plusPetit) {
            plusPetit = r.copies;
        }

        if (r.copies > plusGrand) {
            plusGrand = r.copies;
        }
    }

    // Affichage des résultats
    for (const Resultat& r : resultats) {

        cout << r.nom << " "
             << r.agrandissements << " "
             << r.copies << " "
             << r.capaciteFinale << "\n";
    }

    cout << "MOINS DE COPIES " << plusPetit << "\n";

    long long rapport = 0;

    if (plusPetit != 0 && plusPetit != -1) {
        rapport = (plusGrand * 100) / plusPetit;
    }

    cout << "RAPPORT " << rapport << "\n";

    return 0;
}