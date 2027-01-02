#ifndef JEU_H
#define JEU_H
#include "type.h"
#include <cstdint>
#include <termios.h>
#include <unistd.h>
/**
 * @brief initmat : crée la matrice de départ avec le placement du joueur et du drapeau.
 * @param mat[in out] : matrice renvoyée
 * @param nbligne[in] : nombre de lignes de la matrice
 * @param nbColumn[in] : nombre de colonnes de la matrice
 * @param positionJoueur[in] : position de départ du joueur
 * @param posDrapeau[in] : position de départ du drapeau
 */
void initmat (matrice2D & mat, unsigned nbligne, unsigned nbColumn, position & positionJoueur, position & posDrapeau);


/**
 * @brief moveToken : Fait bouger le joueur
 * @param mat[in out] : renvoi la nouvelle disposition de la matrice
 * @param deplacement[in] : touche rentrée par le joueur
 * @param pos[in out] : position actuelle du joueur
 * @param nbCoup[in] : nombre de coups joués
 * @param params[in] : parametre du jeu
 */
void moveToken (matrice2D & mat, char deplacement, position & pos, const parametres & params, bool & sombre, bool & ouvert);

/**
 * @brief moveToken2J : Fait bouger les joueur 2 joueurs
 * @param mat [in out] : renvoi la nouvelle disposition de la matrice
 * @param deplacement [in] : touche rentrée par les joueurs
 * @param pos1 [in out]: position actuelle du joueur1
 * @param pos2 [in out]: position actuelle du joueur2
 * @param params[in] : parametre du jeu
 */
void moveToken2J (matrice2D & mat, char deplacement,
                 position & pos1, position & pos2, ushort & nbCoup, const parametres & params);
/**
 * @author A. Casali
 * @brief getch : déplacement sans appuyer sur la touche "entrée"
 * @return
 */
char getch();

/**
 * @author A. Casali, A. Maiolo, E. Rys, L. Mas
 * @brief getchDelai : déplacement des gardes sans appuyer sur une touche
 * @return 
 */
char getchDelai();

/**
 * @brief aleatoire : démarre le jeu et déroule le jeu
 * @param mat[in out] : matrice avec le labyrinthe et actualisé en temps réel
 * @param nbligne[in] : nombre de lignes de la matrice
 * @param nbcolonne[in] : nombre de colonnes de la matrice
 * @param joueur[in out] : position du joueur actualisé en temps réel
 * @param drapeau[in] : position du drapeau
 * @param nbcoup[in out] : nombre des coups actualisé en temps réel
 * @param nomFichierConfig[in] : nom du fichier yaml
 */
void aleatoire(matrice2D & mat, const unsigned & nbligne, const unsigned & nbcolonne,
          position & joueur, position & drapeau, ushort & nbcoup, 
          const std::string & nomFichierConfig, std::vector<gardes> & listeGardes);

/**
 * @brief chargerConfigYAML
 * @param nomFichier
 * @param configDefaut
 * @return
 */
std::map<std::string, char> chargerConfigYAML (const std::string & nomFichier, const std::map<std::string, char> & configDefaut);

/**
 * @brief initParams : change les paramètres du jeu
 * @param params[in out] : paramètres a modifier
 * @param nomFichierConfig[in] : nom du fichier yaml
 */
void initParams (parametres & params, const std::string & nomFichierConfig);

/**
 * @brief initParams2J : change les paramètres du jeu
 * @param params[in out] : paramètres a modifier
 * @param nomFichierConfig[in] : nom du fichier yaml
 */
void initParams2J (parametres & params, const std::string & nomFichierConfig);
/**
 * @brief course2J : démarre le jeu et déroule le jeu Course pour 2 Joueurs
 * @param mat[in out] : matrice avec le labyrinthe et actualisé en temps réel
 * @param niveau[in] : fichier yaml du niveau choisi
 * @param joueur1[in out] : position du joueur1 actualisé en temps réel
 * @param joueur2[in out] : position du joueur2 actualisé en temps réel
 * @param drapeau1[in] : position du drapeau1
 * @param drapeau1[in] : position du drapeau2
 * @param nomFichierConfig[in] : nom du fichier yaml
 */
void course2J(matrice2D & mat, const std::string & niveau, position & joueur1, position & joueur2,
              position & drapeau1, position & drapeau2, const std::string & nomFichierConfig);

void chargerNiveau(const std::string & nomFichier, matrice2D & mat, position & joueur, position & drapeau,
                   ushort & nbcoup, const std::string & nomFichierConfig);

/**
 * @brief penaliteGarde : replace le joueur et les gardes au départ et augmente le nombre de coups
 * @param [in,out] mat : grille du jeu
 * @param [in,out] joueur : position du joueur
 * @param [in] depart : position de départ du joueur
 * @param [in,out] listeGardes : gardes du niveau
 * @param [in] gardesDepart : copie des gardes au début du niveau
 * @param [in,out] nbCoup : nombre de coups joués
 * @param [in] params : paramètres (symboles)
 */
void penaliteGarde(matrice2D & mat, position & joueur, const position & depart,
                   std::vector<gardes> & listeGardes, const std::vector<gardes> & gardesDepart,
                   ushort & nbCoup, const parametres & params);

#endif // JEU_H
