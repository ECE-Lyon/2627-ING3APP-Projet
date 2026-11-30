/*
 * strategie.h — Choix des actions pendant un combat.
 * Fichier de B1 (jours 2 et 3).
 */
#ifndef STRATEGIE_H
#define STRATEGIE_H

#include "combattant.h"

/* ---------- Jour 2 ---------- */
int choisirActionEnnemi(Combattant moi, Combattant adversaire);

/* ---------- Jour 3 ---------- */
int choisirActionJoueur(Combattant joueur);

#endif
