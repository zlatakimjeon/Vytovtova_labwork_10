#ifndef GRAPH_H
#define GRAPH_H

typedef struct AdjNode {
    int v;
    struct AdjNode* next;
} AdjNode;

typedef struct Graph {
    int n;
    AdjNode** head;
} Graph;

typedef struct {
    AdjNode* current;
} AdjIterator;

Graph* graph_create(int n);
void graph_add_edge(Graph* g, int u, int v);
void graph_free(Graph* g);
AdjIterator adj_iterator(Graph* g, int u);
int adj_has_next(AdjIterator* it);
int adj_next(AdjIterator* it);
int graph_degree(Graph* g, int v, const int removed[]);
int* color_graph_5(Graph* g);

#endif
