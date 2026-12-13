#include <iostream>
#include <set>
#include <string>

std::string joindre(const std::string& base, const std::string& relatif) {
    if (!base.empty() && base.back() == '/') return base + relatif;
    return base + " / " + relatif;
}

int main() {
    std::string courant, exe;
    std::cin >> courant >> exe;

    int f = 0;
    std::cin >> f;
    std::set<std::string> fichiers;
    for (int i = 0; i < f; i++) {
        std::string chemin;
        std::cin >> chemin;
        fichiers.insert(chemin);
    }

    int r = 0;
    std::cin >> r;
    int trouves = 0;
    int depuisExe = 0;

    for (int i = 0; i < r; i++) {
        std::string relatifs;
        std::cin >> relatifs;

        std::string complet = joindre(courant, relatifs);
        bool present = fichiers.count(complet) > 0;
        if (present) trouves++;
        if (fichiers.count(joindre(exe, relatifs))) depuisExe++;

        std::cout << complet << " " << (present? " TROUVE ": " ABSENT ") << "\n ";
    }

    std::cout << " TROUVES " << trouves << " \n ";
    std::cout << "ABSENTS "<< depuisExe << " \n ";

    return 0;
}
