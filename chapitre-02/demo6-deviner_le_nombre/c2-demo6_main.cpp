#include <iostream>
int main()
{
    // Initialisation du générateur aléatoire
    srand(time(0));
    
    // Génération du nombre secret entre 1 et 100
    int nombreSecret =rand()%100+1;
    int tentative =0;
    int proposition =0;
    
    std::cout << "=== LE JUSTE PRIX ===" << std::endl;
    std::cout << "J'ai choisi un nombre entre 1 et 100. Devinez-le !" << std::endl << std::endl;
    
    /* TODO: Ajouter la boucle de jeu ici*/
    for ( tentative=0; tentative<100; tentative++ )
    {
            std::cin >>proposition;
                if(proposition<nombreSecret)
            {
                std::cout <<"PLUS GRAND ! .\n"; 
            }
                if(proposition>nombreSecret)
            {
                std::cout <<"PLUS PETIT ! .\n ";
            }
                else if(proposition==nombreSecret)
            {
                std::cout <<"  Bravo ! Vous avez trouvé en "<<tentative<<" tentatives";
                std::cout <<".\n";}
                continue; 
    }
     return 0;
}
