/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Contient les types perso et les structs
 */



#ifndef TYPE_H
#define TYPE_H

#include <vector>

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

#endif // TYPE_H
