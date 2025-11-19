#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/graph.h"

Graph* graph_create(int n) {
    Graph* g = malloc(sizeof(Graph));
    g->n = n;
    g->head = calloc(n, sizeof(AdjNode*));
    return g;
}

void graph_add_edge(Graph* g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->n || v >= g->n) return;
    AdjNode* a = malloc(sizeof(AdjNode));
    a->v = v;
    a->next = g->head[u];
    g->head[u] = a;
    AdjNode* b = malloc(sizeof(AdjNode));
    b->v = u;
    b->next = g->head[v];
    g->head[v] = b;
}

void graph_free(Graph* g) {
    if (!g) return;
    for (int i = 0; i < g->n; i++) {
        AdjNode* cur = g->head[i];
        while (cur) {
            AdjNode* tmp = cur;
            cur = cur->next;
            free(tmp);
        }
    }
    free(g->head);
    free(g);
}

AdjIterator adj_iterator(Graph* g, int u) {
    AdjIterator it;
    it.current = g->head[u];
    return it;
}

int adj_has_next(AdjIterator* it) {
    return it->current != NULL;
}

int adj_next(AdjIterator* it) {
    int v = it->current->v;
    it->current = it->current->next;
    return v;
}

int graph_degree(Graph* g, int v, const int removed[]) {
    int d = 0;
    AdjIterator it = adj_iterator(g, v);
    while (adj_has_next(&it)) {
        int u = adj_next(&it);
        if (!removed || !removed[u]) d++;
    }
    return d;
}

static void dfs_kempe(Graph* g, int v, int c1, int c2, int color[], int seen[]) {
    seen[v] = 1;
    AdjIterator it = adj_iterator(g, v);
    while (adj_has_next(&it)) {
        int u = adj_next(&it);
        if (!seen[u] && (color[u] == c1 || color[u] == c2)) dfs_kempe(g, u, c1, c2, color, seen);
    }
}

static int kempe_swap_if_separates(Graph* g, int v, int neigh, int color[], int c1, int c2) {
    int n = g->n;
    int* seen = calloc(n, sizeof(int));
    dfs_kempe(g, neigh, c1, c2, color, seen);
    int res = !seen[v];
    if (res) {
        for (int i = 0; i < n; i++) {
            if (seen[i]) {
                if (color[i] == c1) color[i] = c2;
                else if (color[i] == c2) color[i] = c1;
            }
        }
    }
    free(seen);
    return res;
}

int* color_graph_5(Graph* g) {
    int n = g->n;
    if (n == 0) return NULL;
    int* removed = calloc(n, sizeof(int));
    int* stack = malloc(n * sizeof(int));
    int top = 0;
    int remain = n;
    while (remain > 0) {
        int found = -1;
        for (int i = 0; i < n; i++)
            if (!removed[i] && graph_degree(g, i, removed) <= 5) {
                found = i;
                break;
            }
        if (found == -1) {
            int best = -1, bestd = 1e9;
            for (int i = 0; i < n; i++) {
                if (!removed[i]) {
                    int d = graph_degree(g, i, removed);
                    if (d < bestd) {
                        bestd = d;
                        best = i;
                    }
                }
            }
            found = best;
        }
        removed[found] = 1;
        stack[top++] = found;
        remain--;
    }
    int* color = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) color[i] = -1;
    while (top > 0) {
        int v = stack[--top];
        int used[5] = {0};
        AdjIterator it = adj_iterator(g, v);
        while (adj_has_next(&it)) {
            int u = adj_next(&it);
            if (color[u] >= 0 && color[u] < 5)
                used[color[u]] = 1;
        }
        int c = -1;
        for (int k = 0; k < 5; k++) {
            if (!used[k]) {
                c = k;
                break;
            }
        }
        if (c != -1) {
            color[v] = c;
            continue;
        }
        int neighs[10];
        int nn = 0;
        it = adj_iterator(g, v);
        while (adj_has_next(&it) && nn < 10) neighs[nn++] = adj_next(&it);
        int freed = 0;
        for (int i = 0; i < nn && !freed; i++)
            for (int j = i+1; j < nn && !freed; j++) {
                int c1 = color[neighs[i]];
                int c2 = color[neighs[j]];
                if (c1 == c2) continue;
                if (kempe_swap_if_separates(g, v, neighs[i], color, c1, c2)) freed = 1;
                else if (kempe_swap_if_separates(g, v, neighs[j], color, c1, c2)) freed = 1;
            }
        int used2[5] = {0};
        it = adj_iterator(g, v);
        while (adj_has_next(&it)) {
            int u = adj_next(&it);
            if (color[u] >= 0 && color[u] < 5) used2[color[u]] = 1;
        }
        for (int k = 0; k < 5; k++) if (!used2[k]) {
            color[v] = k;
            break;
        }
        if (color[v] == -1) color[v] = 0;
    }
    free(stack);
    free(removed);
    return color;
}
