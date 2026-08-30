#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NFA_STATES 10000
#define MAX_NFA_TRANS 40000
#define MAX_DFA_STATES 5000
#define ASCII_LEN 128
#define EPSILON -1

typedef struct {
    int src;
    int dest;
    int val;
} Transition;

typedef struct {
    int start;
    int state_count;
    int trans_count;
    int accept_token[MAX_NFA_STATES];
    Transition trans[MAX_NFA_TRANS];
} NFA;

typedef struct {
    int start;
    int end;
} Frag;

typedef struct {
    int *states;
    int count;
} StateSet;

typedef struct {
    StateSet set;
    int trans[ASCII_LEN]; //permet un accès instantané (O(1))
    int accept_token; //le token gagnant de cet état
} DFAState;

typedef struct {
    int state_count;
    int initial;
    int accept_token[MAX_DFA_STATES];
    int trans[MAX_DFA_STATES][ASCII_LEN];
} DFA; //cette structure qui sera utilisée par le scanner final

typedef enum {
    TOK_LITERAL,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_UNION,
    TOK_CONCAT,
    TOK_STAR,
    TOK_PLUS,
    TOK_QMARK
} RegexTokType;

typedef struct {
    RegexTokType type;
    char ch;
} RegexTok;

typedef struct {
    const char *name;
    const char *regex;
    bool skip;
} TokenSpec;

static int new_state(NFA *nfa) {
    int s = nfa->state_count++;
    if (s >= MAX_NFA_STATES) {
        fprintf(stderr, "NFA state overflow\n");
        exit(EXIT_FAILURE);
    }
    nfa->accept_token[s] = -1;
    return s;
}

static void add_trans(NFA *nfa, int src, int dest, int val) {
    if (nfa->trans_count >= MAX_NFA_TRANS) {
        fprintf(stderr, "NFA transition overflow\n");
        exit(EXIT_FAILURE);
    }
    nfa->trans[nfa->trans_count++] = (Transition){src, dest, val};
}

static Frag frag_literal(NFA *nfa, char c) {
    Frag f;
    f.start = new_state(nfa);
    f.end = new_state(nfa);
    add_trans(nfa, f.start, f.end, (unsigned char)c);
    return f;
}

static Frag frag_concat(NFA *nfa, Frag a, Frag b) {
    add_trans(nfa, a.end, b.start, EPSILON);
    return (Frag){a.start, b.end};
}

static Frag frag_union(NFA *nfa, Frag a, Frag b) {
    Frag f;
    f.start = new_state(nfa);
    f.end = new_state(nfa);
    add_trans(nfa, f.start, a.start, EPSILON);
    add_trans(nfa, f.start, b.start, EPSILON);
    add_trans(nfa, a.end, f.end, EPSILON);
    add_trans(nfa, b.end, f.end, EPSILON);
    return f;
}

static Frag frag_star(NFA *nfa, Frag a) {
    Frag f;
    f.start = new_state(nfa);
    f.end = new_state(nfa);
    add_trans(nfa, f.start, a.start, EPSILON);
    add_trans(nfa, f.start, f.end, EPSILON);
    add_trans(nfa, a.end, a.start, EPSILON);
    add_trans(nfa, a.end, f.end, EPSILON);
    return f;
}

static Frag frag_plus(NFA *nfa, Frag a) {
    Frag f;
    f.start = a.start;
    f.end = new_state(nfa);
    add_trans(nfa, a.end, a.start, EPSILON);
    add_trans(nfa, a.end, f.end, EPSILON);
    return f;
}

static Frag frag_qmark(NFA *nfa, Frag a) {
    Frag f;
    f.start = new_state(nfa);
    f.end = new_state(nfa);
    add_trans(nfa, f.start, a.start, EPSILON);
    add_trans(nfa, f.start, f.end, EPSILON);
    add_trans(nfa, a.end, f.end, EPSILON);
    return f;
}

static int tok_prec(RegexTokType t) {
    if (t == TOK_CONCAT) return 2;
    if (t == TOK_UNION) return 1;
    return 0;
}

