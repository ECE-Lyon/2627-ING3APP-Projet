/*
 * actions.h — Ce qu'un combattant peut subir ou faire : recevoir des coups, se soigner, attaquer.
 * Fichier de A2 (jour 1).
 */
#ifndef ACTIONS_H
#define ACTIONS_H

#include "combattant.h"

/* ---------- Jour 1 ---------- */
int subirDegats(Combattant *pCombattant, int degats);
int boirePotion(Combattant *pCombattant);

/* ---------- Fourni ---------- */
int attaquer(Combattant *pAttaquant, Combattant *pDefenseur);

#endif
