/*
 * main.c — Point d'entrée du jeu Arène.
 *
 * Fichier fourni : vous n'avez pas à le modifier, mais vous devez savoir l'expliquer.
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
#include "finale.h"
#include "annonce.h"

Combattant combattantParDefaut(void);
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

/* Un combattant « vide », qui sert de valeur de départ : tant que les fonctions qui créent les
 * combattants ne sont pas écrites, le jeu affiche "?" au lieu de valeurs imprévisibles. */
Combattant combattantParDefaut(void) {
    Combattant combattant = {"?", 0, 1, 0, 0, 0, 0, 0, 0};   /* champs dans l'ordre de combattant.h */

    return combattant;
}

/* Le joueur choisit le nom de son champion et affronte un adversaire tiré au hasard. */
void lancerCombatRapide(void) {
    Combattant joueur = combattantParDefaut();
    Combattant ennemi = combattantParDefaut();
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
        participants[i] = combattantParDefaut();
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

/* Grand tournoi : le nombre de participants est choisi PENDANT l'exécution, de 2 à
 * NB_MAX_GRAND_TOURNOI. Les tableaux sont donc créés avec malloc (jour 5) et libérés avec free.
 * Comparez avec lancerTournoi, juste au-dessus : qu'est-ce qui change, et pourquoi ? */
void lancerGrandTournoi(void) {
    Combattant *participants;
    Rencontre *rencontres;
    Combattant *finalistes;
    Rencontre *rencontresFinale;
    char *annonce;
    int nbParticipants;
    int nbRencontres = 0;
    int nbRencontresFinale = 0;
    int i;

    printf("Combien de participants ?\n");
    nbParticipants = lireEntier(NB_FINALISTES, NB_MAX_GRAND_TOURNOI);

    /* 1. Les deux grands tableaux, de la taille choisie par le joueur. */
    participants = creerParticipants(nbParticipants);
    rencontres = creerRencontres(nbParticipants, &nbRencontres);
    if (participants == NULL || rencontres == NULL) {
        printf("Le grand tournoi n'est pas encore programme (jour 5), ou la memoire manque.\n");
        free(participants);   /* free(NULL) ne fait rien : pas besoin de tester avant */
        free(rencontres);
        return;
    }
    printf("%d participants, %d rencontres : %d Ko reserves avec malloc.\n",
           nbParticipants, nbRencontres,
           (int)((nbParticipants * sizeof(Combattant) + nbRencontres * sizeof(Rencontre)) / 1024));
    printf("Le tournoi commence (quelques secondes)...\n");

    /* 2. Le tournoi, puis le classement des 10 premiers. */
    jouerTournoi(participants, rencontres, nbRencontres);
    trierParVictoires(participants, nbParticipants);
    printf("\nLes 10 meilleurs :\n");
    afficherClassement(participants, nbParticipants, 10);

    /* 3. On garde une COPIE des meilleurs, puis on libère les grands tableaux devenus inutiles. */
    finalistes = copierMeilleurs(participants, nbParticipants, NB_FINALISTES);
    free(participants);
    participants = NULL;
    free(rencontres);
    rencontres = NULL;
    if (finalistes == NULL) {
        printf("La finale n'est pas encore programmee (jour 5).\n");
        return;
    }

    /* 4. La finale entre les NB_FINALISTES meilleurs, qui repartent de zéro victoire. */
    rencontresFinale = creerRencontres(NB_FINALISTES, &nbRencontresFinale);
    if (rencontresFinale == NULL) {
        free(finalistes);
        return;
    }
    for (i = 0; i < NB_FINALISTES; i++) {
        finalistes[i].victoires = 0;
    }
    jouerTournoi(finalistes, rencontresFinale, nbRencontresFinale);
    trierParVictoires(finalistes, NB_FINALISTES);
    printf("\nLa finale :\n");
    afficherClassement(finalistes, NB_FINALISTES, NB_FINALISTES);

    /* 5. L'annonce du champion, dans une chaîne créée à la bonne taille. */
    annonce = creerAnnonce(finalistes[0].nom);
    if (annonce != NULL) {
        printf("\n%s\n", annonce);
    }

    /* 6. Chaque malloc a son free. */
    free(annonce);
    free(finalistes);
    free(rencontresFinale);
}
