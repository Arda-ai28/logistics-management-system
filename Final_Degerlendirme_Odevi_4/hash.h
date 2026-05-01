#ifndef HASH_H
#define HASH_H

#define TABLE_SIZE 10 // Kolay çakýþma testi için küçük tuttuk

// Lojistik Paket Yapýsý
typedef struct {
    int package_id;       // Kargo Takip No (Anahtar)
    char content[50];     // Kargo Ýçeriði
    int current_city_id;  // Kargonun bulunduðu þehrin Graph'taki ID'si
    int is_empty;         // 1: Boþ, 0: Dolu
} Package;

// Fonksiyon Prototipleri
void init_hash_table(Package table[]);
int hash_function_A(int key);
void insert_package(Package table[], int id, const char* content, int city_id);
Package* search_package(Package table[], int id);

#endif
