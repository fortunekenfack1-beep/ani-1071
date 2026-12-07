

#include <iostream>
#include <vector>

using namespace std;

int main() {
    long long largeur, hauteurBriques;
    int nb;
    if (!(cin >> largeur >> hauteurBriques)) return 0;
    cin >> nb;

    vector<long long> briques(nb);
    vector<bool> cassee (nb, false);
    for (int i = 0; i < nb; ++i) cin >>briques[i];

    long long x, y, vx, vy;
    int tours;
    cin >> x >> y >>vx >>vy;
    cin >> tours;

    int restantes = nb;
    int rebonds = 0;
    long long score = 0;

    for (int t = 1; t <= tours; ++t) {
        // 1. La balle avance avant tout test
        x += vx;
        y += vy;

        // 2. Rebond sur les bords gauche/droit (un seul test sur x)
        if (x < 0 || x > largeur) {
            vx = -vx;
            ++rebonds;
        }

        // 3. Brique : test sur la position après l’avancée
        if (y == hauteurBriques) {
            for (int i = 0; i < nb; ++i) {
                if (!cassee[i] && briques[i] == x) {
                    cassee[i] = true;
                    --restantes;
                    score += 10;
                    vy = -vy;
                    break;
                }
            }
        }

        cout << t << " " << x << " " << y << " " << score << "\n";
    }

    cout <<"BRIQUES " << restantes << "\n";
    cout << "REBONDS " << rebonds << "\n";
    cout << "SCORE " << score << "\n";
    return  0;
}

