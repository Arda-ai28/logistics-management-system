# logistics-management-system
**Lojistik Ağ Yönetim ve Paket Takip Sistemi**
        Bu proje, kargo paketlerinin hızlı indekslenmesi ve şehirler arası lojistik ağında en kısa rotaların bulunması amacıyla geliştirilmiş hibrit bir veri yapısı uygulamasıdır. Sistem, C programlama dilinde mantıksal katmanlarına göre ayrılmış çoklu dosya (multi-file) mimarisi kullanılarak tasarlanmıştır.

**Proje Amacı ve Kapsamı**
        Bu sistem, veri yapıları ve algoritmalar dersi kapsamında iki temel konsepti bir araya getirerek gerçek dünya lojistik problemlerine bir model sunar:

++ Paket bilgilerinin ve anlık konumlarının hızlı sorgulanması için Hash Tablosu (Hash Table).

++ Şehirler arası lojistik ağın modellenmesi ve şube/aktarma rotalarının hesaplanması için Graf (Graph) veri yapısı.

**Mimari ve Kullanılan Algoritmalar**
1. Hash Tablosu (İndeksleme Katmanı):
Kargo paketleri, bellek üzerinde O(1) karmaşıklığına yakın bir hızda sorgulanmak üzere tasarlanmıştır.

Hash Fonksiyonu (Tip A): Paket ID'leri üzerinden modulo aritmetiği kullanılarak indeks hesaplaması yapılır.

Çakışma Yönetimi (Collision Resolution): Çakışma durumlarında "Açık Adresleme (Open Addressing) - Doğrusal Yoklama (Linear Probing)" tekniği uygulanmıştır. Dizi kaydırmaları ile bellek bütünlüğü korunmuştur.

2. Graf Yapısı (Rota Katmanı):
Lojistik merkezleri (şehirler) ve aralarındaki bağlantılar Komşuluk Matrisi (Adjacency Matrix) ile çift yönlü (undirected) olarak modellenmiştir.

Arama Algoritması: Şehirler arası ağ taraması ve hedefe giden en az aktarmalı (en kısa) yolun bulunması için BFS (Breadth-First Search) algoritması kullanılmıştır. Algoritma, ağaç gezinimi sırasında hedefe ulaştığında erken çıkış (early exit) yaparak işlemci performansını optimize eder.

**Proje Dosya Yapısı**
        Proje, sorumlulukların ayrılması (Separation of Concerns) prensibine uygun olarak modüllere bölünmüştür:

hash.h / hash.c: Kargo paket yapısını (struct), hash fonksiyonunu ve açık adresleme operasyonlarını içeren veri yönetim katmanı.

graph.h / graph.c: Şehir düğümlerini, komşuluk matrisini, BFS gezinme ve rota çıkarma algoritmalarını barındıran ağ katmanı.

main.c: Sistem bileşenlerini entegre eden, kullanıcı arayüzünü (menü) ve dinamik oluşturulan yapıların bellek (RAM) adreslerini şematik doğrulama için ekrana basan ana kontrolcü.

**Kurulum ve Derleme**
        Bu proje standart kütüphaneler kullanılarak geliştirilmiştir. Kodların doğru derlenmesi için C99 standardının kullanılması gerekmektedir.

GCC Derleyicisi ile Terminal/Komut Satırından Derlemek İçin:

gcc main.c hash.c graph.c -o LojistikSistemi.exe -std=c99
Dev-C++ veya VS Code Ortamında Çalıştırmak İçin:
Projeye ait tüm .c ve .h dosyalarının aynı dizin içerisinde bulunduğundan emin olunuz. Derleyici (Compiler) ayarlarından -std=c99 parametresinin aktif edilmesi gerekmektedir.

**Kullanım**
        Program çalıştırıldığında kullanıcıyı interaktif bir konsol menüsü karşılar:

Otomatik Test Senaryosu: Sisteme rastgele ve kasten çakışma yaratacak 5 farklı paket eklenir. Bellek izleme raporu için struct yapılarının pointer adresleri (0x...) ekrana yazdırılır. Sistem entegrasyonunu doğrulamak için tasarlanmıştır.

Manuel Rota Sorgulama: Kullanıcıdan başlangıç ve bitiş şehir ID'leri alınır. Arka planda çalışan BFS algoritmasının adım adım tarama süreci (ağ radarı) ve bulunan en kısa aktarma rotası ekrana dökülür.

Çıkış: Programı sonlandırır.
