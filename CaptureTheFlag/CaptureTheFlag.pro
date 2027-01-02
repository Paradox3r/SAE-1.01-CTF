
QT -= gui

CONFIG += c++17 console
CONFIG -= app_bundle

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

SOURCES += \
    Sources/menu.cpp \
    Sources/main.cpp \
    Sources/labyrinthe.cpp \
    Sources/affichage.cpp \
    Sources/jeu.cpp \
    Sources/chemin.cpp \
    Sources/scores.cpp \
    Sources/musiques.cpp \
    Sources/animation.cpp

HEADERS += \
    En-têtes/menu.h \
    En-têtes/animation.h \
    En-têtes/type.h \
    En-têtes/constantes.h \
    En-têtes/labyrinthe.h \
    En-têtes/affichage.h \
    En-têtes/jeu.h \
    En-têtes/chemin.h \
    En-têtes/scores.h \
    En-têtes/musiques.h \

INCLUDEPATH += En-têtes

DISTFILES += \
    regles.txt \
    niveaux/niveau1.yaml \
    niveaux/niveau2.yaml \
    niveaux/niveau3.yaml \
    niveaux/niveau4.yaml \
    niveaux/niveau5.yaml

LIBS += -lsfml-audio -lsfml-system
QMAKE_CXXFLAGS += -Wall -Wextra -pedantic
