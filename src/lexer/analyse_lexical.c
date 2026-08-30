#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STATES 1000
#define MAX_TRANS 2000
#define EPSILON -1
#define ASCII_LEN 128

typedef struct {
    int src;
    int dest;
    int val;
} Transition;

typedef struct {
    int etat_init;
    int etat_fin;
    Transition trans[MAX_TRANS];
    int nb_trans;
} AFN;

typedef struct {
    int etats[MAX_STATES];
    int nb;
} EnsembleEtats;

typedef struct {
    int nb_etats;
    int initial;
    bool est_final[MAX_STATES];
    int table_trans[MAX_STATES][ASCII_LEN];
} AFD;

static int global_id = 0;

static int new_state(void) {
    return global_id++;
}

static AFN *creer_afn_base(int c) {
    AFN *afn = (AFN *)malloc(sizeof(AFN));
    if (!afn) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    afn->etat_init = new_state();
    afn->etat_fin = new_state();
    afn->nb_trans = 0;

    afn->trans[afn->nb_trans].src = afn->etat_init;
    afn->trans[afn->nb_trans].dest = afn->etat_fin;
    afn->trans[afn->nb_trans].val = c;
    afn->nb_trans++;

    return afn;
}

static AFN *concat_afn(AFN *a, AFN *b) {
    int old_start_b = b->etat_init;
    int fusion_idx = a->etat_fin;

    for (int i = 0; i < b->nb_trans; i++) {
        Transition t = b->trans[i];
        if (t.src == old_start_b) t.src = fusion_idx;
        if (t.dest == old_start_b) t.dest = fusion_idx;
        a->trans[a->nb_trans++] = t;
    }

    a->etat_fin = b->etat_fin;
    free(b);
    return a;
}

static AFN *kleene_afn(AFN *a) {
    AFN *res = (AFN *)malloc(sizeof(AFN));
    if (!res) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    res->etat_init = new_state();
    res->etat_fin = new_state();
    res->nb_trans = 0;

    res->trans[res->nb_trans++] = (Transition){res->etat_init, a->etat_init, EPSILON};
    res->trans[res->nb_trans++] = (Transition){res->etat_init, res->etat_fin, EPSILON};

    for (int i = 0; i < a->nb_trans; i++) {
        res->trans[res->nb_trans++] = a->trans[i];
    }

    res->trans[res->nb_trans++] = (Transition){a->etat_fin, a->etat_init, EPSILON};
    res->trans[res->nb_trans++] = (Transition){a->etat_fin, res->etat_fin, EPSILON};

    free(a);
    return res;
}

static AFN *union_afn(AFN *a, AFN *b) {
    AFN *res = (AFN *)malloc(sizeof(AFN));
    if (!res) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    res->etat_init = new_state();
    res->etat_fin = new_state();
    res->nb_trans = 0;

    res->trans[res->nb_trans++] = (Transition){res->etat_init, a->etat_init, EPSILON};
    res->trans[res->nb_trans++] = (Transition){res->etat_init, b->etat_init, EPSILON};

    for (int i = 0; i < a->nb_trans; i++) res->trans[res->nb_trans++] = a->trans[i];
    for (int i = 0; i < b->nb_trans; i++) res->trans[res->nb_trans++] = b->trans[i];

    res->trans[res->nb_trans++] = (Transition){a->etat_fin, res->etat_fin, EPSILON};
    res->trans[res->nb_trans++] = (Transition){b->etat_fin, res->etat_fin, EPSILON};

    free(a);
    free(b);
    return res;
}

static void ajouter_etat(EnsembleEtats *set, int s) {
    for (int i = 0; i < set->nb; i++) {
        if (set->etats[i] == s) return;
    }
    set->etats[set->nb++] = s;
}

static bool ensembles_egaux(EnsembleEtats *a, EnsembleEtats *b) {
    if (a->nb != b->nb) return false;
    int match = 0;
    for (int i = 0; i < a->nb; i++) {
        for (int j = 0; j < b->nb; j++) {
            if (a->etats[i] == b->etats[j]) {
                match++;
                break;
            }
        }
    }
    return match == a->nb;
}

static void fermeture_epsilon(AFN *afn, EnsembleEtats *in, EnsembleEtats *out) {
    memcpy(out, in, sizeof(EnsembleEtats));
    int pile[MAX_STATES];
    int top = -1;

    for (int i = 0; i < out->nb; i++) pile[++top] = out->etats[i];

    while (top >= 0) {
        int u = pile[top--];
        for (int i = 0; i < afn->nb_trans; i++) {
            if (afn->trans[i].src == u && afn->trans[i].val == EPSILON) {
                int v = afn->trans[i].dest;
                bool exists = false;
                for (int k = 0; k < out->nb; k++) {
                    if (out->etats[k] == v) {
                        exists = true;
                        break;
                    }
                }
                if (!exists) {
                    ajouter_etat(out, v);
                    pile[++top] = v;
                }
            }
        }
    }
}

