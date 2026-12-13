#include <chrono>
#include <iostream>
int main(){ 
auto debut = std::chrono::steady_clock::now();
long long image=0 ;
while(true) { 
image = image + 1;
std::chrono::duration<double> ecoule = std::chrono::steady_clock::now() - debut ;
if(ecoule.count()>= 10.0) {
    std::cout<<static_cast<long long >(image * 100/ ecoule.count())
    <<"centiemes\n";
    break ;
}
}
return 0 ;
}