#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int W, H;
    cin >> W >> H;

    // Lecture de la grille
    vector<string> grilles(H);

    for (int i = 0; i < H; i++) {
        cin >> grilles[i];
    }

    // Lecture de la palette
    char symboles[7];
    char couleurs[7];

    const string formes = "IOTSZJL";

    for (int i = 0; i < 7; i++) {
        cin >> symboles[i] >> couleurs[i];
    }

    int cases = 0;

    // Affichage de la grille avec la palette
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            char c = grilles[i][j];

            if (c == '.') {
                cout << '.';
            } else {
                for (int k = 0; k < 7; k++) {
                    if (c == symboles[k]) {
                        cout << couleurs[k];
                        break;
                    }
                }
                cases++;
            }
        }
        cout << '\n';
    }

    cout << "CASES " << cases << '\n';

    return 0;
}