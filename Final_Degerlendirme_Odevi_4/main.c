#include <stdio.h>
#include <stdlib.h>
#include "hash.h"
#include "graph.h"

int main() {
    // 1. SISTEM ON HAZIRLIKLARI (Graf ve Hash Tablosu Baslangici)
    Graph logistic_network;
    init_graph(&logistic_network);
    
    set_city_name(&logistic_network, 0, "Istanbul");
    set_city_name(&logistic_network, 1, "Ankara");
    set_city_name(&logistic_network, 2, "Izmir");
    set_city_name(&logistic_network, 3, "Bursa");
    set_city_name(&logistic_network, 4, "Antalya");

    add_edge(&logistic_network, 0, 1); // Istanbul - Ankara
    add_edge(&logistic_network, 0, 3); // Istanbul - Bursa
    add_edge(&logistic_network, 1, 4); // Ankara - Antalya
    add_edge(&logistic_network, 2, 3); // Izmir - Bursa
    add_edge(&logistic_network, 2, 4); // Izmir - Antalya

    Package hash_table[TABLE_SIZE];
    init_hash_table(hash_table);

    int secim;
    
    // 2. KULLANICI ARAYUZU (MENÜ)
    while (1) {
        printf("\n======================================================\n");
        printf("   LOJISTIK YONETIM SISTEMI - ODEV KONTROL MENUSU\n");
        printf("======================================================\n");
        printf("1. Otomatik Test Senaryosu (5 Veri, Bellek Raporu, Hash)\n");
        printf("2. Manuel Rota Sorgulama (BFS ile En Kisa Yol)\n");
        printf("3. Cikis\n");
        printf("------------------------------------------------------\n");
        printf("Lutfen bir islem seciniz (1-3): ");
        
        if (scanf("%d", &secim) != 1) {
            printf("Gecersiz giris! Lutfen bir sayi girin.\n");
            while(getchar() != '\n'); // Tamponu temizle
            continue;
        }

        switch (secim) {
            case 1:
                printf("\n>>> 1. SECENEK: OTOMATIK TEST VE BELLEK IZLEME <<<\n\n");
                printf("[SISTEM] Graph Yapisi Bellek Adresi: %p\n", (void*)&logistic_network);
                printf("[SISTEM] Hash Tablosu Baslangic Adresi: %p\n\n", (void*)hash_table);
                
                // 5 Veri Giriþi (Çakýþma Senaryosu)
                printf("--- Paket Ekleme Islemleri ---\n");
                insert_package(hash_table, 105, "Elektronik Parca", 0); 
                insert_package(hash_table, 215, "Medikal Malzeme", 1);  
                insert_package(hash_table, 325, "Kitap Kolisi", 2);     
                insert_package(hash_table, 401, "Yedek Parca", 3);      
                insert_package(hash_table, 502, "Tekstil Urunu", 4);    

                // Hibrit Sorgulama Testi
                printf("\n--- Hibrit Sistem Sorgulama Testi ---\n");
                int test_id = 215;
                printf("Aranan Paket ID: %d\n", test_id);
                Package* found_pkg = search_package(hash_table, test_id);
                
                if (found_pkg != NULL) {
                    printf("Durum: Paket Bulundu! (Bellek Adresi: %p)\n", (void*)found_pkg);
                    printf("Icerik: %s | Bulundugu Sehir: %s\n", 
                           found_pkg->content, 
                           logistic_network.city_names[found_pkg->current_city_id]);
                    
                    // Bulunduðu þehirden aðý gez
                    bfs_traverse(&logistic_network, found_pkg->current_city_id);
                } else {
                    printf("Durum: Paket bulunamadi.\n");
                }
                break;

            case 2:
                printf("\n>>> 2. SECENEK: MANUEL ROTA SORGULAMA (BFS) <<<\n\n");
                printf("Mevcut Lojistik Merkezleri: \n");
                int i; 
                for(i = 0; i < MAX_CITIES; i++) {
                    printf("[%d] %s\n", i, logistic_network.city_names[i]);
                }

                int baslangic, bitis;
                printf("\nCikis Yapilacak Sehir ID (0-4): ");
                scanf("%d", &baslangic);
                
                printf("Ulasilacak Hedef Sehir ID (0-4): ");
                scanf("%d", &bitis);

                if (baslangic >= 0 && baslangic < MAX_CITIES && bitis >= 0 && bitis < MAX_CITIES) {
                    bfs_shortest_path(&logistic_network, baslangic, bitis);
                } else {
                    printf("\nHata: Lutfen 0 ile 4 arasinda gecerli sehir ID'leri girin!\n");
                }
                break;

            case 3:
                printf("\nSistemden cikiliyor. Iyi gunler!\n");
                return 0;

            default:
                printf("\nHatalý secim yaptiniz. Lutfen 1, 2 veya 3 tuslayin.\n");
                break;
        }
    }

    return 0;
}
