QT -= gui

CONFIG += c++17 console
CONFIG -= app_bundle

# Aucun warning toléré
QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

SOURCES += \
    main.cpp \
    labyrinthe.cpp \
    affichage.cpp \
    jeu.cpp \
    chemin.cpp \
    scores.cpp

HEADERS += \
    type.h \
    constantes.h \
    labyrinthe.h \
    affichage.h \
    jeu.h \
    chemin.h \
    scores.h

DISTFILES += \
    regles.txt \
    niveaux/niveau1.yaml \
    niveaux/niveau2.yaml \
    niveaux/niveau3.yaml \
    niveaux/niveau4.yaml \
    niveaux/niveau5.yaml
