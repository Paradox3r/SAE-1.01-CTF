#include "jeu.h"
#include "constantes.h"
#include "affichage.h"
#include "type.h"
#include "musiques.h"
#include "chemin.h"
#include "labyrinthe.h"
#include "scores.h"
#include <fstream>
using namespace std;

void initmat (matrice2D & mat, unsigned nbligne, unsigned nbColumn, position & positionJoueur, position & posDrapeau)
{
    mat.resize(nbligne);
    for (ligne & i : mat)
    {
        i.resize(nbColumn);
        for (char & val : i)
            val=kEmpty;
    }
    positionJoueur.abscisse = nbColumn-1;
    positionJoueur.ordonnee = 0;
    posDrapeau.abscisse = 0;
    posDrapeau.ordonnee = nbligne-1;
    mat[positionJoueur.ordonnee][positionJoueur.abscisse]=kSymboleJoueur1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse]=kSymboleArrivee;
}


void moveToken (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup, const parametres & params, bool & sombre, bool & ouvert)
{
    if(tolower(deplacement) == params.toucheHautJ1)
    {
        if (pos.ordonnee == 0 || mat[pos.ordonnee-1][pos.abscisse] == params.symboleMur) //mouvement illegal
            cout << "mouvement illégal" << endl;
        else if (mat[pos.ordonnee-1][pos.abscisse] == params.symboleLumiere) //va sur l'interrupeteur
        {
            cout << "lumières rallumées" << endl;
            sombre = false;  //on rallume les lumières
        }
        else if (mat[pos.ordonnee-1][pos.abscisse] == params.symbolePorte && ouvert == false) //va sur la porte
            cout << "la porte est fermée" << endl;
        else
        {
            mat[pos.ordonnee][pos.abscisse]=params.symboleVide;
            --pos.ordonnee;
            mat[pos.ordonnee][pos.abscisse]=params.symboleJoueur1;
        }
    }
    else if(tolower(deplacement) == params.toucheGaucheJ1)
    {
        if (pos.abscisse == 0 || mat[pos.ordonnee][pos.abscisse-1] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else if (mat[pos.ordonnee][pos.abscisse-1] == params.symboleLumiere)
        {
            cout << "lumières rallumées" << endl;
            sombre = false;
        }
        else if (mat[pos.ordonnee][pos.abscisse-1] == params.symbolePorte && ouvert == false) //va sur la porte
            cout << "la porte est fermée" << endl;
        else
        {
            mat[pos.ordonnee][pos.abscisse]=params.symboleVide;
            --pos.abscisse;
            //symbole = mat[pos.ordonnee][pos.abscisse];
            mat[pos.ordonnee][pos.abscisse]=params.symboleJoueur1;
        }
    }
    else if(tolower(deplacement) == params.toucheBasJ1)
    {
        if (pos.ordonnee+1 >= mat.size() || mat[pos.ordonnee+1][pos.abscisse] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else if (mat[pos.ordonnee+1][pos.abscisse] == params.symboleLumiere)
        {
            cout << "lumières rallumées" << endl;
            sombre = false;
        }
        else if (mat[pos.ordonnee+1][pos.abscisse] == params.symbolePorte && ouvert == false) //va sur la porte
            cout << "la porte est fermée" << endl;
        else
        {
            mat[pos.ordonnee][pos.abscisse]=params.symboleVide;
            ++pos.ordonnee;
            //symbole = mat[pos.ordonnee][pos.abscisse];
            mat[pos.ordonnee][pos.abscisse]=params.symboleJoueur1;
        }
    }
    else if(tolower(deplacement) == params.toucheDroiteJ1)
    {
        if (pos.abscisse+1 >= mat[0].size() || mat[pos.ordonnee][pos.abscisse+1]== params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else if (mat[pos.ordonnee][pos.abscisse+1] == params.symboleLumiere)
        {
            cout << "lumières rallumées" << endl;
            sombre = false;
        }
        else if (mat[pos.ordonnee][pos.abscisse+1] == params.symbolePorte && ouvert == false) //va sur la porte
            cout << "la porte est fermée" << endl;
        else
        {
            mat[pos.ordonnee][pos.abscisse]=params.symboleVide;
            ++pos.abscisse;
            //symbole = mat[pos.ordonnee][pos.abscisse];
            mat[pos.ordonnee][pos.abscisse]=params.symboleJoueur1;
        }
    }
}


void moveToken2J (matrice2D & mat, char deplacement, position & pos1,
                 position & pos2, const parametres & params)
{
    if(tolower(deplacement) == params.toucheHautJ1)
    {
        if (pos1.ordonnee == 0 || mat[pos1.ordonnee-1][pos1.abscisse] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos1.ordonnee][pos1.abscisse]=params.symboleVide;
            --pos1.ordonnee;
            mat[pos1.ordonnee][pos1.abscisse]=params.symboleJoueur1;
        }
    }
    else if(tolower(deplacement) == params.toucheGaucheJ1)
    {
        if (pos1.abscisse == 0 || mat[pos1.ordonnee][pos1.abscisse-1] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos1.ordonnee][pos1.abscisse]=params.symboleVide;
            --pos1.abscisse;
            mat[pos1.ordonnee][pos1.abscisse]=params.symboleJoueur1;
        }
    }
    else if(tolower(deplacement) == params.toucheBasJ1)
    {
        if (pos1.ordonnee+1 >= mat.size() || mat[pos1.ordonnee+1][pos1.abscisse] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos1.ordonnee][pos1.abscisse]=params.symboleVide;
            ++pos1.ordonnee;
            mat[pos1.ordonnee][pos1.abscisse]=params.symboleJoueur1;
        }
    }
    else if(tolower(deplacement) == params.toucheDroiteJ1)
    {
        if (pos1.abscisse+1 >= mat[0].size() || mat[pos1.ordonnee][pos1.abscisse+1]== params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos1.ordonnee][pos1.abscisse]=params.symboleVide;
            ++pos1.abscisse;
            mat[pos1.ordonnee][pos1.abscisse]=params.symboleJoueur1;
        }
    }
    else if(tolower(deplacement) == params.toucheHautJ2)
    {
        if (pos2.ordonnee == 0 || mat[pos2.ordonnee-1][pos2.abscisse] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos2.ordonnee][pos2.abscisse]=params.symboleVide;
            --pos2.ordonnee;
            mat[pos2.ordonnee][pos2.abscisse]=params.symboleJoueur2;
        }
    }
    else if(tolower(deplacement) == params.toucheGaucheJ2)
    {
        if (pos2.abscisse == 0 || mat[pos2.ordonnee][pos2.abscisse-1] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos2.ordonnee][pos2.abscisse]=params.symboleVide;
            --pos2.abscisse;
            mat[pos2.ordonnee][pos2.abscisse]=params.symboleJoueur2;
        }
    }
    else if(tolower(deplacement) == params.toucheBasJ2)
    {
        if (pos2.ordonnee+1 >= mat.size() || mat[pos2.ordonnee+1][pos2.abscisse] == params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos2.ordonnee][pos2.abscisse]=params.symboleVide;
            ++pos2.ordonnee;
            mat[pos2.ordonnee][pos2.abscisse]=params.symboleJoueur2;
        }
    }
    else if(tolower(deplacement) == params.toucheDroiteJ2)
    {
        if (pos2.abscisse+1 >= mat[0].size() || mat[pos2.ordonnee][pos2.abscisse+1]== params.symboleMur)
        {
            cout << "mouvement illégal" << endl;
        }
        else
        {
            mat[pos2.ordonnee][pos2.abscisse]=params.symboleVide;
            ++pos2.abscisse;
            mat[pos2.ordonnee][pos2.abscisse]=params.symboleJoueur2;
        }
    }
}


