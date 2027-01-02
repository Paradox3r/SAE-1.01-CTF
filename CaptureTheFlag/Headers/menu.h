/**
 * @date Janvier 2027
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Menu principal et lancement des modes de jeu.
 * @note Organisation et code réalisés avec l'aide d'une IA (Claude, Anthropic),
 *       sauf afficherMenu et demanderDimensions, déplacées depuis animation.cpp et main.cpp.
*/
#ifndef MENU_H
#define MENU_H

/**
 * @author A. Maiolo E. Rys L. Mas
 * @brief afficherMenu affiche le menu principal
 */
void afficherMenu();

/**
 * @brief menuPrincipal affiche le menu, lit le choix et lance le mode demandé,
 *        puis recommence jusqu'à ce que le joueur choisisse 0
 */
void menuPrincipal();

#endif // MENU_H
