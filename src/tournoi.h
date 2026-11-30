/*
 * tournoi.h — Organisation d'un tournoi : chaque participant affronte tous les autres.
 * Fichier de B2 (jours 1, 3, 4 et 5).
 */
#ifndef TOURNOI_H
#define TOURNOI_H

#include "combattant.h"

typedef struct {
    int indice1;     /* case du premier combattant dans le tableau des participants */
    int indice2;     /* case du second combattant */
    int vainqueur;   /* case du vainqueur (indice1 ou indice2), -1 tant que non jouée */
} Rencontre;

/* ---------- Jour 1 ---------- */
int planifierRencontres(int nbParticipants, Rencontre rencontres[]);

/* ---------- Jour 3 ---------- */
void remettreEnForme(Combattant *pCombattant);

/* ---------- Jour 4 ---------- */
void jouerTournoi(Combattant participants[], Rencontre rencontres[], int nbRencontres);

/* ---------- Jour 5 ---------- */
Rencontre *creerRencontres(int nbParticipants, int *pNbRencontres);

#endif