// Fonction POSIX pour lire un caractère sans Entrée et sans l'afficher
char getch() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}

// D'après getch (A. Casali)
char getchDelai() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio);
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    new_tio.c_cc[VMIN] = 0;  // ne pas exiger de touche
    new_tio.c_cc[VTIME] = 1; // attendre au plus 1 dixième de seconde
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);

    if (read(STDIN_FILENO, &buf, 1) <= 0)
        buf = 0; // aucune touche

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);
    return buf;
}

map<string, char> chargerConfigYAML (const string & nomFichier, const map<string, char> & configDefaut)
{

    ifstream fConfig (nomFichier);
    if (!fConfig.is_open())
        return configDefaut;
    map<string, char> config;
    string ligne;
    while (getline(fConfig, ligne))
    {
        size_t pos = ligne.find(':');
        string cle = ligne.substr(0, pos);
        char touche = ligne[pos + 2];
        config.insert({cle, touche});
    }
    fConfig.close();
    return config;

}

void initParams (parametres & params, const string & nomFichierConfig)
{
    map<string, char> para = chargerConfigYAML(nomFichierConfig, kConfigDefaut);
    //Touches
    params.toucheHautJ1 = para["toucheHautJ1"];
    params.toucheBasJ1 = para["toucheBasJ1"];
    params.toucheDroiteJ1 = para["toucheDroiteJ1"];
    params.toucheGaucheJ1 = para["toucheGaucheJ1"];

    //Symboles
    params.symboleJoueur1 = para["symboleJoueur1"];
    params.symboleDrapeau = para["symboleDrapeau"];
    params.symboleMur = para["symboleMur"];
    params.symboleVide = para["symboleVide"];
    params.symboleGardes = para["symboleGardes"];
    params.symboleLumiere = para["symboleLumiere"];
    params.symboleCle = para["symboleCle"];

    //Couleurs
    params.couleurJoueur1 = para["couleurJoueur1"];
    params.couleurMur = para["couleurMur"];
    params.couleurVide = para["couleurVide"];
    params.couleurDrapeau = para["couleurDrapeau"];
    params.couleurLumiere = para["couleurLumiere"];
    params.couleurCle = para["couleurCle"];
}

