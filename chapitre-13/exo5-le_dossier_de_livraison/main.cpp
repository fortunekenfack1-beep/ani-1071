


#include <iostream>
#include <set>
#include <string>

int main() {
    int n = 0;
    std::cin >> n;

    std::set<std::string> presentes;
    long long taille = 0;
    bool exeDebug = false;

    for (int i = 0; i < n; i++) {
        std::string nom, categorie;
        long long octets;
        int release;
        std::cin >> nom >> categorie >> octets >> release;

        presentes.insert(categorie);
        taille += octets;
        if (categorie == " EXE " && release == 0) {
            exeDebug = true;
        }
    }

    const std::string requise[] = {" EXE ", " DLL ", " DONNEE ", " MODE_EMPLOI "};
    int manquantes = 0;
    for (const auto& c:requise) {
        if (!presentes.count(c)) {
            std::cout << " MANQUE " << c << " \n ";
            manquantes++;
        }
    }

    std::cout << " TAILLE "<< taille << " \n ";
    std::cout << " MANQUANTES " << manquantes << " \n ";

    std::cout << " VERDICT ";
    if (manquantes > 0) {
        std::cout << " INCOMPLET\n ";
    } else if (exeDebug) {
        std::cout << " DEBUG\n ";
    } else {
        std::cout << " COMPLET\n ";
    }

    return 0;
}
