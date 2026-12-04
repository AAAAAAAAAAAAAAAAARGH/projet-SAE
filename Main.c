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

/* 1 - Melange un paquet */
void melanger(Paquet *pq) {
    int i, j;
    Carte tmp;

    for (i = 0; i < pq->nb; i++) {
        j = rand() % pq->nb;
        tmp = pq->cartes[i];
        pq->cartes[i] = pq->cartes[j];
        pq->cartes[j] = tmp;
    }
}

/* 2 - Cree les 60 cartes dans la pioche puis les melange */
void creer_paquet(Partie *p) {
    int couleur, valeur, i;
    Carte c;

    p->pioche.nb = 0;

    /* 4 couleurs x 13 cartes (0 a 9, +2, inversion, passe) */
    for (couleur = ROUGE; couleur <= JAUNE; couleur++) {
        for (valeur = 0; valeur <= PASSE; valeur++) {
            c.couleur = couleur;
            c.valeur = valeur;
            p->pioche.cartes[p->pioche.nb] = c;
            p->pioche.nb++;
        }
    }

    /* 4 cartes +4 et 4 jokers, incolores */
    for (i = 0; i < 4; i++) {
        c.couleur = NOIR;
        c.valeur = PLUS4;
        p->pioche.cartes[p->pioche.nb] = c;
        p->pioche.nb++;

        c.valeur = JOKER;
        p->pioche.cartes[p->pioche.nb] = c;
        p->pioche.nb++;
    }

    melanger(&p->pioche);
}

/* 3 - Renvoie la carte du dessus de la pioche
       (si la pioche est vide, le puits est melange et devient la pioche) */
Carte piocher(Partie *p) {
    int i;
    Carte dessus, c;

    if (p->pioche.nb == 0) {
        /* on garde la carte du dessus du puits */
        dessus = p->puits.cartes[p->puits.nb - 1];

        /* le reste du puits devient la pioche */
        for (i = 0; i < p->puits.nb - 1; i++) {
            p->pioche.cartes[i] = p->puits.cartes[i];
        }
        p->pioche.nb = p->puits.nb - 1;
        melanger(&p->pioche);

        /* le puits ne contient plus que la carte du dessus */
        p->puits.cartes[0] = dessus;
        p->puits.nb = 1;
    }

    p->pioche.nb--;
    c = p->pioche.cartes[p->pioche.nb];
    return c;
}

