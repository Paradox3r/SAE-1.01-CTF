/**
 * @date Decembre 2026
 * @author A. Casali
 * @brief Constantes utilisées par le main.
*/

#ifndef CONSTANTES_H
#define CONSTANTES_H
#include <map>
#include <string>
#include <vector>
//Constantes pour les symboles
const char kSymboleJoueur1 = 'X';
const char kSymboleJoueur2 = 'Y';
const char kSymboleArrivee = 'O';
const char kSymboleGardes = 'M';
const char kSymboleLumiere = 'L';
const char kSymboleCle = 'C';
const char kSymbolePorte = 'P';
const char kEmpty = ' ';
constexpr char kMUR    = '#';

//Constante pour les couleurs
const unsigned KGras    (1);
const unsigned KSouligne (4);
const unsigned KReset   (0);
const unsigned KNoir    (30);
const unsigned KRouge   (31);
const unsigned KVert    (32);
const unsigned KJaune   (33);
const unsigned KBleu    (34);
const unsigned KMagenta (35);
const unsigned KCyan    (36);

//Constante pour les touches
const char kToucheHautJ1Defaut ='z';
const char kToucheBasJ1Defaut ='s';
const char kToucheGaucheJ1Defaut ='q';
const char kToucheDroiteJ1Defaut ='d';

const char kToucheHautJ2Defaut ='i';
const char kToucheBasJ2Defaut ='k';
const char kToucheGaucheJ2Defaut ='j';
const char kToucheDroiteJ2Defaut ='l';

//Constantes utilisées pour la musique
constexpr unsigned int SAMPLE_RATE = 44100;
constexpr double PI = 3.14159265358979323846;

//Constante pour la map de défaut
const std::map<std::string, char> kConfigDefaut = {
    {"toucheHautJ1",     kToucheHautJ1Defaut},
    {"toucheBasJ1",      kToucheBasJ1Defaut},
    {"toucheGaucheJ1",   kToucheGaucheJ1Defaut},
    {"toucheDroiteJ1",   kToucheDroiteJ1Defaut},
    {"symboleJoueur1",  kSymboleJoueur1},
    {"symboleJoueur2",  kSymboleJoueur2},
    {"toucheHautJ2",     kToucheHautJ2Defaut},
    {"toucheBasJ2",      kToucheBasJ2Defaut},
    {"toucheGaucheJ2",   kToucheGaucheJ2Defaut},
    {"toucheDroiteJ2",   kToucheDroiteJ2Defaut},
    {"symboleDrapeau", kSymboleArrivee},
    {"symboleGardes",  kSymboleGardes},
    {"symboleLumiere",  kSymboleLumiere},
    {"symboleCle",  kSymboleCle},
    {"symboleVide",  kEmpty},
    {"symbolePorte",  kSymbolePorte}
};


//Constantes pour les gardes
const std::string kDirectionGardeDefaut = "aucune";
const unsigned kPenaliteGarde = 5;
const unsigned kRayonDetection = 4;
const unsigned kToursParPas = 4;

// ============================================================
//  MENU & animation de démarrage (logo ASCII)
// ============================================================

// Séquences d'échappement pour le terminal
const std::string kEffacer        = "\033[2J";    // efface l'écran
const std::string kCurseurHG      = "\033[H";     // curseur en haut à gauche
const std::string kCacherCurseur  = "\033[?25l";  // curseur invisible
const std::string kMontrerCurseur = "\033[?25h";  // curseur visible

// Titre et réglages
const std::string kTitre = "Casali's Cursed Corridors";
const int kMarge = 8;          // pour centrer sous le logo
const int kPauseLettre = 45;   // pause entre deux lettres (ms)

// Un logo = un tableau de lignes
typedef std::vector<std::string> BigL;

const BigL kClettre = {
    R"x(      _____   )x",
    R"x(  ___|\    \  )x",
    R"x( /    /\    \ )x",
    R"x(|    |  |    |)x",
    R"x(|    |  |____|)x",
    R"x(|    |   ____ )x",
    R"x(|    |  |    |)x",
    R"x(|\ ___\/    /|)x",
    R"x(| |   /____/ |)x",
    R"x( \|___|    | /)x",
    R"x(   \( |____|/ )x",
    R"x(    '   )/    )x",
    R"x(        '     )x"
};

const BigL kPlus = {
    R"x(     ____     )x",
    R"x(    |    |    )x",
    R"x(    |    |    )x",
    R"x(    |    |    )x",
    R"x( ___|    |___ )x",
    R"x(|            |)x",
    R"x(|            |)x",
    R"x(|            |)x",
    R"x(|___      ___|)x",
    R"x(    |    |    )x",
    R"x(    |    |    )x",
    R"x(    |____|    )x",
    R"x(              )x"
};

const int kNBlignes = kClettre.size();         // 13
const int kLargeur  = kClettre[0].size();      // 14
const int kNbCases  = kNBlignes * kLargeur;    // 182

