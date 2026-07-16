# Simulasi Termodinamika & Turbulensi Partikel Roket (OpenMP)

Repositori ini berisi implementasi *Particle System* 2D yang mensimulasikan semburan api dan turbulensi pada mesin roket menggunakan C++ dan SFML. Proyek ini menggunakan **OpenMP** untuk memproses ribuan partikel secara paralel secara *real-time*.

## Identitas Praktikan
* **Nama:** JOSEPH SAMUEL
* **NIM:** 622025601

* **Mata Kuliah:** Praktikum Pemrosesan Paralel (CE 602)

---

## Setup Development Environment
Proyek ini dikembangkan menggunakan **Visual Studio 2022** di lingkungan Windows. Berikut adalah langkah-langkah kompilasi dan pemasangan dependensinya:

### 1. Prasyarat
* Visual Studio 2022 dengan *workload* **Desktop development with C++**.
* Arsitektur target disetel ke **x86**.

### 2. Pemasangan Dependensi (SFML)
Library grafis SFML dipasang secara otomatis menggunakan NuGet Package Manager bawaan Visual Studio:
1. Buka `Solution Explorer`, klik kanan pada nama proyek, lalu pilih `Manage NuGet Packages...`.
2. Pada tab `Browse`, cari **`sfml-cpp`**.
3. Instal paket tersebut (paket ini merupakan integrasi *all-in-one* untuk modul *Graphics*, *Window*, dan *System*).

### 3. Mengaktifkan OpenMP
Agar implementasi paralel berfungsi, *flag* OpenMP harus diaktifkan:
1. Klik kanan pada proyek di `Solution Explorer` -> `Properties`.
2. Navigasi ke `C/C++` -> `Language`.
3. Ubah opsi **Open MP Support** menjadi **Yes (/openmp)**.
4. Klik `Apply` dan `OK`.

### 4. Kompilasi
Tekan tombol `Local Windows Debugger` (atau `F5`) pada Visual Studio untuk mem-build dan menjalankan program. *Prebuilt binary* (.exe) dapat ditemukan di dalam folder `/Debug` atau `/Release` pada repositori ini.

---

## Penjelasan Cara Kerja Program
Program ini menggunakan pendekatan *Particle System* untuk memanipulasi 15.000 titik (`sf::Points`) dalam setiap *frame*. 
1. **Inisialisasi:** Program membuat array berisi 15.000 partikel. Setiap partikel memiliki atribut koordinat ($x, y$), kecepatan ($v_x, v_y$), dan sisa waktu hidup (*lifetime*).
2. **Kondisi Menunggu (Idle):** Saat program dijalankan, simulasi belum dimulai. Program hanya merender teks instruksi dan memantau *event* klik *mouse*.
3. **Simulasi Aktif:** Ketika pengguna mengklik kiri *mouse*:
   * Efek *shake* (getaran) ditambahkan pada koordinat objek gambar roket.
   * Setiap partikel diperbarui posisinya berdasarkan vektor kecepatan dikali *Delta Time* ($dt$) agar pergerakannya mulus tanpa terikat *frame rate*.
   * Warna partikel diubah secara dinamis (Putih -> Kuning -> Merah -> Pudar) berdasarkan persentase sisa *lifetime*-nya.
4. **Daur Ulang (Respawn):** Jika *lifetime* partikel $\le 0$, partikel tersebut tidak dihapus dari memori, melainkan di-reset kembali ke titik koordinat mesin roket dengan arah dan kecepatan yang diacak.

---

| Metrik Pengujian | Tanpa OpenMP (Sekuensial) | Dengan OpenMP (Paralel) |
| :--- | :--- | :--- |
| **Beban CPU** | 1 Thread Inti | Multi-Thread |
| **Rata-Rata FPS** | 250 FPS | 500 FPS |
| **Peningkatan Performa** | *Baseline* (Acuan Dasar) | **Meningkat 2x Lipat (100%)** |
| **Kondisi Visual** | Mulus, namun kalkulasi fisika lebih berat | Sangat mulus, ringan, dan responsif |

## Flowchart Program
Berikut adalah alur logika utama dari simulasi roket ini:

```mermaid
graph TD
    A[Mulai Program] --> B[Inisialisasi Window SFML & 15.000 Partikel]
    B --> C[Hitung Delta Time dt]
    C --> D{Cek Input User}
    D -- Klik Tutup Window --> E[Akhiri Program]
    D -- Klik Kiri Mouse --> F[Set isIgnited = true]
    D -- Tidak Ada Klik --> G{isIgnited == true?}
    
    F --> G
    
    G -- Tidak --> H[Render Teks Bantuan & Roket Statis]
    G -- Ya --> I[Hitung Posisi & Warna 15.000 Partikel Paralel OpenMP]
    I --> J[Terapkan Efek Getaran Roket]
    J --> K[Render Roket & Semua Partikel ke Layar]
    H --> L[Tampilkan Frame ke Layar]
    K --> L
    L --> C

```
Penjelasan Implementasi Paralel
Implementasi paralel diterapkan pada pemrosesan utama logika particle system, yaitu saat memperbarui status (umur, posisi, dan warna) dari 15.000 partikel di setiap frame.Saya menggunakan directive OpenMP: #pragma omp parallel for sebelum looping pembaruan partikel.
Alasan:Setiap iterasi yang memproses Partikel i sepenuhnya independen dan tidak membutuhkan data dari Partikel j. Partikel tidak saling bertabrakan atau berinteraksi satu sama lain. Karena tidak ada saling ketergantungan data (data dependency), pembagian beban kerja (workload) ke berbagai thread CPU dapat dilakukan secara maksimal tanpa risiko race condition. Ini secara signifikan mempercepat perhitungan fisika dan warna dibandingkan eksekusi sekuensial.
## doc paralel
<img width="418" height="329" alt="image" src="https://github.com/user-attachments/assets/bb58bf61-8376-4d9f-b241-5622c5d04e88" />


## doc sekuensial
<img width="414" height="335" alt="image" src="https://github.com/user-attachments/assets/e3ff0d3b-84ce-486d-bbec-7a03254d701c" />

