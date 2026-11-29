#include<iostream>
#include<string>
using namespace std ;
int Larg , Haut , larg_des , haut_des , n ;
string event ;
   int vL , vH ;
long long total_vide = 0 ;
int main(){
    int x= 0 , y=0 ;
    cin>> Larg>>Haut;
    cin>>larg_des>>haut_des ;
    cin>> n ;
    for(int i= 0 ; i< n ; i++){
        cin>> event ; 
        long long vide = Larg*Haut-Larg*Haut ;
        
        if(event == "ETIRER"){
            cout<<"ETIRER "<<x<<" "<<y<<" "<<Larg<<" "<<Haut<<" "<<vide<<"\n";
            if(vide<0)  vide = 0 ;
            total_vide+= vide ;
        }
        else if(event == "BANDES"){
         
            long long echelle ;
            echelle = min(Larg * 1000 / larg_des , Haut*1000/haut_des);
            vL= (larg_des * echelle)/1000 ;
            vH = (haut_des * echelle)/1000 ;
            x =(Larg - vL)/2;
            y = (Haut - vH)/2;
            vide = Larg*Haut - vL*vH ;
            cout<<"BANDES "<<x<<" "<<y<<" "<<vL<<" "<<vH<<" "<<vide<<"\n";
            total_vide+= vide ;
            
        }else {
             x = (Larg - larg_des)/2 ;
             y = (Haut - haut_des)/2 ;  
             vide = Larg*Haut-larg_des*haut_des ; 
             vH = haut_des ;
             vL = larg_des;    
             if(vide<0) vide = 0 ;
             cout<<"FIXE "<<x<<" "<<y<<" "<<vL<<" "<<vH<<" "<<vide<<"\n";
           
         total_vide+= vide ;                                                                                                                                                  
        }
        
    }
    cout<<"TOTAL VIDES "<<total_vide<<"\n";
    return 0 ;
}
