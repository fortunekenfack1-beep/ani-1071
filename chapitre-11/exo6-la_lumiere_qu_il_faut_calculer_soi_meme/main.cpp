#include<iostream>
using namespace std ;
long long lx , ly , lz , rouge , vert , bleu , nx , ny , nz, s, eclR , eclV , eclB; 
int cmp_ecl = 0 , cmp_som = 0 , n;
int main(){
    cin>> rouge >> vert >> bleu ;
    cin>> lx >> ly >> lz ;
    cin>> n ;
    for(int i = 0 ; i<n ; i++){
        cin>> nx >> ny >> nz ;
        s = ((nx*lx)+(ny*ly)+(nz*lz)) ;
        s = s/1000 ;
        if(s < 0) s = 0 ;
    eclR = (rouge * s )/1000 ;
    eclV = (vert * s )/1000 ;
    eclB = (bleu * s )/1000 ;
    if(eclR>255 )     eclR = 255 ;
    if(eclR<0) eclR = 0 ;
    if(eclV>255 )    eclV = 255 ;
    if(eclV<0) eclV = 0 ;
    if(eclB>255 )     eclB = 255 ;
    if(eclB<0) eclB = 0 ;
    cout<< s <<" "<<eclR<<" "<<eclV<<" "<<eclB<<"\n";
    if(s > 0) {
        cmp_ecl += 1 ;
    }else {
        cmp_som +=1 ;
    }  
    }
    cout<<"ECLAIREES "<<cmp_ecl<<"\n";
    cout<<"SOMBRES "<<cmp_som<<"\n";
    return 0 ;
    
}
