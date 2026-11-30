/*
 * combat.h — Déroulement d'un combat.
 * Fichier de A2 (jours 2 et 3).
 */
#ifndef COMBAT_H
#define COMBAT_H

#include "combattant.h"

/* ---------- Jour 2 ---------- */
void jouerTour(Combattant *pActeur, Combattant *pCible, int action, int afficher);

/* ---------- Jour 3 ---------- */
int combattre(Combattant *pCombattant1, Combattant *pCombattant2, int afficher);

#endif
