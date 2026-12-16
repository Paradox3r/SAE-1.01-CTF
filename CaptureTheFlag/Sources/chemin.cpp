#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"

using namespace std;

void deplacementGarde(matrice2D & mat, char deplacement, position & posGarde, parametres & params){
    switch (tolower(deplacement))
    {
    case 'z':
            mat[posGarde.ordonnee][posGarde.abscisse]=params.symboleVide;
            --posGarde.ordonnee;
            mat[posGarde.ordonnee][posGarde.abscisse]=params.symboleGardes;
        break;

    case 'q':
            mat[posGarde.ordonnee][posGarde.abscisse]=params.symboleVide;
            --posGarde.abscisse;
            mat[posGarde.ordonnee][posGarde.abscisse]=params.symboleGardes;
        break;

    case 's':
            mat[posGarde.ordonnee][posGarde.abscisse]=params.symboleVide;
            ++posGarde.ordonnee;
            mat[posGarde.ordonnee][posGarde.abscisse]=params.symboleGardes;
        break;

    case 'd':
            mat[posGarde.ordonnee][posGarde.abscisse]=params.symboleVide;
            ++posGarde.abscisse;
            mat[posGarde.ordonnee][posGarde.abscisse]=params.symboleGardes;
        break;
    }
}



void paterneGarde(matrice2D & mat, position & posGarde, unsigned int nivGardes, string & direction = "  ", parametres & params){
    //rentre dans le cas correspondant au niveau du garde

    if (nivGardes == 2){
        //rentre dans le cas correspondant a l'instruction 'direction' donnée dans le .yaml

        if (direction == "droite"){ //cas : droite
            if (mat[posGarde.ordonnee][posGarde.abscisse + 1] != params.symboleMur)//on vérifie si il y a un mur
                deplacementGarde(mat, 'd', posGarde, params); //le garde avance si il n'y a rien

            else{
                direction = "gauche" ; //sinon le garde fait demi-tour
                deplacementGarde(mat, 'q', posGarde, params);
            }
        }


        else if (direction == "gauche"){ //cas : gauche
            if (mat[posGarde.ordonnee][posGarde.abscisse - 1] != params.symboleMur)
                deplacementGarde(mat, 'q', posGarde, params);

            else{
                direction = "droite" ;
                deplacementGarde(mat, 'd', posGarde, params);
            }
        }


        else if (direction == "haut"){ //cas : haut
            if (mat[posGarde.ordonnee + 1][posGarde.abscisse] != params.symboleMur)
                deplacementGarde(mat, 'z', posGarde, params);

            else{
                direction = "bas" ;
                deplacementGarde(mat, 's', posGarde, params);
            }
        }


        else if(direction == "bas"){ //cas : bas
            if (mat[posGarde.ordonnee - 1][posGarde.abscisse] != params.symboleMur)
                deplacementGarde(mat, 's', posGarde, params);

            else{
                direction = "haut" ;
                deplacementGarde(mat, 'z', posGarde, params);
            }
        }


        else
            cerr << "la direction du .yaml n'est pas valide" << endl ; // renvoie d'une erreur si la direction n'est pas reconnue
    }
}
