#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ===================== CONSTANTES ===================== */

#define NB_CARTES        60   /* 4 couleurs x 13 cartes + 4 (+4) + 4 jokers */
#define NB_JOUEURS_MAX   4
#define NB_CARTES_DEPART 7

/* NOIR = incolore (+4 et joker) */
#define ROUGE 0
#define BLEU  1
#define VERT  2
#define JAUNE 3
#define NOIR  4

/* valeurs 0 a 9 = cartes numerotees */
#define PLUS2     10
#define INVERSION 11
#define PASSE     12
#define PLUS4     13
#define JOKER     14

/* ===================== TYPES ===================== */

typedef struct {
    int couleur;
    int valeur;
} Carte;

/* pioche, puits et main des joueurs */
typedef struct {
    Carte cartes[NB_CARTES];
    int nb;
} Paquet;

typedef struct {
    Paquet joueurs[NB_JOUEURS_MAX];  /* la main de chaque joueur */
    int nb_joueurs;
    Paquet pioche;
    Paquet puits;          /* derniere carte = carte du dessus */
    int courant;           /* joueur dont c'est le tour */
    int sens;              /* 1 ou -1 */
    int couleur;           /* couleur a jouer (change apres un joker / +4) */
    int cumul;             /* cartes a piocher a cause des +2 / +4 */
} Partie;

/* ===================== FONCTIONS ===================== */

/* Cree les 60 cartes dans la pioche puis les melange */
void creer_paquet(Partie *p) {
    /* TODO */
}

/* Renvoie la carte du dessus de la pioche.
   Si la pioche est vide : on garde la carte du dessus du puits,
   le reste est melange et devient la pioche */
Carte piocher(Partie *p) {
    Carte c = {0, 0};
    /* TODO */
    return c;
}

/* creer_paquet, 7 cartes par joueur, premiere carte sur le puits,
   courant = 0, sens = 1, cumul = 0 */
void init_partie(Partie *p, int nb_joueurs) {
    /* TODO */
}

/* 1 si la carte peut etre posee :
   - si cumul > 0 : +2 ou +4 sur un +2, seulement +4 sur un +4
   - sinon : meme couleur, meme valeur, ou carte NOIR */
int carte_jouable(Partie *p, Carte c) {
    /* TODO */
    return 0;
}

/* Passe au joueur suivant selon le sens */
void joueur_suivant(Partie *p) {
    /* TODO */
}

/* Pose les nb cartes choisies (meme valeur) sur le puits et applique l'effet :
   +2 -> cumul += 2*nb, +4 -> cumul += 4*nb + choix couleur,
   joker -> choix couleur (scanf), inversion -> sens change, passe -> saute nb joueurs.
   Astuce : retirer les cartes de la main de l'indice le plus grand au plus petit */
void poser_cartes(Partie *p, int indices[], int nb) {
    /* TODO */
}

/* 5 - Affiche une carte, ex : "7 ROUGE", "+2 BLEU", "+4" */
void afficher_carte(Carte c) {
    char *noms[4] = {"ROUGE", "BLEU", "VERT", "JAUNE"};

    switch (c.valeur) {
        case PLUS2 :     printf("+2"); break;
        case INVERSION : printf("Inversion"); break;
        case PASSE :     printf("Passe"); break;
        case PLUS4 :     printf("+4"); break;
        case JOKER :     printf("Joker"); break;
        default :        printf("%d", c.valeur);
    }

    if (c.couleur != NOIR) {
        printf(" %s", noms[c.couleur]);
    }
}

/* 6 - Affiche l'etat du jeu pour le joueur courant */
void afficher_jeu(Partie *p) {
    int i;
    char *noms[4] = {"ROUGE", "BLEU", "VERT", "JAUNE"};
    Paquet *main_j = &p->joueurs[p->courant];
    printf("\n========================================\n");
    printf("Tour du joueur %d\n", p->courant + 1);
    for (i = 0; i < p->nb_joueurs; i++) {
        if (i != p->courant) {
            printf("  Joueur %d : %d cartes\n", i + 1, p->joueurs[i].nb);
        }
    }
    printf("Carte du dessus : ");
    afficher_carte(p->puits.cartes[p->puits.nb - 1]);
    printf("  (couleur a jouer : %s)\n", noms[p->couleur]);
    if (p->cumul > 0) {
        printf("Attention : %d cartes a piocher en attente !\n", p->cumul);
    }
    printf("Votre main :\n");
    for (i = 0; i < main_j->nb; i++) {
        printf("  [%d] ", i);
        afficher_carte(main_j->cartes[i]);
        printf("\n");
    }
}

/* Demande au joueur (scanf) les numeros des cartes qu'il veut poser.
   Renvoie le nombre de cartes choisies */
int lire_choix(Partie *p, int indices[]) {
    /* TODO */
    return 0;
}

/* Un tour :
   - si cumul > 0 et aucun +2/+4 jouable -> piocher cumul cartes, cumul = 0
   - sinon si aucune carte jouable -> piocher jusqu'a pouvoir jouer
   - lire_choix, verifier, poser_cartes
   Renvoie 1 si le joueur n'a plus de cartes (il a gagne) */
int tour_de_jeu(Partie *p) {
    /* TODO */
    return 0;
}

/* ===================== MAIN ===================== */

int main(void) {
    Partie p;
    int fini = 0;

    srand(time(NULL));
    init_partie(&p, 2);

    while (!fini) {
        afficher_jeu(&p);
        fini = tour_de_jeu(&p);
        if (!fini) {
            joueur_suivant(&p);
        }
    }

    printf("Le joueur %d a gagne !\n", p.courant + 1);
    return 0;
}