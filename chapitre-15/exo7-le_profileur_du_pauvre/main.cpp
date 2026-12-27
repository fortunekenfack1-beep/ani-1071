


#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Bloc {
    string nom;
    long long appels = 0;
    long long total = 0;
    int ordre = 0;
};

int main() {

    int N;
    cin >> N;

    vector<Bloc> blocs;
    unordered_map<string, int> index;

    long long totalGeneral = 0;

    // Lire et regrouper les mesures
    for (int i = 0; i < N; i++) {

        string nom;
        long long duree;

        cin >> nom >> duree;

        totalGeneral += duree;

        // Vérifier si le bloc existe déjà
        auto it = index.find(nom);

        if (it == index.end()) {

            Bloc nouveauBloc;

            nouveauBloc.nom = nom;
            nouveauBloc.appels = 1;
            nouveauBloc.total = duree;
            nouveauBloc.ordre = i;

            index[nom] = blocs.size();

            blocs.push_back(nouveauBloc);

        } else {

            int position = it->second;

            blocs[position].appels++;
            blocs[position].total += duree;
        }
    }

    // Trier par temps total décroissant
    // En cas d'égalité, conserver l'ordre de rencontre
    sort(blocs.begin(), blocs.end(),
         [](const Bloc& a, const Bloc& b) {

             if (a.total != b.total) {
                 return a.total > b.total;
             }

             return a.ordre < b.ordre;
         });

    long long totalTete = 0;

    // Afficher les cinq blocs les plus coûteux
    int limite = min(5, (int)blocs.size());

    for (int i = 0; i < limite; i++) {

        const Bloc& b = blocs[i];

        long long moyenne = 0;
        long long part = 0;

        if (b.appels != 0) {
            moyenne = b.total / b.appels;
        }

        if (totalGeneral != 0) {
            part = (b.total * 100) / totalGeneral;
        }

        totalTete += b.total;

        cout << b.nom << " "
             << b.appels << " "
             << b.total << " "
             << moyenne << " "
             << part << "\n";
    }

    // Calcul de la part des cinq premiers
    long long tete = 0;

    if (totalGeneral != 0) {
        tete = (totalTete * 100) / totalGeneral;
    }

    // Affichage du bilan
    cout << "TOTAL " << totalGeneral << "\n";
    cout << "TETE " << tete << "\n";

    return 0;
}