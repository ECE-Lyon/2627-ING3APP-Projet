/*
 * combat.h — Déroulement d'un combat.
 * Fichier du BINÔME A (jour 3).
 */
#ifndef COMBAT_H
#define COMBAT_H

#include "combattant.h"

void jouerTour(Combattant *pActeur, Combattant *pCible, int action, int afficher);
int combattre(Combattant *pCombattant1, Combattant *pCombattant2, int afficher);

#endif
