#ifndef ANIMATION_H
#define ANIMATION_H

void pause(int ms);

/**
 * @author A. Maiolo E. Rys L. Mas
 * @brief afficherLogo affiche 3 logos côte à côte, ligne par ligne
 * @param [in]l1 : logo de gauche
 * @param [in]l2 : logo du milieu
 * @param [in]l3 : logo de droite
 * @param [in]delais : pause entre chaque ligne (ms)
 */
void afficherLogo(const BigL& l1, const BigL& l2, const BigL& l3, int delais);

/**
 * @author A. Maiolo E. Rys L. Mas
 * @brief transformationLogo transforme un caractère de chacun des 2 logos '+' en caractère du 'C'
 * @param [in]i : étape de l'animation (0 à kNbCases - 1)
 * @param [in,out]d2 : logo du milieu
 * @param [in,out]d3 : logo de droite
 */
void transformationLogo(int i, BigL& d2, BigL& d3);

/**
 * @author A. Maiolo E. Rys L. Mas
 * @brief animationIntro joue l'animation de démarrage (logos puis titre)
 */
void animationIntro();
#endif // ANIMATION_H