static bool is_atom(RegexTokType t) {
    return t == TOK_LITERAL || t == TOK_RPAREN || t == TOK_STAR || t == TOK_PLUS || t == TOK_QMARK;
}

static bool can_start_atom(RegexTokType t) {
    return t == TOK_LITERAL || t == TOK_LPAREN;
}

static void push_tok(RegexTok *out, int *count, RegexTokType type, char ch) {
    out[*count] = (RegexTok){type, ch};
    (*count)++;
}

static void expand_char_class(const char *regex, int *i, RegexTok *out, int *count) {
    char chars[ASCII_LEN];
    int nb = 0;

    (*i)++; // skip '['
    while (regex[*i] && regex[*i] != ']') {
        char c = regex[*i];
        if (regex[*i + 1] == '-' && regex[*i + 2] && regex[*i + 2] != ']') {
            char end = regex[*i + 2];
            for (char x = c; x <= end; x++) chars[nb++] = x;
            *i += 3;
            continue;
        }
        chars[nb++] = c;
        (*i)++;
    }

    push_tok(out, count, TOK_LPAREN, 0);
    for (int k = 0; k < nb; k++) {
        push_tok(out, count, TOK_LITERAL, chars[k]);
        if (k + 1 < nb) push_tok(out, count, TOK_UNION, 0);
    }
    push_tok(out, count, TOK_RPAREN, 0);
}

static int tokenize_regex(const char *regex, RegexTok *out) {
    int count = 0;
    for (int i = 0; regex[i]; i++) {
        char c = regex[i];
        if (c == '\\') {
            if (regex[i + 1]) {
                push_tok(out, &count, TOK_LITERAL, regex[i + 1]);
                i++;
            }
            continue;
        }
        if (c == '[') {
            expand_char_class(regex, &i, out, &count);
            continue;
        }
        if (c == '(') { push_tok(out, &count, TOK_LPAREN, 0); continue; }
        if (c == ')') { push_tok(out, &count, TOK_RPAREN, 0); continue; }
        if (c == '|') { push_tok(out, &count, TOK_UNION, 0); continue; }
        if (c == '*') { push_tok(out, &count, TOK_STAR, 0); continue; }
        if (c == '+') { push_tok(out, &count, TOK_PLUS, 0); continue; }
        if (c == '?') { push_tok(out, &count, TOK_QMARK, 0); continue; }
        push_tok(out, &count, TOK_LITERAL, c);
    }
    return count;
}

static int insert_concat(RegexTok *in, int in_count, RegexTok *out) {
    int out_count = 0;
    for (int i = 0; i < in_count; i++) {
        out[out_count++] = in[i];
        if (i + 1 < in_count) {
            if (is_atom(in[i].type) && can_start_atom(in[i + 1].type)) {
                out[out_count++] = (RegexTok){TOK_CONCAT, 0};
            }
        }
    }
    return out_count;
}

static int to_postfix(RegexTok *in, int in_count, RegexTok *out) {
    RegexTok stack[512];
    int top = -1;
    int out_count = 0;

    for (int i = 0; i < in_count; i++) {
        RegexTok t = in[i];
        if (t.type == TOK_LITERAL) {
            out[out_count++] = t;
        } else if (t.type == TOK_STAR || t.type == TOK_PLUS || t.type == TOK_QMARK) {
            out[out_count++] = t;
        } else if (t.type == TOK_LPAREN) {
            stack[++top] = t;
        } else if (t.type == TOK_RPAREN) {
            while (top >= 0 && stack[top].type != TOK_LPAREN) {
                out[out_count++] = stack[top--];
            }
            if (top >= 0 && stack[top].type == TOK_LPAREN) top--;
        } else {
            while (top >= 0 && stack[top].type != TOK_LPAREN &&
                   tok_prec(stack[top].type) >= tok_prec(t.type)) {
                out[out_count++] = stack[top--];
            }
            stack[++top] = t;
        }
    }

    while (top >= 0) out[out_count++] = stack[top--];
    return out_count;
}

