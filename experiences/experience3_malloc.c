/*
 * Expérience 3 (jour 5) — La solution : l'allocation dynamique avec malloc et free.
 *
 * Programme fourni, indépendant du jeu : c'est l'EXEMPLE à lire attentivement avant
 * d'écrire vos fonctions du jour 5. Configuration CLion : « experience3_malloc ».
 *
 * L'arène vend des billets. Le nombre de spectateurs n'est connu qu'à l'exécution
 * (il est saisi au clavier) et peut être énorme : 5 millions de billets, c'est 40 Mo.
 *
 * malloc (stdlib.h) réserve de la mémoire dans le TAS : une zone bien plus grande que la pile
 * (toute la mémoire libre de l'ordinateur), et dont on décide soi-même :
 *   - la TAILLE, pendant l'exécution du programme ;
 *   - la DURÉE DE VIE : la mémoire reste réservée jusqu'à ce qu'on appelle free, même après
 *     la fin de la fonction qui l'a demandée.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NB_MAX_SPECTATEURS 5000000
#define PRIX_MIN 10
#define PRIX_MAX 50

typedef struct {
    int numeroPlace;
    int prix;
} Billet;

/* Crée un tableau de nbBillets billets, de la taille demandée, et le renvoie.
 * Renvoie NULL si nbBillets < 1 ou si la mémoire manque.
 * C'est l'appelant qui devra libérer le tableau avec free. */
Billet *vendreBillets(int nbBillets) {
    Billet *billets;   /* un pointeur : il contiendra l'adresse du début du tableau */
    int i;

    if (nbBillets < 1) {
        return NULL;
    }

    /* malloc reçoit un nombre d'OCTETS : nombre de cases x taille d'une case.
     * Elle renvoie l'adresse de la zone réservée, ou NULL si elle n'a pas pu la réserver. */
    billets = malloc(nbBillets * sizeof(Billet));
    if (billets == NULL) {
        return NULL;
    }

    /* Ensuite, on l'utilise EXACTEMENT comme un tableau automatique. */
    for (i = 0; i < nbBillets; i++) {
        billets[i].numeroPlace = i + 1;
        billets[i].prix = PRIX_MIN + rand() % (PRIX_MAX - PRIX_MIN + 1);
    }
    return billets;   /* pas d'erreur ici : la zone existe toujours après la fin de la fonction */
}

int main(void) {
    Billet *billets;
    int nbSpectateurs;
    long recette = 0;   /* long : la somme peut dépasser la capacité d'un int */
    int i;

    srand((unsigned int)time(NULL));

    printf("Combien de spectateurs (1 a %d) ? ", NB_MAX_SPECTATEURS);
    if (scanf("%d", &nbSpectateurs) != 1 || nbSpectateurs < 1 || nbSpectateurs > NB_MAX_SPECTATEURS) {
        printf("Saisie invalide.\n");
        return 1;
    }

    billets = vendreBillets(nbSpectateurs);
    if (billets == NULL) {
        printf("Memoire insuffisante !\n");
        return 1;
    }
    printf("%d billets crees : %d Ko dans le tas.\n",
           nbSpectateurs, (int)(nbSpectateurs * sizeof(Billet) / 1024));

    for (i = 0; i < nbSpectateurs; i++) {
        recette += billets[i].prix;
    }
    printf("Place %d : %d euros. Recette totale : %ld euros.\n",
           billets[nbSpectateurs - 1].numeroPlace, billets[nbSpectateurs - 1].prix, recette);

    /* On rend la mémoire quand on n'en a plus besoin. Après free, le pointeur contient toujours
     * l'ancienne adresse, mais on n'a plus le droit de s'en servir : on le remet à NULL. */
    free(billets);
    billets = NULL;

    printf("Fin normale du programme.\n");
    return 0;
}
