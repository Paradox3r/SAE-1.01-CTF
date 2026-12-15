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
 * @brief initJeuFichier
 * @param nomFichier
 * @param mat
 * @param posJoueur
 * @param posDrapeau
 * @param params
 * @return
 */
bool initJeuFichier (const std::string & nomFichier, matrice2D & mat, position & posJoueur,
                    position & posDrapeau, const parametres & params);
#endif // LABYRINTHE_H
