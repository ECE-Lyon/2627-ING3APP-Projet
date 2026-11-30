/*
 * recrutement.h — Création de combattants au hasard.
 * Fichier de A1 (jours 3 et 5).
 */
#ifndef RECRUTEMENT_H
#define RECRUTEMENT_H

#include "combattant.h"

/* ---------- Jour 3 ---------- */
void genererNom(char nom[]);
void creerCombattantAleatoire(Combattant *pCombattant);

/* ---------- Jour 5 ---------- */
Combattant *creerParticipants(int nbParticipants);

#endif
