#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

static int check_colors(Graph *g, int *colors) {
    for (int u = 0; u < g->n; u++) {
        AdjIterator it = adj_iterator(g, u);
        while (adj_has_next(&it)) {
            int v = adj_next(&it);
            if (colors[u] == colors[v]) return 0;
        }
    }
    return 1;
}

static int test_empty_graph() {
    Graph *g = graph_create(0);
    int *colors = color_graph_5(g);
    free(colors);
    graph_free(g);
    printf("test_empty_graph passed\n");
    return 1;
}

static int test_single_vertex() {
    Graph *g = graph_create(1);
    int *colors = color_graph_5(g);
    int pass = (colors[0] >= 0 && colors[0] < 5);
    printf("test_single_vertex %s\n", pass ? "passed" : "failed");
    free(colors);
    graph_free(g);
    return pass;
}

static int test_connected_graph() {
    Graph *g = graph_create(5);
    graph_add_edge(g, 0, 1);
    graph_add_edge(g, 1, 2);
    graph_add_edge(g, 2, 3);
    graph_add_edge(g, 3, 4);
    graph_add_edge(g, 4, 0);

    int *colors = color_graph_5(g);
    int pass = check_colors(g, colors);
    printf("test_connected_graph %s\n", pass ? "passed" : "failed");
    free(colors);
    graph_free(g);
    return pass;
}

static int test_disconnected_graph() {
    Graph *g = graph_create(6);
    graph_add_edge(g, 0, 1);
    graph_add_edge(g, 1, 2);
    graph_add_edge(g, 3, 4);
    graph_add_edge(g, 4, 5);

    int *colors = color_graph_5(g);
    int pass = check_colors(g, colors);
    printf("test_disconnected_graph %s\n", pass ? "passed" : "failed");
    free(colors);
    graph_free(g);
    return pass;
}

static int test_vertex_with_max_neighbors() {
    Graph *g = graph_create(6);
    graph_add_edge(g, 0, 1);
    graph_add_edge(g, 0, 2);
    graph_add_edge(g, 0, 3);
    graph_add_edge(g, 0, 4);
    graph_add_edge(g, 0, 5);

    int *colors = color_graph_5(g);
    int pass = check_colors(g, colors);
    printf("test_vertex_with_max_neighbors %s\n", pass ? "passed" : "failed");
    free(colors);
    graph_free(g);
    return pass;
}

static int test_isolated_vertices() {
    Graph *g = graph_create(5);
    int *colors = color_graph_5(g);
    int pass = 1;
    for (int i = 0; i < 5; i++) if (colors[i] < 0 || colors[i] >= 5) pass = 0;
    printf("test_isolated_vertices %s\n", pass ? "passed" : "failed");
    free(colors);
    graph_free(g);
    return pass;
}

static int test_large_graph() {
    int n = 50;
    Graph *g = graph_create(n);
    for (int i = 0; i < n-1; i++) graph_add_edge(g, i, i+1);
    int *colors = color_graph_5(g);
    int pass = check_colors(g, colors);
    printf("test_large_graph %s\n", pass ? "passed" : "failed");
    free(colors);
    graph_free(g);
    return pass;
}

int main() {
    int all_passed = 1;
    all_passed &= test_empty_graph();
    all_passed &= test_single_vertex();
    all_passed &= test_connected_graph();
    all_passed &= test_disconnected_graph();
    all_passed &= test_vertex_with_max_neighbors();
    all_passed &= test_isolated_vertices();
    all_passed &= test_large_graph();

    if (all_passed) printf("All tests passed\n");
    else printf("Some tests failed\n");
    return 0;
}