/* 4 - Prepare la partie : paquet, 7 cartes par joueur, premiere carte sur le puits */
void init_partie(Partie *p, int nb_joueurs) {
    int i, j;
    Carte c;

    creer_paquet(p);
    p->nb_joueurs = nb_joueurs;
    p->puits.nb = 0;

    /* 7 cartes par joueur */
    for (i = 0; i < nb_joueurs; i++) {
        p->joueurs[i].nb = 0;
        for (j = 0; j < NB_CARTES_DEPART; j++) {
            p->joueurs[i].cartes[j] = piocher(p);
            p->joueurs[i].nb++;
        }
    }

    /* premiere carte sur le puits : on repioche tant qu'elle est incolore */
    c = piocher(p);
    p->puits.cartes[p->puits.nb] = c;
    p->puits.nb++;
    while (c.couleur == NOIR) {
        c = piocher(p);
        p->puits.cartes[p->puits.nb] = c;
        p->puits.nb++;
    }

    p->couleur = c.couleur;
    p->courant = 0;
    p->sens = 1;
    p->cumul = 0;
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

/* 7 - Renvoie 1 si la carte peut etre posee, 0 sinon */
int carte_jouable(Partie *p, Carte c) {
    Carte dessus = p->puits.cartes[p->puits.nb - 1];

    /* des +2 / +4 sont en attente : on ne peut que surencherir */
    if (p->cumul > 0) {
        if (dessus.valeur == PLUS2) {
            return (c.valeur == PLUS2 || c.valeur == PLUS4);
        }
        if (dessus.valeur == PLUS4) {
            return (c.valeur == PLUS4);
        }
        return 0;
    }

    /* cas normal */
    if (c.couleur == NOIR) {
        return 1;
    }
    if (c.couleur == p->couleur) {
        return 1;
    }
    if (c.valeur == dessus.valeur) {
        return 1;
    }
    return 0;
}


/* 8 - Passe au joueur suivant selon le sens */
void joueur_suivant(Partie *p) {
    p->courant = (p->courant + p->sens + p->nb_joueurs) % p->nb_joueurs;
}

/* 9 - Pose les cartes choisies sur le puits et applique leur effet */
void poser_cartes(Partie *p, int indices[], int nb) {
    int i, j, tmp, couleur;
    Carte choisies[NB_CARTES];
    Carte c;
    Paquet *main_j = &p->joueurs[p->courant];

    /* 1. on recupere les cartes dans l'ordre choisi par le joueur */
    for (i = 0; i < nb; i++) {
        choisies[i] = main_j->cartes[indices[i]];
    }

    /* 2. on trie les indices du plus grand au plus petit */
    for (i = 0; i < nb - 1; i++) {
        for (j = 0; j < nb - 1 - i; j++) {
            if (indices[j] < indices[j + 1]) {
                tmp = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = tmp;
            }
        }
    }

    /* 3. on enleve les cartes de la main (en decalant les suivantes) */
    for (i = 0; i < nb; i++) {
        for (j = indices[i]; j < main_j->nb - 1; j++) {
            main_j->cartes[j] = main_j->cartes[j + 1];
        }
        main_j->nb--;
    }

    /* 4. on pose les cartes sur le puits : la derniere choisie est sur le dessus */
    for (i = 0; i < nb; i++) {
        p->puits.cartes[p->puits.nb] = choisies[i];
        p->puits.nb++;
    }

    /* 5. effet des cartes */
    c = choisies[nb - 1];
    p->couleur = c.couleur;

    switch (c.valeur) {
        case PLUS2 :
            p->cumul = p->cumul + 2 * nb;
            break;
        case PLUS4 :
            p->cumul = p->cumul + 4 * nb;
            break;
        case INVERSION :
            for (i = 0; i < nb; i++) {
                p->sens = -p->sens;
            }
            break;
        case PASSE :
            for (i = 0; i < nb; i++) {
                joueur_suivant(p);
            }
            break;
    }

    /* 6. carte incolore : le joueur choisit la couleur */
    if (c.couleur == NOIR) {
        do {
            printf("Choisissez la couleur (0 ROUGE, 1 BLEU, 2 VERT, 3 JAUNE) : ");
            scanf("%d", &couleur);
        } while (couleur < ROUGE || couleur > JAUNE);
        p->couleur = couleur;
    }
}

/* 10 - Demande au joueur les cartes a poser, renvoie leur nombre */
int lire_choix(Partie *p, int indices[]) {
    int nb, i, j, valide;
    Paquet *main_j = &p->joueurs[p->courant];

    do {
        valide = 1;

        printf("Combien de cartes voulez-vous poser ? ");
        scanf("%d", &nb);
        if (nb < 1 || nb > main_j->nb) {
            printf("Nombre invalide.\n");
            valide = 0;
        }

        for (i = 0; i < nb && valide; i++) {
            printf("Numero de la carte %d : ", i + 1);
            scanf("%d", &indices[i]);

            /* le numero doit exister dans la main */
            if (indices[i] < 0 || indices[i] >= main_j->nb) {
                printf("Cette carte n'existe pas.\n");
                valide = 0;
            }
            /* pas deux fois la meme carte */
            for (j = 0; j < i && valide; j++) {
                if (indices[j] == indices[i]) {
                    printf("Carte deja choisie.\n");
                    valide = 0;
                }
            }
        }

        if (valide) {
            /* la premiere carte doit etre jouable */
            if (!carte_jouable(p, main_j->cartes[indices[0]])) {
                printf("Vous ne pouvez pas poser cette carte.\n");
                valide = 0;
            }
            /* toutes les cartes doivent avoir la meme valeur */
            for (i = 1; i < nb && valide; i++) {
                if (main_j->cartes[indices[i]].valeur != main_j->cartes[indices[0]].valeur) {
                    printf("Les cartes doivent etre identiques.\n");
                    valide = 0;
                }
            }
        }
    } while (!valide);

    return nb;
}

/* 11 - Deroule le tour du joueur courant, renvoie 1 s'il a gagne */
int tour_de_jeu(Partie *p) {
    int i, nb, jouable;
    int indices[NB_CARTES];
    Carte c;
    Paquet *main_j = &p->joueurs[p->courant];

    /* le joueur a-t-il une carte jouable ? */
    jouable = 0;
    for (i = 0; i < main_j->nb; i++) {
        if (carte_jouable(p, main_j->cartes[i])) {
            jouable = 1;
        }
    }

    /* +2 / +4 en attente et rien pour surencherir : il pioche le cumul */
    if (p->cumul > 0 && !jouable) {
        printf("Vous piochez %d cartes.\n", p->cumul);
        for (i = 0; i < p->cumul; i++) {
            if (p->pioche.nb == 0 && p->puits.nb <= 1) {
                break;    /* plus aucune carte a piocher */
            }
            main_j->cartes[main_j->nb] = piocher(p);
            main_j->nb++;
        }
        p->cumul = 0;
        return 0;
    }

    /* aucune carte jouable : il pioche jusqu'a pouvoir jouer */
    while (!jouable) {
        if (p->pioche.nb == 0 && p->puits.nb <= 1) {
            printf("Plus de cartes a piocher, vous passez votre tour.\n");
            return 0;
        }
        c = piocher(p);
        main_j->cartes[main_j->nb] = c;
        main_j->nb++;
        printf("Vous piochez : ");
        afficher_carte(c);
        printf("\n");
        if (carte_jouable(p, c)) {
            jouable = 1;
            afficher_jeu(p);
        }
    }

    /* le joueur pose ses cartes */
    nb = lire_choix(p, indices);
    poser_cartes(p, indices, nb);

    if (main_j->nb == 1) {
        printf("UNO !\n");
    }
    if (main_j->nb == 0) {
        return 1;
    }
    return 0;
}

/* ===================== MAIN ===================== */

/* 12 - Boucle principale du jeu */
int main(void) {
    Partie p;
    int nb_joueurs, gagnant, fini;

    srand(time(NULL));

    do {
        printf("Nombre de joueurs (2 a %d) : ", NB_JOUEURS_MAX);
        scanf("%d", &nb_joueurs);
    } while (nb_joueurs < 2 || nb_joueurs > NB_JOUEURS_MAX);

    init_partie(&p, nb_joueurs);

    fini = 0;
    while (!fini) {
        afficher_jeu(&p);
        gagnant = p.courant;
        fini = tour_de_jeu(&p);
        if (!fini) {
            joueur_suivant(&p);
        }
    }

    printf("\nLe joueur %d a gagne !\n", gagnant + 1);
    return 0;
}