// Ordre de transformation des 182 cases (ligne = c / 14, colonne = c % 14)
const std::vector<int> kOrdre = {
    0, 37, 74, 111, 148,   3, 40, 77, 114, 151,   6, 43, 80, 117, 154,
    9, 46, 83, 120, 157,   12, 49, 86, 123, 160,  15, 52, 89, 126, 163,
    18, 55, 92, 129, 166,  21, 58, 95, 132, 169,  24, 61, 98, 135, 172,
    27, 64, 101, 138, 175, 30, 67, 104, 141, 178, 33, 70, 107, 144, 181,
    36, 73, 110, 147,
    2, 39, 76, 113, 150,   5, 42, 79, 116, 153,   8, 45, 82, 119, 156,
    11, 48, 85, 122, 159,  14, 51, 88, 125, 162,  17, 54, 91, 128, 165,
    20, 57, 94, 131, 168,  23, 60, 97, 134, 171,  26, 63, 100, 137, 174,
    29, 66, 103, 140, 177, 32, 69, 106, 143, 180, 35, 72, 109, 146,
    1, 38, 75, 112, 149,   4, 41, 78, 115, 152,   7, 44, 81, 118, 155,
    10, 47, 84, 121, 158,  13, 50, 87, 124, 161,  16, 53, 90, 127, 164,
    19, 56, 93, 130, 167,  22, 59, 96, 133, 170,  25, 62, 99, 136, 173,
    28, 65, 102, 139, 176, 31, 68, 105, 142, 179, 34, 71, 108, 145
};

// ---------- Menu principal ----------
const std::vector<std::string> kMenu = {
    "\033[38;5;88m╔════════════════════════════════════════════════════════════════════════════════════════════════════╗\033[0m",
    "\033[38;5;88m║\033[90m░▒▓\033[38;5;88m ════════════════════════════════════════════════════════════════════════════════════════════ \033[90m▓▒░\033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m                    \033[90m[†]\033[0m  \033[1;31mC A S A L I ' S   C U R S E D   C O R R I D O R S\033[0m  \033[90m[†]\033[0m                     \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m                            \033[90m« Personne n'en est jamais ressorti entier »\033[0m                            \033[38;5;88m║\033[0m",
    "\033[38;5;88m╠═════════════════════════════════════════════════════════════╦══════════════════════════════════════╣\033[0m",
    "\033[38;5;88m║\033[0m                                                             \033[38;5;88m║\033[0m                                      \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m╔═[ \033[1;31m† MODES DE JEU\033[38;5;88m ]══════════════════════════════════╗\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m╔═[ \033[1;31m† CLASSEMENT\033[38;5;88m ]═════════════╗\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m                                                     \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m  \033[90m#  SURVIVANT         COUPS\033[0m  \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[1;31m[1]\033[0m \033[1;37mCourse 1 vs 1\033[0m    \033[90m» Duel dans le noir\033[0m          \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m \033[1;33m[1]\033[0m \033[1;37mSyretoil\033[0m           \033[1;33m142\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[1;31m[2]\033[0m \033[1;37mCampagne\033[0m         \033[90m» Affrontez la malediction\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m \033[1;37m[2]\033[0m \033[37mAndrea\033[0m             \033[37m158\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[1;31m[3]\033[0m \033[1;37mLabyrinthe inf.\033[0m  \033[90m» Survie sans issue\033[0m          \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m \033[38;5;88m[3]\033[0m \033[37mAthen\033[0m              \033[37m174\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m                                                     \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m \033[90m[4]\033[0m \033[90mLoulou\033[0m             \033[90m191\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m╚═════════════════════════════════════════════════════╝\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m \033[90m[5]\033[0m \033[90mJuju\033[0m               \033[90m205\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m                                                             \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m \033[90m[6]\033[0m \033[90mJojo\033[0m               \033[90m229\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m╔═[ \033[1;31m+ AIDE & REGLAGES\033[38;5;88m ]═══════════════════════════════╗\033[0m   \033[38;5;88m║\033[0m   \033[38;5;88m╚══════════════════════════════╝\033[0m   \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m                                                     \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m                                      \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[1;31m[4]\033[0m \033[1;37mVoir les regles\033[0m  \033[90m» Comment survivre\033[0m           \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m      \033[90m░▒▓\033[38;5;88m [ ETAT : MAUDIT ]   \033[90m▓▒░\033[0m     \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m   \033[1;31m[5]\033[0m \033[1;37mParametres\033[0m       \033[90m» Configurer les touches\033[0m     \033[38;5;88m║\033[0m   \033[38;5;88m║\033[0m                                      \033[38;5;88m║\033[0m",
    "\033[38;5;88m║\033[0m   \033[38;5;88m╚═════════════════════════════════════════════════════╝\033[0m   \033[38;5;88m║\033[0m   \033[1;31mENTREE\033[0m \033[90m:\033[0m \033[37mPenetrer dans l'ombre...\033[0m  \033[38;5;88m║\033[0m",
    "\033[38;5;88m╠═════════════════════════════════════════════════════════════╩══════════════════════════════════════╣\033[0m",
    "\033[38;5;88m║\033[90m░▒▓\033[0m    \033[1;31m▸\033[0m \033[37mSelectionnez votre destin\033[0m \033[1;31m[1-5]\033[0m   \033[90m|\033[0m   \033[1;37mEntree\033[0m \033[90m: valider\033[0m   \033[90m|\033[0m   \033[90mCasali's Horror Engine\033[0m     \033[90m▓▒░\033[38;5;88m║\033[0m",
    "\033[38;5;88m╚════════════════════════════════════════════════════════════════════════════════════════════════════╝\033[0m"
};

#endif // CONSTANTES_H
