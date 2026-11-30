/*
 * tournoi.h — Organisation d'un tournoi : chaque participant affronte tous les autres.
 * Fichier du BINÔME A (jours 4 et 5).
 */
#ifndef TOURNOI_H
#define TOURNOI_H

#include "combattant.h"

typedef struct {
    int indice1;     /* case du premier combattant dans le tableau des participants */
    int indice2;     /* case du second combattant */
    int vainqueur;   /* case du vainqueur (indice1 ou indice2), -1 tant que non jouée */
} Rencontre;

/* ---------- Jour 4 ---------- */
int planifierRencontres(int nbParticipants, Rencontre rencontres[]);
void jouerTournoi(Combattant participants[], Rencontre rencontres[], int nbRencontres);

/* ---------- Jour 5 ---------- */
Rencontre *creerRencontres(int nbParticipants, int *pNbRencontres);

#endif
