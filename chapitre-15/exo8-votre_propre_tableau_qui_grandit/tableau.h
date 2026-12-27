#pragma once

#include <stdexcept>

class Tableau {
private:
    int* donnees;
    int nombre;
    int capaciteMax;

    long long copies;
    long long agrandissements;

    bool regleDouble;

    void agrandir(int nouvelleCapacite) {
        int* nouveau = new int[nouvelleCapacite];

        for (int i = 0; i < nombre; i++) {
            nouveau[i] = donnees[i];
            copies++;
        }

        delete[] donnees;
        donnees = nouveau;
        capaciteMax = nouvelleCapacite;
    }

public:
    // Constructeur
    Tableau(bool doubler = true) {
        donnees = new int[1];
        nombre = 0;
        capaciteMax = 1;
        copies = 0;
        agrandissements = 0;
        regleDouble = doubler;
    }

    // Constructeur de copie
    Tableau(const Tableau& autre) {
        nombre = autre.nombre;
        capaciteMax = autre.capaciteMax;
        regleDouble = autre.regleDouble;

        copies = autre.nombre;
        agrandissements = 0;

        donnees = new int[capaciteMax];

        for (int i = 0; i < nombre; i++) {
            donnees[i] = autre.donnees[i];
        }
    }

    // Opérateur d'affectation
    Tableau& operator=(const Tableau& autre) {
        if (this != &autre) {
            int* nouveau = new int[autre.capaciteMax];

            for (int i = 0; i < autre.nombre; i++) {
                nouveau[i] = autre.donnees[i];
            }

            delete[] donnees;

            donnees = nouveau;
            nombre = autre.nombre;
            capaciteMax = autre.capaciteMax;
            regleDouble = autre.regleDouble;

            copies += autre.nombre;
        }

        return *this;
    }

    // Destructeur
    ~Tableau() {
        delete[] donnees;
    }

    // Ajouter un entier
    void ajouter(int valeur) {
        if (nombre == capaciteMax) {
            int nouvelleCapacite;

            if (regleDouble) {
                nouvelleCapacite = capaciteMax * 2;
            } else {
                nouvelleCapacite = capaciteMax + 10;
            }

            agrandir(nouvelleCapacite);
            agrandissements++;
        }

        donnees[nombre] = valeur;
        nombre++;
    }

    // Lire un élément
    int lire(int position) const {
        if (position < 0 || position >= nombre) {
            throw std::out_of_range("Position invalide");
        }

        return donnees[position];
    }

    // Taille actuelle
    int taille() const {
        return nombre;
    }

    // Capacité actuelle
    int capacite() const {
        return capaciteMax;
    }

    // Vider le tableau sans libérer sa mémoire
    void vider() {
        nombre = 0;
    }

    // Nombre total d'éléments recopiés
    long long nombreDeCopies() const {
        return copies;
    }

    // Nombre d'agrandissements
    long long nombreAgrandissements() const {
        return agrandissements;
    }
};