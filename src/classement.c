/*
 * classement.c — Fichier du BINÔME B (jour 4).
 * Les tests sont dans tests/test_classement.c.
 */
#include <stdio.h>
#include <string.h>
#include "classement.h"

/* ===================== TODO(etudiant) — Jour 4 — Binôme B =====================
 * But       : trier les participants du meilleur au moins bon.
 * Reçoit    : participants (MODIFIÉ : les cases changent de place) ; nbParticipants.
 * Effet     : après l'appel, les participants sont rangés par nombre de victoires
 *             DÉCROISSANT. En cas d'égalité, par ordre ALPHABÉTIQUE du nom.
 * Exemples  : {Kazor 2, Bul 5, Mira 2} -> {Bul 5, Kazor 2, Mira 2}
 * Pistes    : Le tri par sélection (ou le tri à bulles) vu en cours convient très bien.
 *             Une structure s'échange comme un int : Combattant temporaire = participants[i];
 *             Comparer deux chaînes avec < ne compare pas les lettres : quelle fonction
 *             de string.h le fait ? Que renvoie-t-elle ?
 * Tests     : testTriVictoiresDecroissantes, testTriEgaliteAlphabetique, testTriDejaTrie,
 *             testTriUnSeul
 * ============================================================================== */
void trierParVictoires(Combattant participants[], int nbParticipants) {
    (void)participants; (void)nbParticipants; /* à supprimer */
}

/* ===================== TODO(etudiant) — Jour 4 — Binôme B =====================
 * But       : afficher le classement (participants déjà triés), par exemple :
 *                 Rang  Nom             Victoires
 *                    1  Drathagon               6
 *                    2  Kazor                   5
 *                    2  Mibul                   5
 *                    4  Elrok                   3
 *             Deux combattants ex aequo ont le MÊME rang, et le suivant « saute » un rang.
 * Reçoit    : participants (triés) ; nbParticipants ;
 *             nbLignesMax : nombre maximum de lignes à afficher (au grand tournoi du jour 5,
 *             on n'affichera que les 10 premiers sur 2000).
 * Pistes    : Le rang d'un participant dépend du participant précédent : comment ?
 *             Combien de lignes afficher si nbParticipants < nbLignesMax ? (ternaire)
 * Tests     : aucun (affichage) : vérifiez avec le mode Tournoi du jeu.
 * ============================================================================== */
void afficherClassement(Combattant participants[], int nbParticipants, int nbLignesMax) {
    (void)participants; (void)nbParticipants; (void)nbLignesMax; /* à supprimer */
}
