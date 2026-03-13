# PGM Image Processing Tool

Bu proje, **PGM (Portable Gray Map)** formatındaki görüntüler (P2 ve P5) üzerinde çeşitli görüntü işleme algoritmalarını uygulayan bir C uygulamasıdır. Kullanıcı dostu bir menü aracılığıyla görüntüleri yükleyebilir, ölçekleyebilir, filtreleyebilir ve sonuçları kaydedebilirsiniz.

## 🚀 Özellikler

Uygulama aşağıdaki temel işlevleri desteklemektedir:

### 1. Dosya İşlemleri
*   **Yükleme (Load):** P2 (ASCII) ve P5 (Binary) formatındaki PGM dosyalarını okuyabilir.
*   **Kaydetme (Save):** İşlenen görüntüleri tekrar P2 veya P5 formatında kaydedebilir.

### 2. Geometrik İşlemler (Zoom/Shrink)
*   **Zoom:** Görüntüyü 2x veya 3x oranında büyütme (Pixel Replication).
*   **Shrink:** Görüntüyü 0.5x veya 0.25x oranında küçültme (Average Pooling).

### 3. Filtreleme (Smoothing)
*   **Average Filter (3x3):** Görüntüdeki gürültüyü azaltmak için ortalama filtresi.
*   **Median Filter (3x3):** Görüntüdeki "tuz ve biber" gürültüsünü temizlemek için medyan filtresi.

### 4. Kenar Belirleme (Edge Detection)
*   **Sobel Operatörü:** Yatay ve dikey gradyanları kullanarak kenar tespiti.
*   **Prewitt Operatörü:** Gradyan tabanlı alternatif kenar belirleme.
*   **Canny Edge Detection:** En gelişmiş kenar belirleme yöntemi. Şu aşamaları içerir:
    *   Gaussian Blur (Gürültü giderme)
    *   Gradient Calculation (Yön ve şiddet hesabı)
    *   Non-Maximum Suppression (Kenar inceltme)
    *   Hysteresis Thresholding (Bağlantılı kenar takibi)

### 5. Doku Analizi (Texture Analysis)
*   **Local Binary Patterns (LBP):** Görüntünün yerel doku özelliklerini çıkaran 8-bitlik kodlama algoritması.

## 🛠️ Kurulum ve Çalıştırma

### Gereksinimler
*   C Derleyicisi (GCC, Clang, MSVC vb.)
*   Standart C Kütüphaneleri (`stdio`, `stdlib`, `string`, `math`)

### Derleme
Terminal veya komut satırını açarak aşağıdaki komutu çalıştırın:

```bash
gcc main.c -o image_processor -lm
```
*(Not: `-lm` parametresi matematik kütüphanesini bağlamak içindir.)*

### Çalıştırma
```bash
./image_processor
```

## 📂 Proje Yapısı

*   `main.c`: Tüm uygulama mantığını, menü sistemini ve algoritmaları içeren kaynak kod.
*   `sample.pgm`, `baboooooon.ascii.pgm`: Test amaçlı örnek görüntü dosyaları.
*   `.idea/`: IDE (CLion/IntelliJ) konfigürasyon dosyaları.

## 📖 Kullanım Notları
*   Programı çalıştırdığınızda ilk olarak **1 - Load Image** seçeneği ile bir dosya yolu girmeniz gerekir.
*   Dosya yollarını girerken dosya uzantısını (`.pgm`) eklemeyi unutmayın.
*   İşlemleri yaptıktan sonra sonucu kalıcı hale getirmek için **6 - Save Image** seçeneğini kullanın.


