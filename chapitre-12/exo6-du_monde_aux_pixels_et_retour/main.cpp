#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    long long largeurMonde, largeurEcran;
    int n;
    if (!(cin >> largeurMonde >> largeurEcran)) return 0;
    cin >> n;

    int exacts = 0;
    long long ecartMax = 0;

    for (int i = 0; i < n; ++i) {
        long long monde;
        cin >> monde;

        long long pixel = 0;
        long long retour = 0;

        if (largeurEcran != 0 && largeurMonde != 0) {
            pixel = monde * largeurEcran / largeurMonde;
            retour = pixel * largeurMonde / largeurEcran;
        }

        long long ecart = llabs(monde - retour);
        if (ecart == 0) ++exacts;
        if (ecart > ecartMax) ecartMax = ecart;

        cout << pixel << " " << retour << " " << ecart << "\n";
    }

    cout << "EXACTS " << exacts << "\n";
    cout << "ECART MAX " << ecartMax << "\n";
    return 0;
}
