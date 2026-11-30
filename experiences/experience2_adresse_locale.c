/*
 * Expérience 2 (jour 4) — Une fonction ne peut pas renvoyer son tableau automatique.
 *
 * Programme fourni, indépendant du jeu. Lancez-le avec la configuration CLion
 * « experience2_adresse_locale », puis suivez les consignes de docs/jour-4.md.
 *
 * Le format %p de printf affiche une adresse (en hexadécimal) ; on lui donne l'adresse
 * convertie en (void *), le type « adresse de n'importe quoi ».
 *
 * ATTENTION : ce programme contient une ERREUR VOLONTAIRE. Lisez bien les avertissements
 * (warnings) du compilateur dans l'onglet « Messages » de CLion.
 */
#include <stdio.h>

#define NB_MAX_SCORES 100

/* On voudrait une fonction qui CRÉE un tableau de scores et le renvoie à l'appelant. */
int *creerScores(int nbScores) {
    int scores[NB_MAX_SCORES];   /* tableau automatique : il disparaît à la fin de la fonction */
    int i;

    for (i = 0; i < nbScores; i++) {
        scores[i] = 10 * (i + 1);
    }
    printf("Dans creerScores : scores[0] = %d, adresse du tableau = %p\n", scores[0], (void *)scores);
    return scores;   /* ERREUR VOLONTAIRE : on renvoie l'adresse d'une variable locale */
}

/* Une autre fonction quelconque, qui utilise elle aussi la pile. */
void faireAutreChose(void) {
    int brouillon[NB_MAX_SCORES];
    int i;

    for (i = 0; i < NB_MAX_SCORES; i++) {
        brouillon[i] = -1;
    }
    printf("faireAutreChose a utilise la pile (brouillon[0] = %d).\n", brouillon[0]);
}

int main(void) {
    int *scores = creerScores(5);
    int i;

    printf("Dans main : adresse recue = %p\n", (void *)scores);
    faireAutreChose();

    printf("Les 5 scores devraient valoir 10 20 30 40 50 :\n");
    fflush(stdout);   /* force l'affichage immédiat des printf précédents, avant un éventuel plantage */
    for (i = 0; i < 5; i++) {
        printf("%d ", scores[i]);
    }
    printf("\nFin normale du programme.\n");
    return 0;
}
