/*
 * combattant.h — Le type Combattant, sa création et son affichage.
 * Fichier de A1 (jours 1 et 2).
 */
#ifndef COMBATTANT_H
#define COMBATTANT_H

#include "parametres.h"

typedef struct {
    char nom[TAILLE_NOM];   /* chaîne de caractères terminée par '\0' */
    int pv;                 /* points de vie actuels, entre 0 et pvMax */
    int pvMax;              /* points de vie maximum */
    int attaque;            /* force des coups donnés */
    int defense;            /* résistance aux coups reçus */
    int potions;            /* nombre de potions de soin restantes */
    int enDefense;          /* 1 si le combattant s'est protégé à son dernier tour, 0 sinon */
    int estHumain;          /* 1 si c'est le joueur (choix au clavier), 0 si c'est l'ordinateur */
    int victoires;          /* nombre de combats gagnés pendant un tournoi */
} Combattant;

/* ---------- Jour 1 ---------- */
void initialiserCombattant(Combattant *pCombattant, const char nom[], int pvMax, int attaque, int defense);
int estVivant(Combattant combattant);

/* ---------- Jour 2 ---------- */
void construireBarrePv(int pv, int pvMax, char barre[]);

/* ---------- Fourni ---------- */
void afficherCombattant(Combattant combattant);

#endif
