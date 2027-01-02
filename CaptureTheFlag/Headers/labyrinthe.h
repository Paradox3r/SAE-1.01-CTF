/**
 * @author A. CASALI
 * @file labyrinthe.h
 * @brief Génération du labyrinthe et chargement de niveaux YAML.
 */

#ifndef LABYRINTHE_H
#define LABYRINTHE_H
#include <random>
#include <stack>
#include "type.h"
/**
 * @brief estValide : Vérifie si la cellule cible est dans les limites intérieures
 * @param [in] ordonnee : ordonnee du point
 * @param [in] abscisse : abscisse du point
 * @param [in] nbLignes : nombre de ligne du labyrinthe
 * @param [in] nbColonnes nombre de colonne du labyrinthe
 * @return
 */
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);

/**
 * @brief genererLabyrinthe : genere un labyrinthe
 * @param [in_out] labyrinthe : labyrinthe a générer
 * @param [in] nbLignes : nombre de ligne
 * @param [in] nbColonnes : nombre de colonne
 * @param [in] joueur : joueur
 * @param [in] drapeau : drapeau
 */
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & joueur, position & drapeau);

/**
 * @brief initJeuFichier : initialise la grille a partir d'un fichier
 * @param nomFichier[in] nom du fichier yaml
 * @param mat[in_out] : matrice a initialiser
 * @param posJoueur[in_out] : position du joueur
 * @param posDrapeau[in_out] : position du drapeau
 * @param posLumiere[in_out] : position de l'interrupteur
 * @param params[in] : paramètre pour le niveux
 * @return renvoie False si le chargement a échoué True sinon
 */
bool initJeuFichier (const std::string & nomFichier, matrice2D & mat, position & posJoueur,
                    position & posDrapeau, position & posLumiere, std::vector<gardes> & LG, std::vector<position> & pieges,  const parametres & params);

/**
 * @brief initJeuFichier2J : initialise la grille a partir d'un fichier pour 2 joueurs
 * @param nomFichier[in] nom du fichier yaml
 * @param mat[in_out] : matrice a initialiser
 * @param posJoueur1[in_out] : position du joueur1
 * @param posJoueur2[in_out] : position du joueur2
 * @param posDrapeau1[in_out] : position du drapeau1 (sortie du joueur 1)
 * @param posDrapeau2[in_out] : position du drapeau2 (sortie du joueur 2)
 * @param params [in] : paramètre pour le niveux
 * @return renvoie False si le chargement a échoué True sinon
 */
bool initJeuFichier2J (const std::string & nomFichier, matrice2D & mat, position & posJoueur1, position & posJoueur2,
                      position & posDrapeau1, position & posDrapeau2, const parametres & params);
#endif // LABYRINTHE_H
