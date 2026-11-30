/*
 * saisie.c — Lecture au clavier (fichier fourni).
 *
 * Vous n'avez pas à le modifier, mais vous devez savoir l'expliquer à l'oral :
 * pourquoi vider la ligne ? que renvoie scanf ? pourquoi taille - 1 ?
 */
#include <stdio.h>
#include "saisie.h"

/* Jette tous les caractères restants jusqu'à la fin de la ligne (touche Entrée comprise).
 * Sans cela, si l'utilisateur tape "abc", scanf("%d") échoue, laisse "abc" en attente,
 * et la boucle de lireEntier relirait les mêmes lettres à l'infini. */
void viderLigne(void) {
    int caractere;

    do {
        caractere = getchar();
    } while (caractere != '\n' && caractere != EOF);
}

/* Demande un entier entre min et max (inclus) jusqu'à obtenir une saisie correcte.
 * Renvoie l'entier saisi. Si l'entrée est fermée (EOF), renvoie min. */
int lireEntier(int min, int max) {
    int valeur = min;
    int nbLus;   /* scanf renvoie le nombre de valeurs qu'il a réussi à lire (ici 0 ou 1) */
    int correct = 0;

    while (!correct) {
        printf("Votre choix (%d a %d) : ", min, max);
        nbLus = scanf("%d", &valeur);
        if (nbLus == EOF) {
            return min;
        }
        viderLigne();
        correct = (nbLus == 1 && valeur >= min && valeur <= max);
        if (!correct) {
            printf("Saisie invalide.\n");
        }
    }
    return valeur;
}

/* Lit une ligne de texte (espaces compris) et la range dans texte, terminée par '\0'.
 * taille est la taille du tableau texte : on lit au plus taille - 1 caractères,
 * les caractères en trop sont ignorés. */
void lireTexte(char texte[], int taille) {
    int i = 0;
    int caractere = getchar();

    while (caractere != '\n' && caractere != EOF) {
        if (i < taille - 1) {
            texte[i] = (char)caractere;
            i++;
        }
        caractere = getchar();
    }
    texte[i] = '\0';
}
