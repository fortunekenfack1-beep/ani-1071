
#include <iostream>
#include <set>
#include <string>

int main() {
    std::string repertoire;
    int pathCompilateur = 0;
    std::cin >> repertoire >> pathCompilateur;

    int n = 0;
    std::cin >> n;
    std::set<std::string> fichiers, categories;
    for (int i = 0; i < n; i++) {
        std::string nom, categorie;
        std::cin >> nom >> categorie;
        fichiers.insert(nom);
        categories.insert(categorie);
    }

    int b = 0;
    std::cin >> b;
    int biblio = 0;
    for (int i = 0; i < b; i++) {
        std::string nom;
        std::cin >> nom;
        if (!fichiers.count(nom) && pathCompilateur == 0) biblio++;
    }

    int r = 0;
    std::cin >>r ;
    int ressources = 0;
    for (int i = 0; i < r; i++) {
        std::string chemin;
        std::cin >> chemin;
        if (!fichiers.count(chemin)) ressources++;
    }

    int catManquantes = 4 - static_cast<int>(categories.size());

    std::cout << " CATEGORIES "<< catManquantes << " \n ";
    std::cout << " BIBLIOTHEQUES "<< biblio << " \n ";
    std::cout << " RESSOURCES " << ressources << " \n ";

    std::cout << " VERDICT ";
    if (catManquantes > 0) std::cout << " CATEGORIES\n ";
    else if (biblio > 0) std::cout << " BIBLIOTHEQUES\n ";
    else if (ressources > 0) std::cout << " RESSOURCES\n ";
    else std::cout << " LIVRABLE\n ";

    return 0;
}
