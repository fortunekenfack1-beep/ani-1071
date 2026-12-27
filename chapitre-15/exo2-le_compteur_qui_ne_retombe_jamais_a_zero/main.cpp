

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Objet {
    string nom;
    long long compteur = 1;
};

int main() {

    int N;
    cin >> N;

    vector<Objet> objets;
    unordered_map<string, int> index;

    long long fuites = 0;
    long long perdus = 0;

    for (int i = 0; i < N; i++) {

        string commande;
        cin >> commande;

        if (commande == "CREER") {

            string a;
            cin >> a;

            // Vérifier si l'objet existe déjà
            if (index.find(a) == index.end()) {

                Objet nouvelObjet;
                nouvelObjet.nom = a;
                nouvelObjet.compteur = 1;

                index[a] = objets.size();
                objets.push_back(nouvelObjet);

            } else {

                // Une seconde création ajoute une référence
                objets[index[a]].compteur++;
            }
        }

        else if (commande == "TIENT" || commande == "LACHE") {

            string a, b;
            cin >> a >> b;

            // Les deux objets doivent exister
            if (index.find(a) != index.end() &&
                index.find(b) != index.end()) {

                int position = index[b];

                if (commande == "TIENT") {
                    objets[position].compteur++;
                }

                else {
                    if (objets[position].compteur > 0) {
                        objets[position].compteur--;
                    }
                }
            }
        }

        else if (commande == "SORT") {

            string a;
            cin >> a;

            // Vérifier si l'objet existe
            if (index.find(a) != index.end()) {

                int position = index[a];

                if (objets[position].compteur > 0) {
                    objets[position].compteur--;
                }
            }
        }
    }

    // Affichage des résultats
    for (const Objet& objet : objets) {

        cout << objet.nom << " "
             << objet.compteur << " ";

        if (objet.compteur == 0) {
            cout << "LIBERE";
        } else {
            cout << "FUITE";

            fuites++;
            perdus += objet.compteur;
        }

        cout << "\n";
    }

    // Affichage du bilan
    cout << "FUITES " << fuites << "\n";
    cout << "PERDUS " << perdus << "\n";

    return 0;
}
