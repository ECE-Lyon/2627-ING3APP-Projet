/*
 * strategie.h — Choix des actions pendant un combat.
 * Fichier du BINÔME B (jour 2).
 */
#ifndef STRATEGIE_H
#define STRATEGIE_H

#include "combattant.h"

int choisirActionEnnemi(Combattant moi, Combattant adversaire);
int choisirActionJoueur(Combattant joueur);
void texteAction(int action, char texte[]);

#endif
