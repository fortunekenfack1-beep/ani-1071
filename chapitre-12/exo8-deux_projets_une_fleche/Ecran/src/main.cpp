#include "partie.h"

// La conversion monde -> pixels vit ici, cote ecran uniquement.
static long long versPixels(long long monde, long long largeurMonde, long long largeurEcran) {
    return monde * largeurEcran / largeurMonde;
}

int main() {
    Partie p(1000, 300, {200, 400, 600}, 400, 0, 0, 50);
    const long long largeurEcran = 800;

    for (int t = 0; t < 10; ++t) {
        p.avancer();
        long long px = versPixels(p.x, p.largeur, largeurEcran);
        long long py = versPixels(p.y, p.largeur, largeurEcran);
        // TODO : dessiner la balle en (px, py) avec NKCanvas,
        // comme dans tes exercices precedents (fenetre + boucle).
        (void)px; (void)py;
    }
    return 0;
}