void initParams2J (parametres & params, const string & nomFichierConfig)
{
    map<string, char> para = chargerConfigYAML(nomFichierConfig, kConfigDefaut);
    //Touches
    params.toucheHautJ1 = para["toucheHautJ1"];
    params.toucheBasJ1 = para["toucheBasJ1"];
    params.toucheDroiteJ1 = para["toucheDroiteJ1"];
    params.toucheGaucheJ1 = para["toucheGaucheJ1"];
    params.toucheHautJ2 = para["toucheHautJ2"];
    params.toucheBasJ2 = para["toucheBasJ2"];
    params.toucheDroiteJ2 = para["toucheDroiteJ2"];
    params.toucheGaucheJ2 = para["toucheGaucheJ2"];

    //Symboles
    params.symboleJoueur1 = para["symboleJoueur1"];
    params.symboleJoueur2 = para["symboleJoueur2"];
    params.symboleDrapeau = para["symboleDrapeau"];
    params.symboleMur = para["symboleMur"];
    params.symboleVide = para["symboleVide"];
    params.symboleGardes = para["symboleGardes"];
    params.symboleLumiere = para["symboleLumiere"];
    params.symboleCle = para["symboleCle"];

    //Couleurs
    params.couleurJoueur1 = para["couleurJoueur1"];
    params.couleurJoueur2 = para["couleurJoueur2"];
    params.couleurMur = para["couleurMur"];
    params.couleurVide = para["couleurVide"];
    params.couleurDrapeau = para["couleurDrapeau"];
    params.couleurLumiere = para["couleurLumiere"];
    params.couleurCle = para["couleurCle"];
}
void aleatoire(matrice2D & mat, const unsigned & nbligne, const unsigned & nbcolonne,
          position & joueur, position & drapeau, ushort & nbcoup, const string & nomFichierConfig, vector<gardes> & listeGardes)
{
    nbcoup = 0;
    parametres params;
    bool sombre = false;
    bool ouvert = false;
    if(nomFichierConfig!= " ")
        initParams(params, nomFichierConfig);
    genererLabyrinthe(mat, nbligne, nbcolonne, joueur, drapeau);
    visionClair(mat, joueur, params);
    while(!(joueur == drapeau))
    {

        char mouv;
        cout << "Saisissez un mouvement" << endl;
        mouv =getch();
        clearScreen();
        moveToken(mat, mouv, joueur, nbcoup, params, sombre, ouvert);
        visionClair(mat, joueur, params);
    }
    sonGagnant();
    cout << "Vous avez gagner en " << nbcoup << " coups !"<< endl;

    //Ajout du score
    cout << "Entrez votre pseudo" << endl;
    string pseudo;
    cin >> pseudo;
    score s;
    s.pseudo = pseudo;
    s.nbCoups = nbcoup;
    vector<score> scores = chargerScores("/amuhome/r26005590/Documents/SAE_CTF _Bien/CaptureTheFlag/scores");
    ajouterScore(scores, s);
    sauvegarderScores("/amuhome/r26005590/Documents/SAE_CTF _Bien/CaptureTheFlag/scores", scores);
}
void course2J(matrice2D & mat, const string & niveau, position & joueur1, position & joueur2,
              position & drapeau1, position & drapeau2, const string & nomFichierConfig)
{
    parametres params;
    if(nomFichierConfig!= " ")
        initParams2J(params, nomFichierConfig);
    initJeuFichier2J(niveau, mat, joueur1, joueur2, drapeau1, drapeau2, params);
    showmatrice2D(mat, params);
    while(!((joueur1 == drapeau1) || (joueur2 == drapeau2)))
    {

        char mouv;
        mouv =getch();
        clearScreen();
        moveToken2J(mat, mouv, joueur1, joueur2, params);
        showmatrice2D(mat, params);
    }
    sonGagnant();
    if (joueur1 == drapeau1)
        cout << "Bravo le joueur 1 a gagné";
    else
        cout << "Bravo le joueur 2 a gagné";
}

