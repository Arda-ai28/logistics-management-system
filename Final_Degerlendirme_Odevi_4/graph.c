#include <stdio.h>
#include <string.h>
#include "graph.h"

void init_graph(Graph* g) {
	int i;
    for(i = 0; i < MAX_CITIES; i++) {
    	int j;
        for(j = 0; j < MAX_CITIES; j++) {
            g->adj_matrix[i][j] = 0;
        }
    }
}

void set_city_name(Graph* g, int city_id, const char* name) {
    if(city_id >= 0 && city_id < MAX_CITIES) {
        strcpy(g->city_names[city_id], name);
    }
}

void add_edge(Graph* g, int src, int dest) {
    if(src >= 0 && src < MAX_CITIES && dest >= 0 && dest < MAX_CITIES) {
        g->adj_matrix[src][dest] = 1;
        g->adj_matrix[dest][src] = 1; // Rotalar çift yönlü
    }
}

// BFS (Breadth-First Search) Að Tarama / Gezinme Algoritmasý
void bfs_traverse(Graph* g, int start_city_id) {
    int visited[MAX_CITIES] = {0};
    int queue[MAX_CITIES];
    int front = 0, rear = 0;

    visited[start_city_id] = 1;
    queue[rear++] = start_city_id;

    printf("\n>>> BFS ILE TUM LOJISTIK AGININ TARANMASI (TRAVERSAL) <<<\n");
    printf("[BILGI] %s merkezinden baslayarak agdaki tum sehirler radar gibi taranir.\n", g->city_names[start_city_id]);
    printf("Ag Tarama Sirasi: ");
    
    while (front < rear) {
        int current_city = queue[front++];
        printf("[%s]", g->city_names[current_city]);

        // Son eleman deðilse ok iþareti koy
        if (front < rear || front == rear) { // Sadece görsel düzeltme
             printf(" -> ");
        }
		int i;
        for (i = 0; i < MAX_CITIES; i++) {
            if (g->adj_matrix[current_city][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("TUM AG TARANDI\n");
}

// Ýki þehir arasýndaki en kýsa rotayý bulup yazdýran BFS fonksiyonu (Adým Ýzlemeli)
void bfs_shortest_path(Graph* g, int start, int end) {
    int visited[MAX_CITIES] = {0};
    int parent[MAX_CITIES]; 
    int queue[MAX_CITIES];
    int front = 0, rear = 0;
	int i;
    for(i = 0; i < MAX_CITIES; i++) {
        parent[i] = -1;
    }

    visited[start] = 1;
    queue[rear++] = start;
    int found = 0; 

    printf("\n>>> BFS RADARI AKTIF: [%s] ARANIYOR <<<\n", g->city_names[end]);
    printf("Arama Adimlari: ");

    while(front < rear) {
        int current_city = queue[front++];

        // O an hangi þehre baktýðýmýzý ekrana yazdýrýyoruz (Otomatikteki gibi)
        printf("[%s]", g->city_names[current_city]);

        // Eðer baktýðýmýz þehir hedef þehir ise taramayý durdur
        if(current_city == end) {
            found = 1;
            printf(" ---> HEDEF BULUNDU!\n");
            break;
        } else {
            printf(" -> "); // Hedef deðilse aramaya devam et
        }

        // Komþularý kuyruða ekle
        int i; 
        for(i = 0; i < MAX_CITIES; i++) {
            if(g->adj_matrix[current_city][i] == 1 && !visited[i]) {
                visited[i] = 1;
                parent[i] = current_city; 
                queue[rear++] = i;
            }
        }
    }

    // Hedef bulunduysa net rotayý çiz
    if(found) {
        int path[MAX_CITIES];
        int count = 0;
        int curr = end;

        while(curr != -1) {
            path[count++] = curr;
            curr = parent[curr];
        }

        printf("\n>>> [%s - %s] SEFERI ICIN EN KISA ROTA <<<\n", g->city_names[start], g->city_names[end]);
        printf("Guzergah:  ");
		int i;
        for(i = count - 1; i >= 0; i--) {
            printf("%s", g->city_names[path[i]]);
            if(i != 0) printf(" ===> "); 
        }
        printf("\nAktarma Sayisi: %d\n", count - 1); 
        printf("------------------------------------------------------\n");
    } else {
        printf("\n[HATA] Bu iki sehir arasinda bir lojistik baglantisi bulunmuyor!\n");
    }
}
