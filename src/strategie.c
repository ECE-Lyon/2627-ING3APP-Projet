/*
 * strategie.c — Fichier du BINÔME B (jour 2).
 * Les tests sont dans tests/test_strategie.c.
 */
#include <stdio.h>
#include <string.h>
#include "strategie.h"
#include "hasard.h"
#include "saisie.h"

/* ===================== TODO(etudiant) — Jour 2 — Binôme B =====================
 * But       : l'« intelligence artificielle » d'un combattant contrôlé par l'ordinateur.
 * Reçoit    : moi : le combattant qui doit choisir ; adversaire : celui d'en face.
 *             (par valeur : on ne modifie personne, on choisit seulement.)
 * Renvoie   : ACTION_ATTAQUE, ACTION_DEFENSE ou ACTION_POTION, selon ces règles,
 *             testées DANS CET ORDRE :
 *             1. si un coup de base suffit à achever l'adversaire (ses PV sont inférieurs ou
 *                égaux aux dégâts de base que je lui ferais) -> ACTION_ATTAQUE ;
 *             2. sinon, s'il me reste SEUIL_POTION_IA % de mes PV max ou moins, et au moins
 *                une potion -> ACTION_POTION ;
 *             3. sinon, dans POURCENTAGE_DEFENSE_IA % des cas -> ACTION_DEFENSE ;
 *             4. sinon -> ACTION_ATTAQUE.
 * Exemples  : moi 30/100 PV, 1 potion, adversaire 80 PV -> ACTION_POTION (30 % exactement)
 *             moi 31/100 PV, 1 potion                   -> pas de potion (31 % > 30 %)
 *             moi 36/120 PV, 1 potion                   -> ACTION_POTION (36/120 = 30 %)
 *             moi 10/100 PV, 1 potion, adversaire 3 PV  -> ACTION_ATTAQUE (règle 1)
 * Pistes    : Que vaut 30 / 100 en C ? Comment comparer deux pourcentages SANS division ?
 *             (Indice : multipliez des deux côtés.)
 * Tests     : testIaAcheveAdversaire, testIaBoitSousLeSeuil, testIaNeBoitPasAuDessus,
 *             testIaSeuilAvecPvMax120, testIaSansPotion, testIaSeProtegeParfois
 * ============================================================================== */
int choisirActionEnnemi(Combattant moi, Combattant adversaire) {
    (void)moi; (void)adversaire; /* à supprimer */
    return ACTION_ATTAQUE;
}

/* ===================== TODO(etudiant) — Jour 2 — Binôme B =====================
 * But       : demander au joueur humain ce qu'il veut faire.
 * Reçoit    : joueur (par valeur, pour connaître son nombre de potions).
 * Effet     : affiche un menu, par exemple :
 *                 1. Attaquer
 *                 2. Se proteger
 *                 3. Boire une potion (reste 2)
 *             puis lit le choix avec lireEntier (saisie.h).
 *             S'il choisit une potion alors qu'il n'en a plus, on affiche "Plus de potion !"
 *             et on redemande.
 * Renvoie   : ACTION_ATTAQUE, ACTION_DEFENSE ou ACTION_POTION.
 * Pistes    : Quelle boucle s'exécute au moins une fois ?
 *             Le menu affiche 1, 2, 3 : est-ce une bonne idée d'écrire « return choix; »
 *             directement ? Que se passe-t-il si quelqu'un change ACTION_POTION en 7 ?
 * Tests     : aucun (saisie au clavier) : testez en jouant.
 * ============================================================================== */
int choisirActionJoueur(Combattant joueur) {
    (void)joueur; /* à supprimer */
    return ACTION_ATTAQUE;
}

/* ===================== TODO(etudiant) — Jour 2 — Binôme B =====================
 * But       : écrire dans texte le verbe qui décrit une action, pour l'affichage du combat.
 * Reçoit    : action ; texte : tableau d'au moins 20 caractères (MODIFIÉ).
 * Effet     : ACTION_ATTAQUE -> "attaque", ACTION_DEFENSE -> "se protege",
 *             ACTION_POTION -> "boit une potion", toute autre valeur -> "hesite".
 * Pistes    : On ne peut pas écrire texte = "attaque"; : pourquoi ? Quelle fonction de
 *             string.h copie une chaîne ? Un switch est parfait ici.
 * Tests     : testTexteActions, testTexteActionInconnue
 * ============================================================================== */
void texteAction(int action, char texte[]) {
    (void)action; /* à supprimer */
    texte[0] = '\0';
}
