#include<iostream>
#include<string>
#include<vector>
#include<map>
using namespace std ;
struct module {
    string nom ;
    string  camp ;
    vector<string> inclusion ;
} ;
vector < module> modules ;
map<string , int > position ;
string chercher(int indice) ;
string chercher(int indice) {
    for(const string& inclus : modules[indice].inclusion){
        if(position.count(inclus) == 0){
            continue ;
        }
        int j = position[inclus] ;
        if(modules[j].camp != "REGLES"){
            return modules[j].nom ;
        }
        string trouve = chercher(j);
        if(trouve != ""){
            return trouve ;
        }
    }
    return "";
}
int main(){
int n, num  , viol = 0 ;
module m ;
string nomInclus ;
string cible ;

    cin>> n ;
    for(int i = 0 ; i <n ; i++){
        m.inclusion.clear();
        cin>> m.nom >> m.camp>> num ;
        for(int j = 0 ; j< num ; j++){
            cin>> nomInclus ;
            m.inclusion.push_back(nomInclus) ;
        }
         position[m.nom] = modules.size() ;
         modules.push_back(m) ;
    } for(int i = 0 ; i < (int)modules.size() ; i++){
        if(modules[i].camp == "REGLES"){
            cible = chercher(i);
            if(cible != ""){
                cout<<"VIOLATION "<<modules[i].nom<<" " << "vers "<<cible << "\n";
                viol++ ;
            }
        }
    }
    cout<<"VIOLATIONS "<<viol <<"\n";
    cout<<"VERDICT "<< (viol == 0 ? "TENUE" : "ROMPUE") <<"\n";
    return 0 ;
}













