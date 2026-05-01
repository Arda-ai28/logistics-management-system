#ifndef GRAPH_H
#define GRAPH_H

#define MAX_CITIES 5

// Graf Yapýsý (Komþuluk Matrisi)
typedef struct {
    int adj_matrix[MAX_CITIES][MAX_CITIES]; // Rota baðlantýlarý
    char city_names[MAX_CITIES][50];        // Þehir isimleri
} Graph;

// Fonksiyon Prototipleri
void init_graph(Graph* g);
void set_city_name(Graph* g, int city_id, const char* name);
void add_edge(Graph* g, int src, int dest);
void bfs_traverse(Graph* g, int start_city_id);
void bfs_shortest_path(Graph* g, int start, int end);

#endif
