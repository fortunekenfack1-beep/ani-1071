#include<iostream>
using namespace std ;
struct point {
    int x , y ;
} ;
int L , H , aire , e1 , e2 , e3 , cmp_pixel = 0;
point a , b , p , c ;
bool etat = false ;
int  arete(point a ,point b ,point p) {
        int e ;
        return e=(b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x) ;
    }
int main(){
    cin>> L >> H  ;
    cin>> a.x >> a.y  ;
    cin>> b.x >> b.y  ;
    cin>> c.x >> c.y  ;
    aire = (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x) ;
    if(aire == 0) {
        etat= true ;
    }
    for(int y=0 ; y<= H-1 ;y++){
        for(int x = 0 ; x<=L-1 ; x++){ 
        p = {x , y};
        e1 = arete(a , b , p);
        e2 = arete(b , c , p);
        e3 = arete(c , a , p);
 if( !etat && ((e1>=0 && e2>=0 && e3>=0) || (e1<=0 && e2<=0 && e3<=0)) ){
   cout<<"#";
   cmp_pixel += 1 ;  
 }else {
     cout<<".";
 }  
      
    }
    cout<<"\n";
    }
    cout<<"PIXELS "<<cmp_pixel<<"\n";
    return 0 ;
    
}
