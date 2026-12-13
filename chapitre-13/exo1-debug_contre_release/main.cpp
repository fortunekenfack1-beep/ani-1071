
#include <iostream>
#include <string>

int main() {
    int n = 0;
    std::cin >> n;

    long long ecartTotal = 0;
    int aMesure = 0;

    for (int i = 0; i < n; i++) {
        std::string nom;
        long long taillD, tailR, vitesseD, vitesseR;
        std::cin >> nom >> taillD >> tailR >> vitesseD >> vitesseR;

        long long ecart = taillD - tailR;
        ecartTotal += ecart;

        long long rapportTaille = 0;
        if (taillD != 0 && tailR != 0) {
            rapportTaille = taillD * 100 / tailR;
        }

        long long rapportVitesse = 0;
        if (vitesseD != 0) {
            rapportVitesse = vitesseR * 100 / vitesseD;
        }

        if (rapportVitesse != 100) {
            aMesure++;
        }

        std::cout << nom << " " << ecart << " "
                  << rapportTaille << " " << rapportVitesse << "\n";
    }

    std::cout << "ECART TOTAL " << ecartTotal << "\n";
    std::cout << "A MESURER EN RELEASE " << aMesure << "\n";

    return 0;
}
