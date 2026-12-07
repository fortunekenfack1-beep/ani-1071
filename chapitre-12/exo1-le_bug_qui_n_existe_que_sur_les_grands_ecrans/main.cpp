#include<iostream> 
using namespace std ;
int depart_pix , vit_pix , larg_mond , vit_mond , depart_mond , n  ;
int fenetre  , tours_mond , tours_pix , reste  , ref_pix , ref_mond , prt;
bool pix_const= true , mond_const= true  ;
int nbre_tours_mond (int larg_mond ,  int depart_mond , int vit_mond ){
    if( vit_mond <= 0) return 0 ;
    if(depart_mond > larg_mond) return 0 ;
       reste = (larg_mond - depart_mond) ;
     return (reste + vit_mond -1 )/ vit_mond ;
} 
int nbre_tours_pix (int larg_pix ,  int depart_pix , int vit_pix ){
    if( vit_pix <= 0) return 0 ;
    if(depart_pix > larg_pix) return 0 ;
     reste = (larg_pix - depart_pix) ;
     return prt = (reste + vit_pix - 1) / vit_pix ;
} 
int main(){
    cin>> depart_pix>> vit_pix ;
    cin>>larg_mond>>depart_mond >> vit_mond ;
     cin>> n ;
     for(int i = 0 ; i< n ; i++){
         cin>>fenetre ;
        tours_mond = nbre_tours_mond(larg_mond , depart_mond , vit_mond) ;
        tours_pix = nbre_tours_pix(fenetre , depart_pix , vit_pix) ;
        cout<< tours_pix<<" "<<tours_mond<<"\n"; 
        if(i == 0 ){
            ref_pix = tours_pix ;
            ref_mond = tours_mond ;
        } else {
            if(ref_mond != tours_mond){
                mond_const = false ;
            } if(ref_pix != tours_pix) {
                pix_const = false; 
            }
            
        }
     } 
     cout<<"PIXELS CONSTANT "<< (pix_const ? "oui" : "non") << "\n";   
     cout<<"MONDE CONSTANT "<< (mond_const ? "oui" : "non") << "\n"; 
    return 0 ;
}