static void deplacer(AFN *afn, EnsembleEtats *src, char sym, EnsembleEtats *dest) {
    dest->nb = 0;
    for (int i = 0; i < src->nb; i++) {
        int u = src->etats[i];
        for (int j = 0; j < afn->nb_trans; j++) {
            if (afn->trans[j].src == u && afn->trans[j].val == sym) {
                ajouter_etat(dest, afn->trans[j].dest);
            }
        }
    }
}

static AFD *convertir_afn_afd(AFN *afn) {
    AFD *afd = (AFD *)malloc(sizeof(AFD));
    if (!afd) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < MAX_STATES; i++) {
        for (int j = 0; j < ASCII_LEN; j++) afd->table_trans[i][j] = -1;
        afd->est_final[i] = false;
    }

    EnsembleEtats map_etats[MAX_STATES];
    int cpt_afd = 0;

    EnsembleEtats debut = {0};
    ajouter_etat(&debut, afn->etat_init);

    EnsembleEtats clo0 = {0};
    fermeture_epsilon(afn, &debut, &clo0);

    map_etats[0] = clo0;
    cpt_afd = 1;
    afd->initial = 0;

    int queue[MAX_STATES];
    int h = 0;
    int t = 0;
    queue[t++] = 0;

    char symboles_utiles[ASCII_LEN] = {0};
    for (int i = 0; i < afn->nb_trans; i++) {
        if (afn->trans[i].val != EPSILON) {
            symboles_utiles[afn->trans[i].val] = 1;
        }
    }

    while (h < t) {
        int idx_curr = queue[h++];
        EnsembleEtats T = map_etats[idx_curr];

        for (int i = 0; i < T.nb; i++) {
            if (T.etats[i] == afn->etat_fin) {
                afd->est_final[idx_curr] = true;
                break;
            }
        }

        for (int s = 0; s < ASCII_LEN; s++) {
            if (!symboles_utiles[s]) continue;

            EnsembleEtats move_res = {0};
            EnsembleEtats clo_res = {0};

            deplacer(afn, &T, (char)s, &move_res);
            if (move_res.nb == 0) continue;

            fermeture_epsilon(afn, &move_res, &clo_res);

            int id_existant = -1;
            for (int k = 0; k < cpt_afd; k++) {
                if (ensembles_egaux(&clo_res, &map_etats[k])) {
                    id_existant = k;
                    break;
                }
            }

            if (id_existant == -1) {
                map_etats[cpt_afd] = clo_res;
                id_existant = cpt_afd++;
                queue[t++] = id_existant;
            }

            afd->table_trans[idx_curr][s] = id_existant;
        }
    }

    afd->nb_etats = cpt_afd;
    return afd;
}

static void afficher_afn(AFN *afn) {
    printf("\n=== AFN (Transitions) ===\n");
    printf("Initial: %d, Final: %d\n", afn->etat_init, afn->etat_fin);
    for (int i = 0; i < afn->nb_trans; i++) {
        const Transition *t = &afn->trans[i];
        if (t->val == EPSILON) {
            printf("  %d --(EPS)--> %d\n", t->src, t->dest);
        } else {
            printf("  %d --('%c')--> %d\n", t->src, (char)t->val, t->dest);
        }
    }
}

static void afficher_afd(AFD *afd, const char *title) {
    printf("\n=== %s ===\n", title);
    printf("Etats Finaux: { ");
    for (int i = 0; i < afd->nb_etats; i++) {
        if (afd->est_final[i]) printf("%d ", i);
    }
    printf("}\n");
    printf("-------------------------------\n");

    for (int i = 0; i < afd->nb_etats; i++) {
        for (int c = 0; c < ASCII_LEN; c++) {
            if (afd->table_trans[i][c] != -1) {
                printf("  %d  --('%c')-->  %d\n", i, (char)c, afd->table_trans[i][c]);
            }
        }
    }
    printf("-------------------------------\n");
}

static bool simuler(AFD *afd, const char *str) {
    int curr = afd->initial;
    printf("Simulation \"%s\": Etat %d", str, curr);

    for (size_t i = 0; i < strlen(str); i++) {
        int next = afd->table_trans[curr][(int)str[i]];
        if (next == -1) {
            printf(" -> Bloquage (Rejet)\n");
            return false;
        }
        curr = next;
        printf(" -> %d", curr);
    }

    if (afd->est_final[curr]) {
        printf(" [ACCEPTE]\n");
        return true;
    }

    printf(" [REJETE]\n");
    return false;
}

static void calculer_symboles_utiles(AFD *afd, bool used[ASCII_LEN]) {
    for (int i = 0; i < ASCII_LEN; i++) used[i] = false;
    for (int i = 0; i < afd->nb_etats; i++) {
        for (int c = 0; c < ASCII_LEN; c++) {
            if (afd->table_trans[i][c] != -1) used[c] = true;
        }
    }
}

