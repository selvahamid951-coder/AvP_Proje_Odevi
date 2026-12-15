# Isıl Deney Simülasyonu (C Programlama Projesi)

Bu proje, Algoritmalar ve Programlama (AvP) dersi kapsamında **Selwa Hamid Muhammed (25360859438 - Şube 1)** tarafından geliştirilmiş, bir malzeme mühendisinin laboratuvarda sekiz farklı malzeme (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) üzerinde gerçekleştirdiği dokuz farklı ısıl deneyi simüle eden konsol tabanlı bir C uygulamasıdır.

## Deneyler
1. Isı Miktarı Deneyi
2. Sıcaklık Değişimi Deneyi
3. Kütle Ölçüm Deneyi
4. Isı Sığası Deneyi
5. Boyca Uzama Deneyi
6. Hacimce Genleşme Deneyi
7. Isı İletimi Deneyi
8. Isıtıcı Süresi Deneyi
9. Isıl Denge (Kalorimetre) Deneyi

## Teknik Kurallar
- Yalnızca standart C kütüphaneleri (`stdio.h`, `stdlib.h`) kullanılmıştır.
- `struct` kullanılmamış, malzeme verileri paralel dizilerde tutulmuştur.
- Dizi erişimleri pointer aritmetiği (`*(ptr + i)`) ile yapılmıştır.
- Her deneyde sonuç dizisi `malloc` ile ayrılıp `free` ile serbest bırakılmıştır.
- Mutlak değer için ternary operatör (`?:`) kullanılmıştır.

## Derleme ve Çalıştırma
```bash
gcc main.c -o proje
./proje
```
