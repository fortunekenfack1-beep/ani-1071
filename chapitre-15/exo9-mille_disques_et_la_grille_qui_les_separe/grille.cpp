#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <random>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>

using namespace std;
using namespace chrono;

struct Disque {
    double x;
    double y;
    double rayon;
};

using Paire = pair<int, int>;
using Cellule = pair<int, int>;

const double RAYON = 5.0;
const double TAILLE_CASE = 2.0 * RAYON;

bool collision(const Disque& a, const Disque& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;

    double distanceCarree = dx * dx + dy * dy;
    double sommeRayons = a.rayon + b.rayon;

    return distanceCarree <= sommeRayons * sommeRayons;
}

// Methode naive : tester chaque paire une seule fois
set<Paire> methodeNaive(
    const vector<Disque>& disques,
    long long& nombreTests,
    long long& tempsUs
) {
    set<Paire> collisions;

    nombreTests = 0;

    auto debut = steady_clock::now();

    int n = static_cast<int>(disques.size());

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            nombreTests++;

            if (collision(disques[i], disques[j])) {
                collisions.insert({i, j});
            }
        }
    }

    auto fin = steady_clock::now();

    tempsUs = duration_cast<microseconds>(
        fin - debut
    ).count();

    return collisions;
}

// Methode avec grille spatiale
set<Paire> methodeGrille(
    const vector<Disque>& disques,
    long long& nombreTests,
    long long& tempsUs
) {
    map<Cellule, vector<int>> grille;
    set<Paire> collisions;

    nombreTests = 0;

    auto debut = steady_clock::now();

    int n = static_cast<int>(disques.size());

    // Placer chaque disque dans sa case
    for (int i = 0; i < n; i++) {
        int cx = static_cast<int>(
            floor(disques[i].x / TAILLE_CASE)
        );

        int cy = static_cast<int>(
            floor(disques[i].y / TAILLE_CASE)
        );

        grille[{cx, cy}].push_back(i);
    }

    // Tester la case du disque et ses huit voisines
    for (int i = 0; i < n; i++) {
        int cx = static_cast<int>(
            floor(disques[i].x / TAILLE_CASE)
        );

        int cy = static_cast<int>(
            floor(disques[i].y / TAILLE_CASE)
        );

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {

                Cellule voisine = {cx + dx, cy + dy};

                auto it = grille.find(voisine);

                if (it == grille.end()) {
                    continue;
                }

                for (int j : it->second) {
                    // Chaque paire est testee une seule fois
                    if (j <= i) {
                        continue;
                    }

                    nombreTests++;

                    if (collision(disques[i], disques[j])) {
                        collisions.insert({i, j});
                    }
                }
            }
        }
    }

    auto fin = steady_clock::now();

    tempsUs = duration_cast<microseconds>(
        fin - debut
    ).count();

    return collisions;
}

// Generer des positions reproductibles
vector<Disque> genererDisques(int n) {
    vector<Disque> disques;

    mt19937 generateur(42);

    uniform_real_distribution<double> position(0.0, 4000.0);

    for (int i = 0; i < n; i++) {
        Disque d;

        d.x = position(generateur);
        d.y = position(generateur);
        d.rayon = RAYON;

        disques.push_back(d);
    }

    return disques;
}

int main() {
    ofstream fichier("mesures.txt");

    if (!fichier) {
        cerr << "Impossible d'ouvrir mesures.txt\n";
        return 1;
    }

    vector<int> tailles = {100, 200, 400, 800, 1600};

    for (int n : tailles) {
        vector<Disque> disques = genererDisques(n);

        long long testsNaif, tempsNaif;
        long long testsGrille, tempsGrille;

        set<Paire> resultatsNaifs =
            methodeNaive(disques, testsNaif, tempsNaif);

        set<Paire> resultatsGrille =
            methodeGrille(disques, testsGrille, tempsGrille);

        if (resultatsNaifs != resultatsGrille) {
            cerr << "ERREUR : collisions differentes pour "
                 << n << " disques.\n";
            fichier.close();
            return 1;
        }

        fichier << "disques : " << n
                << ", naif tests : " << testsNaif
                << ", grille tests : " << testsGrille
                << ", naif us : " << tempsNaif
                << ", grille us : " << tempsGrille
                << "\n";
    }

    fichier.close();

    return 0;
}