/*
 * main.c — Point d'entrée du jeu Arène.
 *
 * Fichier fourni, SAUF la fonction lancerGrandTournoi (jour 5, toute l'équipe).
 * Lisez-le dès le jour 1 : il montre dans quel ordre vos fonctions sont appelées.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "parametres.h"
#include "saisie.h"
#include "combattant.h"
#include "combat.h"
#include "recrutement.h"
#include "tournoi.h"
#include "classement.h"

void lancerCombatRapide(void);
void lancerTournoi(void);
void lancerGrandTournoi(void);

int main(void) {
    int choix;

    /* Initialise le générateur de nombres aléatoires avec l'heure actuelle, pour que chaque
     * partie soit différente. UNE SEULE FOIS dans tout le programme : jamais ailleurs. */
    srand((unsigned int)time(NULL));

    do {
        printf("\n========== ARENE ==========\n");
        printf("1. Combat rapide          (jour 3)\n");
        printf("2. Tournoi, %d au plus     (jour 4)\n", NB_MAX_PARTICIPANTS);
        printf("3. Grand tournoi          (jour 5)\n");
        printf("0. Quitter\n");
        choix = lireEntier(0, 3);

        switch (choix) {
            case 1:
                lancerCombatRapide();
                break;
            case 2:
                lancerTournoi();
                break;
            case 3:
                lancerGrandTournoi();
                break;
            default:
                printf("A bientot dans l'arene !\n");
                break;
        }
    } while (choix != 0);

    return 0;
}

/* Le joueur choisit le nom de son champion et affronte un adversaire tiré au hasard. */
void lancerCombatRapide(void) {
    Combattant joueur;
    Combattant ennemi;
    char nom[TAILLE_NOM];
    int resultat;

    printf("Nom de votre champion : ");
    lireTexte(nom, TAILLE_NOM);
    initialiserCombattant(&joueur, nom, PV_JOUEUR, ATTAQUE_JOUEUR, DEFENSE_JOUEUR);
    joueur.estHumain = 1;

    creerCombattantAleatoire(&ennemi);
    printf("\nVotre adversaire :\n");
    afficherCombattant(ennemi);
    printf("\n");

    resultat = combattre(&joueur, &ennemi, 1);

    switch (resultat) {
        case 1:
            printf("\n*** VICTOIRE ! %s triomphe dans l'arene. ***\n", joueur.nom);
            break;
        case 2:
            printf("\n*** DEFAITE... %s l'emporte. ***\n", ennemi.nom);
            break;
        default:
            printf("Le combat n'est pas encore programme (jour 3).\n");
            break;
    }
}

/* Tournoi entre ordinateurs : chacun affronte tous les autres, puis on affiche le classement.
 * Tableaux AUTOMATIQUES : leur taille est fixée à la compilation (NB_MAX_...). */
void lancerTournoi(void) {
    Combattant participants[NB_MAX_PARTICIPANTS];
    Rencontre rencontres[NB_MAX_RENCONTRES];
    int nbParticipants;
    int nbRencontres;
    int i;
    int k;

    printf("Combien de participants ?\n");
    nbParticipants = lireEntier(2, NB_MAX_PARTICIPANTS);

    nbRencontres = planifierRencontres(nbParticipants, rencontres);
    if (nbRencontres == 0) {
        printf("Le tournoi n'est pas encore programme (jour 4).\n");
        return;
    }

    printf("\nLes participants :\n");
    for (i = 0; i < nbParticipants; i++) {
        creerCombattantAleatoire(&participants[i]);
        afficherCombattant(participants[i]);
    }

    jouerTournoi(participants, rencontres, nbRencontres);

    /* Affichage AVANT le tri : après le tri, les indices des rencontres ne correspondraient
     * plus aux bonnes cases du tableau participants. */
    printf("\nLes %d rencontres :\n", nbRencontres);
    for (k = 0; k < nbRencontres; k++) {
        printf("  %-10s contre %-10s -> victoire de %s\n",
               participants[rencontres[k].indice1].nom,
               participants[rencontres[k].indice2].nom,
               rencontres[k].vainqueur >= 0 ? participants[rencontres[k].vainqueur].nom : "?");
    }

    trierParVictoires(participants, nbParticipants);
    printf("\nClassement final :\n");
    afficherClassement(participants, nbParticipants, nbParticipants);
}

/* ===================== TODO(etudiant) — Jour 5 — Toute l'équipe =====================
 * But       : un tournoi dont le nombre de participants est choisi par le joueur pendant
 *             l'exécution, entre 2 et NB_MAX_GRAND_TOURNOI (essayez 2000 !).
 * Étapes    : 1. demander le nombre de participants ;
 *             2. créer le tableau des participants (creerParticipants, binôme B) et celui des
 *                rencontres (creerRencontres, binôme A) ;
 *             3. si l'un des deux vaut NULL : afficher un message, libérer ce qui a été créé
 *                et quitter la fonction ;
 *             4. afficher le nombre de rencontres et la mémoire occupée par les deux tableaux,
 *                en kilo-octets (sizeof) ;
 *             5. jouer le tournoi, trier, afficher les 10 premiers du classement ;
 *             6. libérer les deux tableaux.
 * Pistes    : Comparez avec lancerTournoi juste au-dessus : qu'est-ce qui change, et pourquoi ?
 *             Que se passe-t-il si on oublie l'étape 6 et qu'on lance 50 grands tournois ?
 *             free(NULL) ne fait rien : est-ce utile à l'étape 3 ?
 * Tests     : aucun : lancez le mode 3 avec 5, puis 2000 participants.
 * ===================================================================================== */
void lancerGrandTournoi(void) {
    printf("Le grand tournoi n'est pas encore programme (jour 5).\n");
}
