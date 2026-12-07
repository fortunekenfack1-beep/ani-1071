#pragma once
#include <vector>

// Unites du monde uniquement. Aucun pixel ici.
struct Partie {
    long long largeur;
    long long hauteurBriques;
    std::vector<long long> briques;
    std::vector<bool> cassee;
    long long x, y, vx, vy;
    long long score;
    int rebonds;

    Partie(long long largeur, long long hauteurBriques,
           const std::vector<long long>& briques,
           long long x, long long y, long long vx, long long vy);

    void avancer();   // un tour de regles
    int restantes() const;
};
