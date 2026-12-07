#include "partie.h"

Partie::Partie(long long l, long long h, const std::vector<long long>& b,
               long long px, long long py, long long pvx, long long pvy)
    : largeur(l), hauteurBriques(h), briques(b), cassee(b.size(), false),
      x(px), y(py), vx(pvx), vy(pvy), score(0), rebonds(0) {}

void Partie::avancer() {
    x += vx;
    y += vy;

    if (x < 0 || x > largeur) {
        vx = -vx;
        ++rebonds;
    }

    if (y == hauteurBriques) {
        for (size_t i = 0; i < briques.size(); ++i) {
            if (!cassee[i] && briques[i] == x) {
                cassee[i] = true;
                score += 10;
                vy = -vy;
                break;
            }
        }
    }
}

int Partie::restantes() const {
    int k = 0;
    for (size_t i = 0; i < cassee.size(); ++i)
        if (!cassee[i]) ++k;
    return k;
}


