


#include <iostream>
#include <map>
#include <utility>

using namespace std;

int main() {

    long long largeur, hauteur, cote;
    cin >> largeur >> hauteur >> cote;

    int N;
    cin >> N;

    // Chaque case est identifiée par sa colonne et sa ligne
    // La map trie automatiquement les cases
    // d'abord par colonne, puis par ligne.
    map<pair<long long, long long>, long long> grille;

    for (int i = 0; i < N; i++) {

        long long x, y;
        cin >> x >> y;

        long long colonne = 0;
        long long ligne = 0;

        // Calcul de la position dans la grille
        if (cote != 0) {
            colonne = x / cote;
            ligne = y / cote;
        }

        // Ajouter un disque dans sa case
        grille[{colonne, ligne}]++;
    }

    // Calcul du nombre de tests naïfs
    long long naif = (long long)N * (N - 1) / 2;

    long long testsGrille = 0;

    // Affichage des cases occupées
    for (const auto& caseGrille : grille) {

        long long colonne = caseGrille.first.first;
        long long ligne = caseGrille.first.second;
        long long nombreDisques = caseGrille.second;

        // Nombre de paires dans cette case
        long long tests =
            nombreDisques * (nombreDisques - 1) / 2;

        testsGrille += tests;

        cout << "case "
             << colonne << " "
             << ligne << " "
             << nombreDisques << " "
             << tests << "\n";
    }

    // Calcul des tests économisés
    long long epargnes = naif - testsGrille;

    // Affichage du bilan
    cout << "NAIF " << naif << "\n";
    cout << "GRILLE " << testsGrille << "\n";
    cout << "EPARGNES " << epargnes << "\n";

    return 0;
}