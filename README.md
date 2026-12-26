# Yasan Market

Market kasası: barkod okutma, satış, günlük ciro ve ürün yönetimi. Windows için tek dosya (.exe), kurulum gerektirmez, tarayıcı veya internet olmadan çalışır.

## Kullanım
1. `Yasan_Market.exe` dosyasını indirin.
2. Çift tıklayıp açın.
3. Veriler aynı klasördeki `urunler.json`, `satislar.json`, `sepet.json` dosyalarında saklanır (yoksa otomatik oluşur).

Windows SmartScreen uyarı verirse "Ek bilgi" → "Yine de çalıştır" ile açabilirsiniz; dosya imzasız olduğu için bu uyarı normaldir.

## Derleme (kaynak koddan)
MSYS2/mingw-w64 ile:
```
windres r.rc r.o
g++ -municode -mwindows -static -O2 -s -std=c++17 m.cpp r.o -o Yasan_Market.exe -lcomctl32 -lcomdlg32 -lwinhttp -lgdi32
```
