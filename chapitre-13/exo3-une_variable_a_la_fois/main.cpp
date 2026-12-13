
#include <iostream>
#include <string>
#include <vector>

struct Essai {
    std::string nom, resultat;
    int difference = 0;
    int var = -1;
};

int main() {
    int v = 0;
    std::cin >> v;
    std::vector<std::string> variables(v), reference(v);
    for (auto& x : variables) std::cin >> x;
    for (auto& x : reference) std::cin >> x;

    int n = 0;
    std::cin >> n;
    std::vector<Essai> essais(n);
    bool aReference = false;
    std::string resultatReference;

    for (auto& e : essais) {
        std::cin >> e.nom;
        for (int j = 0; j < v; j++) {
            std::string valeur;
            std::cin >> valeur;
            if (valeur != reference[j]) {
                e.difference++;
                e.var = j;
            }
        }
        std::cin >> e.resultat;

        if (e.difference == 0 && !aReference) {
            aReference = true;
            resultatReference = e.resultat;
        }
    }

    int concluant = 0;
    std::string cause = "aucune";

    for (const auto& e : essais) {
        std::cout << e.nom << " " << e.difference << " ";
        if (e.difference == 0) {
            std::cout << "REFERENCE\n";
        } else if (e.difference == 1 && aReference) {
            std::cout << "CONCLUANT\n";
            concluant++;
            if (cause == "aucune" && e.resultat != resultatReference) {
                cause = variables[e.var];
            }
        } else {
            std::cout << "INUTILISABLE\n";
        }
    }

    std::cout << "CONCLUANTS " << concluant << "\n";
    std::cout << "CAUSE " << cause << "\n";

    return 0;
}
