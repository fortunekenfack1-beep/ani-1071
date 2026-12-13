
#include <iostream>
#include <set>
#include <string>
#include <vector>

std::set<std::string> lireFichiers() {
    int n = 0;
    std::cin >> n;
    std::set<std::string> fichier;
    for (int i = 0; i < n; i++) {
        std::string nom;
        std::cin >> nom;
        fichier.insert(nom);
    }
    return fichier;
}

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<std::string> demandee(n);
    for (auto& nom : demandee) std::cin >> nom;

    std::set<std::string> dossier = lireFichiers();
    std::set<std::string> path = lireFichiers();
    std::set<std::string> manquantes;

    for (const auto& nom : demandee) {
        std::cout << nom << " ";
        if (dossier.count(nom)) {
            std::cout << "DOSSIER\n";
        } else if (path.count(nom)) {
            std::cout << "PATH\n";
        } else {
            std::cout << "INTROUVABLE\n";
            manquantes.insert(nom);
        }
    }

    std::cout << "MANQUANTES " << manquantes.size() << "\n";
    std::cout << "VERDICT " << (manquantes.empty() ? "DEMARRE" : "0xC0000135") << "\n";

    return 0;
}
