#include <stdio.h>
#include <string.h>
#include "hash.h"

void init_hash_table(Package table[]) {
	int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        table[i].is_empty = 1; // Tabloyu baþlangýçta boþ olarak iþaretle
    }
}

// Tip A Hash Fonksiyonu: Modulo Aritmetiði
int hash_function_A(int key) {
    return key % TABLE_SIZE;
}

// Açýk Adresleme (Linear Probing) ile Ekleme
void insert_package(Package table[], int id, const char* content, int city_id) {
    int index = hash_function_A(id);
    int original_index = index;
    int collision_count = 0;

    // Doluysa bir sonraki indekse geç (Açýk Adresleme)
    while (table[index].is_empty == 0) {
        collision_count++;
        index = (index + 1) % TABLE_SIZE;
        if (index == original_index) {
            printf("Hata: Hash tablosu dolu!\n");
            return;
        }
    }

    // Paketi yerleþtir
    table[index].package_id = id;
    strcpy(table[index].content, content);
    table[index].current_city_id = city_id;
    table[index].is_empty = 0;

    // Bellek Ýzleme Raporu için çýktý (0x...)
    printf("[BELLEK IZLEME] Paket %d, Index %d'ye eklendi. (Cakisma: %d, Bellek Adresi: %p)\n", 
           id, index, collision_count, (void*)&table[index]);
}

// Paket Sorgulama
Package* search_package(Package table[], int id) {
    int index = hash_function_A(id);
    int original_index = index;

    while (table[index].is_empty != 1) {
        if (table[index].is_empty == 0 && table[index].package_id == id) {
            return &table[index]; // Paketin bellek adresini döndür
        }
        index = (index + 1) % TABLE_SIZE;
        if (index == original_index) {
            break; // Tablo tam tur atýldý, bulunamadý
        }
    }
    return NULL;
}
