#include<iostream>
#include<string>
using namespace std ;
int n ;
string even ;
bool trame_ouverte = false ;
int attente = 0 ;
int img = 0 , perd = 0 ;
int main(){
    cin>> n ;
    for(int i = 0 ; i<n ; i++){
        cin>> even ;
         if(even == "CLEAR"){
            if(trame_ouverte){
                perd += attente ;
                cout<<"rouverte\n";
            } else {
                cout<<"ouverte\n";
            }
            trame_ouverte = true ;
            attente = 0 ;
        } else if( even == "DESSIN"){
            if(trame_ouverte == true){
                cout<<"dessine\n";
                attente += 1 ;
            } else {
                cout<<"perdu\n";
                perd += 1 ;
            }
        } else{
            if(trame_ouverte == true ){
                cout<<"presentee\n";
                img += 1 ;
                trame_ouverte = false ;
                attente = 0 ;
            } else{
                cout<<"ignoree\n";
            }
        }
        
    }
    perd += attente ;
    cout<<"IMAGES "<<img<<"\n";
    cout<<"PERDUS "<<perd<<"\n";
    return 0 ;
    
}
