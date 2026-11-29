#include<iostream>
using namespace std ;
long long vx , vy , vl , vh ;
long long cx , cy , ul , uh , n ,mx , my ;
long long visibles = 0 , ecartes=0 ;
int main(){
    cin>> vx >> vy>> vl >> vh ;
    cin>>cx>>cy>>ul>>uh ;
    cin>>n ;
    int gauche = cx - ul / 2 ;
      int droite = cx + ul / 2 ;  
      int haut = cy - uh /2 ;
      int bas = cy + uh /2 ;
      for(int i = 0 ; i<n ; i++){
          cin>> mx>>my ;
          if((ul == 0 || uh==0 ) || (mx<gauche || mx>droite) || (my<haut || my> bas)){
              ecartes +=1 ;
              cout<<"HORS VUE\n";
          } else {
              int ecranX = vx + (mx - gauche) *vl/ul ;
              int ecranY = vy + (my - haut) * vh/uh ;
              cout<< ecranX<<" "<<ecranY <<"\n";
              visibles +=1 ; 
          }
      }
      cout<<"VISIBLES "<<visibles<<"\n";
      cout<<"ECARTES "<<ecartes<<"\n";
      return 0 ;
}
