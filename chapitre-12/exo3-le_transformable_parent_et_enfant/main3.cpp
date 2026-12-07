#include<iostream>
#include <string>
#include <map>

using namespace std;

struct Noeud {
    long long x;
    long long y;
    long long echelle;
};

int main() {
    int n;
    if (!(cin >> n)) return 0;

    map<string, Noeud> monde;
    int racines = 0;

    for (int i = 0; i < n; ++i) {
        string nom, parent;
        long long lx, ly, le;
        cin >> nom >> parent >> lx >> ly >> le;

        Noeud w;
        auto it = (parent == "-") ? monde.end() : monde.find(parent);

        if (it == monde.end()) {
            // racine (sans parent, ou parent non déclaré)
            w.x = lx;
            w.y = ly;
            w.echelle = le;
            ++racines;
        } else {
            const Noeud& p = it->second;
            w.echelle = p.echelle * le / 1000;
            w.x = p.x + p.echelle * lx / 1000;
            w.y = p.y + p.echelle * ly / 1000;
        }

        monde[nom] = w;
        cout << nom << " " << w.x <<" " << w.y << " " <<w.echelle << "\n";
    }

    cout <<"RACINES " << racines << "\n";
    return 0 ;
}
