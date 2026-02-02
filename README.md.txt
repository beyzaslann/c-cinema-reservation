# CineJABA Cinema Automation System (C)

A console-based cinema automation system developed in C.  
The application manages the complete ticket purchasing flow including user registration/login, movie selection, seat reservation, ticket generation, food & beverage ordering, and payment processing.

## Features
- User **registration** and **login**
- Stores users in a file: `kullanicilar.txt` (auto-created/updated)
- **Movie selection** with automatic price calculation
- **10x10 seat layout** (Columns A–J, Rows 1–10) with reservation system
- **Ticket quantity** and **total cost** calculation
- **Random ticket number** generation
- **Food & beverage menu** ordering
- Payment options: **Cash** or **Credit Card**

## Project Structure
- `main.c` → Main source code of the application
- `Rapor.docx` → Project documentation/report
- `kullanicilar.txt` → Runtime user data file (not recommended to upload to repository)

## How to Run

### Option 1 – Dev-C++
1. Open Dev-C++
2. File → Open → `main.c`
3. Execute → Compile & Run (F11)

### Option 2 – Code::Blocks
1. Open Code::Blocks
2. Create a Console Application project or open `main.c`
3. Build & Run

### Option 3 – GCC (MinGW)
Run from terminal inside the project folder:

```bash
gcc main.c -o cinejaba
./cinejaba




# CineJABA Sinema Otomasyonu (C)

Konsol tabanlı bir sinema otomasyonu uygulamasıdır. Kullanıcı kayıt/giriş işlemlerinin ardından film seçimi, 10x10 koltuk rezervasyonu, bilet numarası üretimi, yiyecek–içecek siparişi ve ödeme (nakit/kredi kartı) adımlarını tek akışta yönetir.

## Özellikler
- Kullanıcı **kayıt olma** ve **giriş yapma**
- Kullanıcıları dosyada saklama: `kullanicilar.txt` (otomatik oluşturulur/güncellenir)
- **Film seçimi** (seçime göre ücret hesaplama)
- **10x10 koltuk düzeni** (A–J sütun, 1–10 satır) ile rezervasyon
- **Bilet sayısı** ve **toplam ücret** hesaplama
- **Rastgele bilet numarası** üretme
- **Yiyecek & içecek menüsü** üzerinden sipariş alma
- Ödeme: **Nakit** veya **Kredi kartı** seçenekleri

## Proje Yapısı
- `main.c` : Tüm uygulama kodu
- `Rapor.docx` : Proje raporu/döküman
- `kullanicilar.txt` : Çalışma sırasında oluşan kullanıcı verisi dosyası (repo’ya eklenmesi önerilmez)

## Nasıl Çalıştırılır?

### Seçenek 1: Dev-C++
1. Dev-C++ aç → **File > Open** → `main.c`
2. **Execute > Compile & Run** (F11)

### Seçenek 2: Code::Blocks
1. Code::Blocks aç
2. İstersen yeni proje oluşturup `main.c` ekle (Console application)  
   ya da doğrudan `main.c`’yi açıp çalıştır.
3. **Build & Run**

### Seçenek 3: GCC (MinGW) ile (Windows)
Projeyi klasör içinde terminalden:
```bash
gcc main.c -o cinejaba
./cinejaba

