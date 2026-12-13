
#include <iostream>
#include <string>

int main() {
    long long pause = 0;
    int n = 0;
    std::cin >> pause >> n;

    long long dernier = 0;
    int valables = 0;
 int okValables = 0;

    for (int i = 0; i < n; i++) {
        long long instant;
        std::string resultat;
        std::cin >> instant >> resultat;

        bool valable = (valables == 0) || (instant - dernier >= pause);
        if (valable) {
            dernier = instant;
            valables++;
            if (resultat == " OK ") okValables++;
        }

        std::cout << i + 1 << "  " << instant << " "<< (valable? " VALABLE": " TROP TOT ") << "\n" ;
    }

    std::cout << " VALABLES "<< valables << " \n ";
    std::cout << " OK VALABLES" << okValables << " \n ";
    std::cout << " VERDICT"<< (okValables == valables? " STABLE": " INSTABLE ") <<" \n";

    return 0;
}
