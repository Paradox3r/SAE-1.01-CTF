//les bibliothèques du C++ ici
#include <iostream>
#include <map>
//les bibliothèques du C ici

//les bibliothèques maison ici
#include "myvect.h"
#include "mystring.h"

using namespace std;

//déclarations

template <typename T, typename U>

// les fonctions ici

void afficheMap (const map<T, U> & maMap){
    for (const pair<const T, U> & paire : maMap) {
        cout << '(' << paire.first << ',' << paire.second << ')' << endl ;
    }
}



void insertIfNotExists (map<string, char> & maMap, const string & cle, char valeur){
    for (const pair<const string, char> & paire : maMap) {
        if (maMap.find(cle) == maMap.end())
            maMap.insert({cle, valeur});
    }
}


int main() {

    map<string, char> config;
    config.insert({"toucheHaut", 'z'});
    config.insert({"toucheBas", 's'});
    config.insert({"toucheDroite",'d'});
    config.insert({"toucheGauche", 'q'});
    afficheMap(config);
    return 0;
}