static Frag build_from_postfix(NFA *nfa, RegexTok *post, int count) {
    Frag stack[512];
    int top = -1;

    for (int i = 0; i < count; i++) {
        RegexTok t = post[i];
        if (t.type == TOK_LITERAL) {
            stack[++top] = frag_literal(nfa, t.ch);
        } else if (t.type == TOK_CONCAT) {
            Frag b = stack[top--];
            Frag a = stack[top--];
            stack[++top] = frag_concat(nfa, a, b);
        } else if (t.type == TOK_UNION) {
            Frag b = stack[top--];
            Frag a = stack[top--];
            stack[++top] = frag_union(nfa, a, b);
        } else if (t.type == TOK_STAR) {
            Frag a = stack[top--];
            stack[++top] = frag_star(nfa, a);
        } else if (t.type == TOK_PLUS) {
            Frag a = stack[top--];
            stack[++top] = frag_plus(nfa, a);
        } else if (t.type == TOK_QMARK) {
            Frag a = stack[top--];
            stack[++top] = frag_qmark(nfa, a);
        }
    }

    return stack[top];
}

static void free_set(StateSet *s) {
    free(s->states);
    s->states = NULL;
    s->count = 0;
}

static StateSet make_set_from_temp(const int *temp, int count) {
    StateSet s;
    s.count = count;
    if (count == 0) {
        s.states = NULL;
        return s;
    }
    s.states = (int *)malloc(sizeof(int) * count);
    if (!s.states) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < count; i++) s.states[i] = temp[i];
    return s;
}

static StateSet epsilon_closure(NFA *nfa, const StateSet *in) {
    bool vis[MAX_NFA_STATES] = {0};
    int stack[MAX_NFA_STATES];
    int temp[MAX_NFA_STATES];
    int top = -1;
    int count = 0;

    for (int i = 0; i < in->count; i++) {
        int s = in->states[i];
        if (!vis[s]) {
            vis[s] = true;
            stack[++top] = s;
            temp[count++] = s;
        }
    }

    while (top >= 0) {
        int u = stack[top--];
        for (int i = 0; i < nfa->trans_count; i++) {
            Transition t = nfa->trans[i];
            if (t.src == u && t.val == EPSILON) {
                if (!vis[t.dest]) {
                    vis[t.dest] = true;
                    stack[++top] = t.dest;
                    temp[count++] = t.dest;
                }
            }
        }
    }

    return make_set_from_temp(temp, count);
}

static StateSet move_on(NFA *nfa, const StateSet *in, char c) {
    bool vis[MAX_NFA_STATES] = {0};
    int temp[MAX_NFA_STATES];
    int count = 0;

    for (int i = 0; i < in->count; i++) {
        int u = in->states[i];
        for (int j = 0; j < nfa->trans_count; j++) {
            Transition t = nfa->trans[j];
            if (t.src == u && t.val == (unsigned char)c) {
                if (!vis[t.dest]) {
                    vis[t.dest] = true;
                    temp[count++] = t.dest;
                }
            }
        }
    }

    return make_set_from_temp(temp, count);
}

