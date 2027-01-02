/**
 * @date Janvier 2027
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief Fenêtres affichées lors des interactions avec les objets.
 * @note Dessins ASCII et code réalisés avec l'aide d'une IA (Claude, Anthropic).
*/
#ifndef OBJETS_H
#define OBJETS_H
#include <string>

/// La clé, quand le joueur marche dessus
extern const std::string kFenetreCle;
/// La porte, quand le joueur n'a pas la clé
extern const std::string kFenetrePorteFermee;
/// La porte, quand le joueur a la clé
extern const std::string kFenetrePorteOuverte;
/// L'interrupteur qui rallume la lumière
extern const std::string kFenetreInterrupteur;

/**
 * @brief afficherFenetre affiche la fenêtre d'un objet, son choix surligné en jaune,
 *        puis attend que le joueur appuie sur 'o'
 * @param [in]fenetre : fenêtre à afficher (une des constantes ci-dessus)
 */
void afficherFenetre (const std::string & fenetre);

#endif // OBJETS_H
