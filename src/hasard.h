/*
 * hasard.h — Tirages aléatoires et calcul des dégâts.
 * Fichier du BINÔME B (jour 1).
 */
#ifndef HASARD_H
#define HASARD_H

int tirerEntre(int min, int max);
int tirerPourcentage(int pourcentage);
int calculerDegatsDeBase(int attaque, int defense);
int calculerDegats(int attaque, int defense);

#endif
