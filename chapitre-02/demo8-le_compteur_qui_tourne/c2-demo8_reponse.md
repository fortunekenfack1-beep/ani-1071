grace a ce code 
```
#include<iostream>
int main(){
int h = 23 , m = 59 , s =58 ;
for(int i = 0 ; i< 3 ; i++){
printf("%02d : %02d : %02d\n" , h , m , s);
s+=1 ;
m+=s / 60 ;
s%= 60 ;
h += m / 60 ;
m %= 60 ;
h %= 24 ;
return 0 ;
}
```
nous avons obtenu comme sortir 
```
23 : 59 : 58
23 : 59 : 59
00 : 00 : 00
