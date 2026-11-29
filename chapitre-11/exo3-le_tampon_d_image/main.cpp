#include<iostream>
using namespace std ;
int larg , haut , n , n_oct;
long long decal ;
int dedans = 0 ;
int main(){
    cin>> larg>> haut >> n_oct ;
    cin>> n ;
    for(int i = 0 ; i< n ; i++){
        int x , y ;
        cin>> x >> y ;
        if(x>=0 && x<= larg-1 && y>=0 && y<= haut-1){
              decal = ((y * larg + x) * n_oct);
               cout<< decal<<"\n";
               dedans += 1 ;
              
        }else{
            cout<<"HORS"<<"\n";
        }
       
    }
    cout<<"LIGNE "<<larg* n_oct<<"\n";
    cout<<"TAILLE "<< larg*haut*n_oct<<"\n";
    cout<<"DEDANS "<<dedans<<"\n";
    return 0 ;
     
    
}