static bool same_set(const StateSet *a, const StateSet *b) {
    if (a->count != b->count) return false;
    for (int i = 0; i < a->count; i++) {
        bool found = false;
        for (int j = 0; j < b->count; j++) {
            if (a->states[i] == b->states[j]) {
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

static int accept_token_for_set(NFA *nfa, const StateSet *s) {
    int best = -1;
    for (int i = 0; i < s->count; i++) {
        int tok = nfa->accept_token[s->states[i]];
        if (tok != -1 && (best == -1 || tok < best)) best = tok;
    }
    return best;
}

static void collect_alphabet(NFA *nfa, bool used[ASCII_LEN]) {
    for (int i = 0; i < ASCII_LEN; i++) used[i] = false;
    for (int i = 0; i < nfa->trans_count; i++) {
        if (nfa->trans[i].val != EPSILON) {
            used[nfa->trans[i].val] = true;
        }
    }
}

static DFA *nfa_to_dfa(NFA *nfa) {
    DFA *dfa = (DFA *)malloc(sizeof(DFA));
    if (!dfa) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < MAX_DFA_STATES; i++) {
        for (int c = 0; c < ASCII_LEN; c++) dfa->trans[i][c] = -1;
        dfa->accept_token[i] = -1;
    }

    // Subset construction: DFA states are epsilon-closures of NFA sets.
    bool used[ASCII_LEN];
    collect_alphabet(nfa, used);

    DFAState *states = (DFAState *)calloc(MAX_DFA_STATES, sizeof(DFAState));
    if (!states) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    int count = 0;

    StateSet start_set;
    start_set.count = 1;
    start_set.states = (int *)malloc(sizeof(int));
    if (!start_set.states) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    start_set.states[0] = nfa->start;

    StateSet start_closure = epsilon_closure(nfa, &start_set);
    free_set(&start_set);

    states[0].set = start_closure;
    states[0].accept_token = accept_token_for_set(nfa, &start_closure);
    for (int c = 0; c < ASCII_LEN; c++) states[0].trans[c] = -1;

    count = 1;
    int queue[MAX_DFA_STATES];
    int h = 0, t = 0;
    queue[t++] = 0;

    while (h < t) {
        int idx = queue[h++];
        for (int c = 0; c < ASCII_LEN; c++) {
            if (!used[c]) continue;

            StateSet moved = move_on(nfa, &states[idx].set, (char)c);
            if (moved.count == 0) {
                free_set(&moved);
                continue;
            }
            StateSet closure = epsilon_closure(nfa, &moved);
            free_set(&moved);

            int exist = -1;
            for (int s = 0; s < count; s++) {
                if (same_set(&states[s].set, &closure)) {
                    exist = s;
                    break;
                }
            }

            if (exist == -1) {
                if (count >= MAX_DFA_STATES) {
                    fprintf(stderr, "DFA state overflow\\n");
                    exit(EXIT_FAILURE);
                }
                exist = count++;
                states[exist].set = closure;
                states[exist].accept_token = accept_token_for_set(nfa, &closure);
                for (int k = 0; k < ASCII_LEN; k++) states[exist].trans[k] = -1;
                queue[t++] = exist;
            } else {
                free_set(&closure);
            }

            states[idx].trans[c] = exist;
        }
    }

    dfa->state_count = count;
    dfa->initial = 0;
    for (int i = 0; i < count; i++) {
        dfa->accept_token[i] = states[i].accept_token;
        for (int c = 0; c < ASCII_LEN; c++) dfa->trans[i][c] = states[i].trans[c];
    }

    for (int i = 0; i < count; i++) free_set(&states[i].set);
    free(states);
    return dfa;
}

static DFA *minimiser_dfa(DFA *dfa) {
    bool used[ASCII_LEN] = {0};
    for (int i = 0; i < dfa->state_count; i++) {
        for (int c = 0; c < ASCII_LEN; c++) {
            if (dfa->trans[i][c] != -1) used[c] = true;
        }
    }

    int group[MAX_DFA_STATES];
    int new_group[MAX_DFA_STATES];

    // Initial partition: accepting states grouped by token, non-accepting together.
    int max_group = 0;
    for (int i = 0; i < dfa->state_count; i++) {
        group[i] = dfa->accept_token[i] + 1;
        if (group[i] + 1 > max_group) max_group = group[i] + 1;
    }

    int nb_groups = max_group;
    bool changed = true;

    while (changed) {
        changed = false;
        int next_gid = 0;

        for (int i = 0; i < dfa->state_count; i++) new_group[i] = -1;

        for (int g = 0; g < nb_groups; g++) {
            int rep_state[MAX_DFA_STATES];
            int rep_count = 0;

            for (int s = 0; s < dfa->state_count; s++) {
                if (group[s] != g) continue;

                int assigned = -1;
                for (int r = 0; r < rep_count; r++) {
                    int rep = rep_state[r];
                    bool same = true;
                    for (int c = 0; c < ASCII_LEN; c++) {
                        if (!used[c]) continue;
                        int t1 = dfa->trans[s][c];
                        int t2 = dfa->trans[rep][c];
                        int g1 = (t1 == -1) ? -1 : group[t1];
                        int g2 = (t2 == -1) ? -1 : group[t2];
                        if (g1 != g2) {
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

                new_group[s] = next_gid + assigned;
            }
            next_gid += rep_count;
        }

        for (int i = 0; i < dfa->state_count; i++) {
            if (new_group[i] != group[i]) {
                changed = true;
                break;
            }
        }

        nb_groups = 0;
        for (int i = 0; i < dfa->state_count; i++) {
            group[i] = new_group[i];
            if (group[i] + 1 > nb_groups) nb_groups = group[i] + 1;
        }
    }

    DFA *min = (DFA *)malloc(sizeof(DFA));
    if (!min) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < MAX_DFA_STATES; i++) {
        for (int c = 0; c < ASCII_LEN; c++) min->trans[i][c] = -1;
        min->accept_token[i] = -1;
    }

    min->state_count = nb_groups;
    min->initial = group[dfa->initial];

    for (int s = 0; s < dfa->state_count; s++) {
        int gs = group[s];
        if (min->accept_token[gs] == -1 ||
            (dfa->accept_token[s] != -1 && dfa->accept_token[s] < min->accept_token[gs])) {
            min->accept_token[gs] = dfa->accept_token[s];
        }
        for (int c = 0; c < ASCII_LEN; c++) {
            int t = dfa->trans[s][c];
            if (t != -1) min->trans[gs][c] = group[t];
        }
    }

    return min;
}

static DFA *supprimer_inaccessibles(DFA *dfa) {
    bool vis[MAX_DFA_STATES] = {0};
    int queue[MAX_DFA_STATES];
    int h = 0, t = 0;

    vis[dfa->initial] = true;
    queue[t++] = dfa->initial;

    while (h < t) {
        int u = queue[h++];
        for (int c = 0; c < ASCII_LEN; c++) {
            int v = dfa->trans[u][c];
            if (v != -1 && !vis[v]) {
                vis[v] = true;
                queue[t++] = v;
            }
        }
    }

    int map[MAX_DFA_STATES];
    int new_count = 0;
    for (int i = 0; i < dfa->state_count; i++) {
        if (vis[i]) map[i] = new_count++;
        else map[i] = -1;
    }

    DFA *res = (DFA *)malloc(sizeof(DFA));
    if (!res) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < MAX_DFA_STATES; i++) {
        for (int c = 0; c < ASCII_LEN; c++) res->trans[i][c] = -1;
        res->accept_token[i] = -1;
    }

    res->state_count = new_count;
    res->initial = map[dfa->initial];

    for (int i = 0; i < dfa->state_count; i++) {
        if (!vis[i]) continue;
        int ni = map[i];
        res->accept_token[ni] = dfa->accept_token[i];
        for (int c = 0; c < ASCII_LEN; c++) {
            int v = dfa->trans[i][c];
            if (v != -1 && vis[v]) res->trans[ni][c] = map[v];
        }
    }

    return res;
}

static void afficher_afn(NFA *nfa) {
    printf("\n=== AFN (Transitions) ===\n");
    printf("Initial: %d\n", nfa->start);
    for (int i = 0; i < nfa->trans_count; i++) {
        Transition t = nfa->trans[i];
        if (t.val == EPSILON) {
            printf("  %d --(EPS)--> %d\n", t.src, t.dest);
        } else {
            printf("  %d --('%c')--> %d\n", t.src, (char)t.val, t.dest);
        }
    }
}

static void afficher_afd(DFA *dfa, const char *title) {
    printf("\n=== %s ===\n", title);
    printf("Etats finaux: { ");
    for (int i = 0; i < dfa->state_count; i++) {
        if (dfa->accept_token[i] != -1) printf("%d ", i);
    }
    printf("}\n");
    printf("-------------------------------\n");

    for (int i = 0; i < dfa->state_count; i++) {
        for (int c = 0; c < ASCII_LEN; c++) {
            if (dfa->trans[i][c] != -1) {
                printf("  %d  --('%c')-->  %d\n", i, (char)c, dfa->trans[i][c]);
            }
        }
    }
    printf("-------------------------------\n");
}

static void print_tokens(const TokenSpec *specs, int count) {
    printf("\n=== Tokens (subset) ===\n");
    for (int i = 0; i < count; i++) {
        printf("  %-12s : %s\n", specs[i].name, specs[i].regex);
    }
}

static void tokenize_input(DFA *dfa, const TokenSpec *specs, int spec_count, const char *input) {
    int i = 0;
    int line = 1;
    int col = 1;

    while (input[i]) {
        int start = i;
        int start_col = col;
        int state = dfa->initial;
        int last_accept = -1;
        int last_pos = -1;

        int j = i;
        int col_j = col;
        // Longest-match: keep the last accepting state while advancing.
        while (input[j]) {
            unsigned char c = (unsigned char)input[j];
            int next = dfa->trans[state][c];
            if (next == -1) break;
            state = next;
            if (dfa->accept_token[state] != -1) {
                last_accept = dfa->accept_token[state];
                last_pos = j + 1;
            }
            if (input[j] == '\n') {
                col_j = 1;
            } else {
                col_j++;
            }
            j++;
        }

        if (last_accept == -1) {
            printf("Lexical error at line %d, column %d: '%c'\n", line, col, input[i]);
            return;
        }

        int len = last_pos - start;
        if (!specs[last_accept].skip) {
            printf("%-12s : ", specs[last_accept].name);
            for (int k = 0; k < len; k++) putchar(input[start + k]);
            printf("  (line %d, col %d)\n", line, start_col);
        }

        for (int k = 0; k < len; k++) {
            if (input[start + k] == '\n') {
                line++;
                col = 1;
            } else {
                col++;
            }
        }
        i = last_pos;
    }
}

static NFA build_lexical_nfa(const TokenSpec *specs, int count) {
    NFA nfa;
    nfa.start = 0;
    nfa.state_count = 0;
    nfa.trans_count = 0;

    int start = new_state(&nfa);
    nfa.start = start;

    // Thompson per token, then one global start to branch to each regex.
    for (int i = 0; i < count; i++) {
        RegexTok toks[1024];
        RegexTok toks2[2048];
        RegexTok post[2048];

        int n1 = tokenize_regex(specs[i].regex, toks);
        int n2 = insert_concat(toks, n1, toks2);
        int n3 = to_postfix(toks2, n2, post);

        Frag f = build_from_postfix(&nfa, post, n3);
        add_trans(&nfa, start, f.start, EPSILON);
        nfa.accept_token[f.end] = i;
    }

    return nfa;
}

int main(void) {
    TokenSpec specs[] = {
        {"WS", "[ \t\n\r]+", true},
        {"Program", "Program", false},
        {"EndProgram", "EndProgram", false},
        {"make", "make", false},
        {"put", "put", false},
        {"if", "if", false},
        {"else", "else", false},
        {"while", "while", false},
        {"Input", "Input", false},
        {"Output", "Output", false},
        {"<=" , "<=", false},
        {">=", ">=", false},
        {"==", "==", false},
        {"!=", "!=", false},
        {"<", "<", false},
        {">", ">", false},
        {"+", "\\+", false},
        {"-", "-", false},
        {"*", "\\*", false},
        {"/", "/", false},
        {"=", "=", false},
        {"(", "\\(", false},
        {")", "\\)", false},
        {"{", "\\{", false},
        {"}", "\\}", false},
        {"[", "\\[", false},
        {"]", "\\]", false},
        {",", ",", false},
        {";", ";", false},
        {".", "\\.", false},
        {"REAL", "[0-9]+\\.[0-9]+", false},
        {"INT", "[0-9]+", false},
        {"ID", "[a-zA-Z_][a-zA-Z0-9_]*", false}
    };

    int spec_count = (int)(sizeof(specs) / sizeof(specs[0]));

    NFA nfa = build_lexical_nfa(specs, spec_count);
    DFA *dfa = nfa_to_dfa(&nfa);
    DFA *min = minimiser_dfa(dfa);
    DFA *min_clean = supprimer_inaccessibles(min);

    afficher_afd(min_clean, "AFD Minimal");

    printf("\nEntrez une ligne source a scanner:\n");
    char input[2048];
    if (fgets(input, sizeof(input), stdin)) {
        tokenize_input(min_clean, specs, spec_count, input);
    }

    free(dfa);
    free(min);
    free(min_clean);
    return 0;
}
