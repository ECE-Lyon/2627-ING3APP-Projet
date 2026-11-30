/*
 * Expérience 1 (jour 5) — Un tableau automatique trop grand.
 *
 * Programme fourni, indépendant du jeu. Lancez-le avec la configuration CLion
 * « experience1_pile », puis suivez les consignes de docs/jour-5.md.
 *
 * Rappel : un tableau automatique (déclaré dans une fonction) est rangé dans la PILE,
 * une zone de mémoire réservée au programme pour ses variables locales. Elle est PETITE :
 * environ 1 Mo sous Windows, 8 Mo sous macOS et Linux.
 */
#include <stdio.h>

/* On veut pouvoir organiser un tournoi jusqu'à 3000 participants.
 * Avec un tableau automatique, il faut prévoir la taille MAXIMUM dès la compilation. */
#define NB_MAX_PARTICIPANTS 3000
#define NB_MAX_RENCONTRES   (NB_MAX_PARTICIPANTS * (NB_MAX_PARTICIPANTS - 1) / 2)

typedef struct {
    int indice1;
    int indice2;
    int vainqueur;
} Rencontre;

void preparerTournoi(int nbParticipants) {
    Rencontre rencontres[NB_MAX_RENCONTRES];   /* le tableau est créé ici, dans la pile */
    int nbRencontres = 0;
    int i;
    int j;

    for (i = 0; i < nbParticipants; i++) {
        for (j = i + 1; j < nbParticipants; j++) {
            rencontres[nbRencontres].indice1 = i;
            rencontres[nbRencontres].indice2 = j;
            rencontres[nbRencontres].vainqueur = -1;
            nbRencontres++;
        }
    }
    printf("Tournoi pret : %d rencontres planifiees, la derniere oppose %d a %d.\n",
           nbRencontres, rencontres[nbRencontres - 1].indice1, rencontres[nbRencontres - 1].indice2);
}

int main(void) {
    int nbParticipants;

    printf("Une rencontre occupe %d octets.\n", (int)sizeof(Rencontre));
    printf("Le tableau de %d rencontres occupe donc %d Ko.\n",
           NB_MAX_RENCONTRES, (int)(NB_MAX_RENCONTRES * sizeof(Rencontre) / 1024));

    printf("Combien de participants (2 a %d) ? ", NB_MAX_PARTICIPANTS);
    if (scanf("%d", &nbParticipants) != 1 || nbParticipants < 2 || nbParticipants > NB_MAX_PARTICIPANTS) {
        printf("Saisie invalide.\n");
        return 1;
    }

    printf("Preparation du tournoi...\n");
    fflush(stdout);   /* force l'affichage immédiat des printf précédents, avant un éventuel plantage */
    preparerTournoi(nbParticipants);
    printf("Fin normale du programme.\n");
    return 0;
}
