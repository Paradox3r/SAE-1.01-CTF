/**
 * @date Decembre 2026
 * @author E. Rys, A. Maiolo, L. Mas
 * @brief TP10.
*/
//les bibliothèques du C++ ici
#include <iostream>
#include <cmath>
#include <cstdint>
#include <stack>
#include <algorithm>
#include <random>
#include <termios.h>
#include <unistd.h>
//les bibliothèques du C ici

//les bibliothèques maison ici
#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"
#include "animation.h"
#include "menu.h"
using namespace std;
using namespace sf;

int main() {
    srand(time(nullptr)); // change le hasard à chaque partie
    animationIntro();
    menuPrincipal();

    return 0;
}
