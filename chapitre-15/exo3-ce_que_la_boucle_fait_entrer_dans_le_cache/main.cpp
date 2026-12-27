#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {

    long long elements;
    long long ligneCache;

    cin >> elements >> ligneCache;

    // Lire les champs déclarés
    int C;
    cin >> C;

    unordered_map<string, long long> champs;

    long long tailleElement = 0;

    for (int i = 0; i < C; i++) {

        string nom;
        long long taille;

        cin >> nom >> taille;

        champs[nom] = taille;
        tailleElement += taille;
    }

    // Lire le nombre de boucles
    int L;
    cin >> L;

    long long totalStructure = 0;
    long long totalParallele = 0;

    for (int i = 1; i <= L; i++) {

        string nomChamp;
        long long tailleUtile = 0;

        // Lire les champs utilisés par la boucle
        string ligne;
        getline(cin >> ws, ligne);

        // Traiter les noms de champs
        size_t debut = 0;

        while (debut < ligne.size()) {

            size_t fin = ligne.find(' ', debut);

            if (fin == string::npos) {
                fin = ligne.size();
            }

            nomChamp = ligne.substr(debut, fin - debut);

            // Vérifier si le champ existe
            auto it = champs.find(nomChamp);

            if (it != champs.end()) {
                tailleUtile += it->second;
            }

            debut = fin + 1;
        }

        // Calculer les octets utiles
        long long utiles = elements * tailleUtile;

        // Tableau de structures
        long long structure = elements * tailleElement;

        // Tableaux parallèles
        long long parallele = utiles;

        // Calcul du rapport
        long long rapport = 0;

        if (parallele != 0) {
            rapport = (structure * 100) / parallele;
        }

        // Afficher les résultats de la boucle
        cout << i << " "
             << utiles << " "
             << structure << " "
             << parallele << " "
             << rapport << "\n";

        totalStructure += structure;
        totalParallele += parallele;
    }

    // Afficher les bilans
    cout << "STRUCTURE " << totalStructure << "\n";
    cout << "PARALLELE " << totalParallele << "\n";

    return 0;
}