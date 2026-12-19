
#include <iostream>
#include <string>

using namespace std;

// Conversion par troncature vers zero
int tronquer(int p) {
    return p / 1000;
}

// Conversion par plancher
int plancher(int p) {
    int resultat = p / 1000;

    // En C++, la division tronque vers zero.
    // Il faut corriger le resultat pour les negatifs non divisibles par 1000.
    if (p < 0 && p % 1000 != 0) {
        resultat--;
    }

    return resultat;
}

// Simulation du deplacement du personnage
void simuler(
    const string &couloir,
    int xDepart,
    int demi,
    int v,
    int n,
    bool utiliserPlancher
) {
    int x = xDepart;
    int sortieMax = 0;
    int arrets = 0;

    for (int i = 0; i < n; i++) {

        // Deplacement vers la gauche
        x -= v;

        // Calcul du bord gauche
        int bord = x - demi;

        // Conversion de la position en colonne
        int colonne;

        if (utiliserPlancher) {
            colonne = plancher(bord);
        } else {
            colonne = tronquer(bord);
        }

        // Verification du mur
        bool mur = (
            colonne < 0 ||
            colonne >= (int)couloir.length() ||
            couloir[colonne] == '#'
        );

        if (mur) {
            // Le personnage est repousse juste apres le mur
            x = (colonne + 1) * 1000 + demi;
            arrets++;
        }

        // Mesure de la sortie
        bord = x - demi;

        if (bord < 0) {
            int sortie = -bord;

            if (sortie > sortieMax) {
                sortieMax = sortie;
            }
        }
    }

    // Affichage du resultat
    if (utiliserPlancher) {
        cout << "PLANCHER ";
    } else {
        cout << "TRONQUE ";
    }

    cout << x
         << " SORTIE " << sortieMax
         << " ARRETS " << arrets << '\n';
}

int main() {
    string couloir;

    cin >> couloir;

    int x, demi, v, n;
    cin >> x >> demi >> v >> n;

    // Premier calcul : troncature
    simuler(couloir, x, demi, v, n, false);

    // Deuxieme calcul : plancher
    // On repart toujours de la position initiale
    simuler(couloir, x, demi, v, n, true);

    return 0;
}