static AFD *minimiser_afd(AFD *afd) {
    int group[MAX_STATES];
    int new_group[MAX_STATES];
    bool used[ASCII_LEN];

    calculer_symboles_utiles(afd, used);

    int g0 = 0;
    int g1 = 1;
    for (int i = 0; i < afd->nb_etats; i++) {
        group[i] = afd->est_final[i] ? g1 : g0;
    }

    int nb_groups = 2;
    bool changed = true;

    while (changed) {
        changed = false;
        int next_group_id = 0;

        for (int i = 0; i < afd->nb_etats; i++) new_group[i] = -1;

        for (int g = 0; g < nb_groups; g++) {
            int rep_state[MAX_STATES];
            int rep_count = 0;

            for (int s = 0; s < afd->nb_etats; s++) {
                if (group[s] != g) continue;

                int assigned = -1;
                for (int r = 0; r < rep_count; r++) {
                    int rep = rep_state[r];
                    bool same = true;
                    for (int c = 0; c < ASCII_LEN; c++) {
                        if (!used[c]) continue;
                        int t1 = afd->table_trans[s][c];
                        int t2 = afd->table_trans[rep][c];
                        int g1t = (t1 == -1) ? -1 : group[t1];
                        int g2t = (t2 == -1) ? -1 : group[t2];
                        if (g1t != g2t) {
                            same = false;
                            break;
                        }
                    }
                    if (same) {
                        assigned = r;
                        break;
                    }
                }

                if (assigned == -1) {
                    rep_state[rep_count++] = s;
                    assigned = rep_count - 1;
                }

                new_group[s] = next_group_id + assigned;
            }

            next_group_id += rep_count;
        }

        for (int i = 0; i < afd->nb_etats; i++) {
            if (new_group[i] != group[i]) {
                changed = true;
                break;
            }
        }

        nb_groups = 0;
        for (int i = 0; i < afd->nb_etats; i++) {
            group[i] = new_group[i];
            if (group[i] + 1 > nb_groups) nb_groups = group[i] + 1;
        }
    }

    AFD *min = (AFD *)malloc(sizeof(AFD));
    if (!min) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < MAX_STATES; i++) {
        for (int j = 0; j < ASCII_LEN; j++) min->table_trans[i][j] = -1;
        min->est_final[i] = false;
    }

    min->nb_etats = nb_groups;
    min->initial = group[afd->initial];

    for (int s = 0; s < afd->nb_etats; s++) {
        if (afd->est_final[s]) min->est_final[group[s]] = true;
    }

    for (int s = 0; s < afd->nb_etats; s++) {
        int gs = group[s];
        for (int c = 0; c < ASCII_LEN; c++) {
            if (!used[c]) continue;
            int t = afd->table_trans[s][c];
            if (t != -1) min->table_trans[gs][c] = group[t];
        }
    }

    return min;
}

static AFD *supprimer_inaccessibles(AFD *afd) {
    bool vis[MAX_STATES] = {0};
    int queue[MAX_STATES];
    int h = 0;
    int t = 0;

    vis[afd->initial] = true;
    queue[t++] = afd->initial;

    while (h < t) {
        int u = queue[h++];
        for (int c = 0; c < ASCII_LEN; c++) {
            int v = afd->table_trans[u][c];
            if (v != -1 && !vis[v]) {
                vis[v] = true;
                queue[t++] = v;
            }
        }
    }

    int map[MAX_STATES];
    int new_count = 0;
    for (int i = 0; i < afd->nb_etats; i++) {
        if (vis[i]) map[i] = new_count++;
        else map[i] = -1;
    }

    AFD *res = (AFD *)malloc(sizeof(AFD));
    if (!res) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < MAX_STATES; i++) {
        for (int j = 0; j < ASCII_LEN; j++) res->table_trans[i][j] = -1;
        res->est_final[i] = false;
    }

    res->nb_etats = new_count;
    res->initial = map[afd->initial];

    for (int i = 0; i < afd->nb_etats; i++) {
        if (!vis[i]) continue;
        int ni = map[i];
        res->est_final[ni] = afd->est_final[i];
        for (int c = 0; c < ASCII_LEN; c++) {
            int v = afd->table_trans[i][c];
            if (v != -1 && vis[v]) res->table_trans[ni][c] = map[v];
        }
    }

    return res;
}

static AFN *test_ab(void) {
    // (a|b)* b b*
    AFN *a = creer_afn_base('a');
    AFN *b = creer_afn_base('b');
    AFN *u = union_afn(a, b);
    AFN *prefix = kleene_afn(u);

    AFN *one_b = creer_afn_base('b');
    AFN *many_b = kleene_afn(creer_afn_base('b'));

    AFN *tmp = concat_afn(prefix, one_b);
    return concat_afn(tmp, many_b);
}

int main(void) {
    printf("--- Generateur d'Analyseur Lexical (Demo) ---\n");

    global_id = 0;
    AFN *afn = test_ab();
    AFD *afd = convertir_afn_afd(afn);
    AFD *min0 = minimiser_afd(afd);
    AFD *min = supprimer_inaccessibles(min0);

    afficher_afn(afn);
    afficher_afd(afd, "AFD (Non minimal)");
    afficher_afd(min, "AFD Minimal");

    char buffer[100];
    printf("\nEntrez une chaine (alphabet a/b) : ");
    if (scanf("%99s", buffer) == 1) {
        simuler(min, buffer);
    }

    free(afn);
    free(afd);
    free(min0);
    free(min);
    return 0;
}
