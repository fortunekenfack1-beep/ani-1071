#include<iostream>
int L , H, n;
int cmp_d= 0 , cmp_h = 0 ; 
using namespace std ;
int main(){
    cin>> L >> H ;    
    cin>> n ;
    for(int i = 0 ; i< n ; i++){
        int x , y ;
        cin>>x >> y ;
        y= H - 1 - y ;
        if(x >= 0 && x<= L-1 && y >= 0 && y<=H ){
            cout<< x <<" "<< y << "\n";
            cmp_d+= 1 ;
        } else {
              cout<< x <<" "<< y << "\n";
            cmp_h += 1 ;
        }
    }
    cout<<"DEDANS "<< cmp_d<<"\n";
    cout<<"HORS ECRAN "<<cmp_h<<"\n";
    return 0 ;
    
}
