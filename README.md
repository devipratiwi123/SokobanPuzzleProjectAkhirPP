# 📦 Sokoban Puzzle (C++ Terminal Game)

> *Game teka-teki klasik *Sokoban* berbasis terminal yang dibuat menggunakan bahasa pemrograman *C++* dan library *NCurses*. Pemain bertugas mendorong kotak menuju > seluruh titik tujuan di dalam gudang. Setiap level memiliki susunan rintangan yang berbeda dan tingkat tantangan yang semakin meningkat.*

---

## 🎯 Latar Belakang

Proyek ini dibuat sebagai pemenuhan Tugas Akhir (Final Project) mata kuliah Pemrograman Dasar. Konsep Sokoban dipilih karena dapat digunakan untuk menerapkan berbagai materi dasar pemrograman C++, seperti pengelolaan array dua dimensi, penggunaan fungsi, struktur data, pengolahan file, serta interaksi pengguna melalui terminal.

Melalui permainan ini, pemain dilatih untuk menyusun strategi sebelum bergerak. Kotak hanya dapat didorong dan tidak dapat ditarik kembali, sehingga setiap langkah perlu dipertimbangkan agar kotak tidak terjebak di posisi yang membuat level sulit atau tidak dapat diselesaikan.

---

## 🚀 Fitur Permainan

* **Beragam Tingkat Kesulitan:** Tersedia beberapa pilihan level dengan tata letak rintangan yang semakin menantang.
* **Sistem Dorong Kotak & Validasi:** Pemain hanya dapat mendorong satu kotak pada satu waktu dan tidak bisa menariknya kembali.
* **Penghitung Langkah & Reset Cepat:** Mencatat efisiensi gerakan pemain serta tombol pintas untuk mengulang level jika kotak terjebak di sudut.
* **Penyimpanan Skor Terbaik:** Otomatis mencatat rekor jumlah langkah paling sedikit ke dalam file eksternal.
* **Efek Suara & Musik Latar:** Dukungan audio berformat `.wav` untuk menambah suasana bermain.

---

## ⚙️ Prasyarat & Cara Kompilasi

### Kebutuhan Sistem
* Sistem Operasi **Windows** (mendukung Windows API untuk audio)
* Compiler **MinGW (g++)**
* Library **Ncurses** yang sudah terpasang di lingkungan MSYS2 / MinGW

### Langkah Menjalankan

1. **Buka terminal** dan arahkan ke folder utama proyek ini.
2. **Kompilasi kode sumber** dengan menjalankan perintah berikut:
   ```bash
   g++ main.cpp game.cpp map.cpp player.cpp -lncurses -lwinmm -o sokoban
   ```
3. **Jalankan game** yang sudah dikompilasi:
   ```bash
   ./sokoban
   ```

---

## 🎮 Panduan Kontrol Singkat

* **W / A / S / D** atau **Tombol Panah**: Menggerakkan karakter
* **R**: Mengulang (*restart*) level saat ini
* **Q**: Keluar dari permainan
* **Enter**: Memilih opsi pada menu

---

## 👥 Tim Pengembang

**Universitas Lampung**
* Muhammad Abizar Saputra (`2617051043`)
* Devi Pratiwi (`2617051016`)
* Dechasshyfa Adhrisma (`2617051029`)