void chargerNiveau(matrice2D & mat, const unsigned & nbligne, const unsigned & nbcolonne,
               position & joueur, position & drapeau, ushort & nbcoup, const string & nomFichierConfig, vector<gardes> & listeGardes)
{
    nbcoup = 0;
    parametres params;
    bool sombre = false;
    bool ouvert = false;
    if(nomFichierConfig!= " ")
        initParams(params, nomFichierConfig);
    genererLabyrinthe(mat, nbligne, nbcolonne, joueur, drapeau);

    listeGardes.clear(); // pas de gardes restants d'un autre niveau

    const position depart = joueur;
    const vector<gardes> gardesDepart = listeGardes;
    unsigned compteur = 0;

    clearScreen();
    visionClair(mat, joueur, params);
    cout << "Saisissez un mouvement" << endl;

    while(!(joueur == drapeau))
    {
        char mouv = getchDelai();
        moveToken(mat, mouv, joueur, nbcoup, params, sombre, ouvert); // ne fait rien si mouv vaut 0
        if (collisionGarde(joueur, listeGardes))
            penaliteGarde(mat, joueur, depart, listeGardes, gardesDepart, nbcoup, params);

        ++compteur;
        if (compteur == kToursParPas) { // au tour des gardes
            for (gardes & garde : listeGardes)
                paterneGarde(mat, garde.posGarde, joueur, garde.nivGarde, garde.direction, params);
            if (collisionGarde(joueur, listeGardes))
                penaliteGarde(mat, joueur, depart, listeGardes, gardesDepart, nbcoup, params);
            compteur = 0;
        }

        if (mouv != 0 || compteur == 0) { // quelque chose a pu changer : on affiche
            if (!(joueur == drapeau))
                mat[drapeau.ordonnee][drapeau.abscisse] = params.symboleDrapeau;
            for (const gardes & garde : listeGardes)
                mat[garde.posGarde.ordonnee][garde.posGarde.abscisse] = params.symboleGardes;
            clearScreen();
            visionClair(mat, joueur, params);
            cout << "Saisissez un mouvement" << endl;
        }
    }
    sonGagnant();
    cout << "Vous avez gagné en " << nbcoup << " coups !" << endl;

    //Ajout du score
    cout << "Entrez votre pseudo" << endl;
    string pseudo;
    cin >> pseudo;
    score s;
    s.pseudo = pseudo;
    s.nbCoups = nbcoup;
    vector<score> scores = chargerScores("/amuhome/r26005590/Documents/SAE_CTF _Bien/CaptureTheFlag/scores");
    ajouterScore(scores, s);
    sauvegarderScores("/amuhome/r26005590/Documents/SAE_CTF _Bien/CaptureTheFlag/scores", scores);
}

void penaliteGarde(matrice2D & mat, position & joueur, const position & depart,
                   vector<gardes> & listeGardes, const vector<gardes> & gardesDepart,
                   ushort & nbCoup, const parametres & params){

    cout << "vous avez été touché !" << endl;

    mat[joueur.ordonnee][joueur.abscisse] = kEmpty ;

    for (gardes & garde : listeGardes) {
        mat[garde.posGarde.ordonnee][garde.posGarde.abscisse] = kEmpty ;
    }

    listeGardes = gardesDepart ;
    joueur = depart ;


    for (unsigned int i = 0; i < listeGardes.size(); ++i) {
        mat[listeGardes[i].posGarde.ordonnee][listeGardes[i].posGarde.abscisse] = params.symboleGardes ;
    }

    mat[depart.ordonnee][depart.abscisse] = params.symboleJoueur ;

    nbCoup = nbCoup + kPenaliteGarde ;
}
