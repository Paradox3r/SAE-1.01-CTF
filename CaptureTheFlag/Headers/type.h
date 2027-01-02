/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Contient les types perso et les structs
 */



#ifndef TYPE_H
#define TYPE_H
#include <map>
#include <vector>
#include "constantes.h"
typedef std::vector <char> ligne; // un type représentant une ligne de la grille
typedef std::vector <ligne> matrice2D; // un type représentant la grille
struct position {
    unsigned abscisse;
    unsigned ordonnee;

    bool operator == (const position & autre) const
    {
        return (abscisse == autre.abscisse) && (ordonnee == autre.ordonnee);
    }
}; // un type représentant une coordonnée dans la grille

//struct pour les paramètres
struct parametres {
    char toucheHautJ1   = kToucheHautJ1Defaut;
    char toucheBasJ1    = kToucheBasJ1Defaut;
    char toucheGaucheJ1 = kToucheGaucheJ1Defaut;
    char toucheDroiteJ1 = kToucheDroiteJ1Defaut;

    char toucheHautJ2   = kToucheHautJ2Defaut;
    char toucheBasJ2   = kToucheBasJ2Defaut;
    char toucheGaucheJ2 = kToucheGaucheJ2Defaut;
    char toucheDroiteJ2 = kToucheDroiteJ2Defaut;

    char symboleJoueur1  = kSymboleJoueur1;
    char symboleJoueur2  = kSymboleJoueur2;
    char symboleDrapeau = kSymboleArrivee;
    char symboleGardes = kSymboleGardes;
    char symboleLumiere = kSymboleLumiere;
    char symboleCle = kSymboleCle;
    char symboleMur     = kMUR;
    char symboleVide    = kEmpty;
    char symbolePorte    = kSymbolePorte;

    unsigned couleurJoueur1  = KRouge;
    unsigned couleurJoueur2  = KBleu;
    unsigned couleurDrapeau = KBleu;
    unsigned couleurMur = KMagenta;
    unsigned couleurVide = KCyan;
    unsigned couleurLumiere = KVert;
    unsigned couleurCle = KJaune;
    unsigned couleurPorte = KReset;
};

struct score {
    std::string pseudo;
    unsigned nbCoups;
};
struct gardes {
    position posGarde;
    std::string direction  = kDirectionGardeDefaut;
    unsigned int nivGarde;
};

#endif // TYPE_H
