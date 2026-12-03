# 📦 Sokoban Puzzle (C++ Terminal Game)

> *Game teka-teki klasik *Sokoban* berbasis terminal yang dibuat menggunakan bahasa pemrograman *C++* dan library *NCurses*. Pemain bertugas mendorong kotak menuju > seluruh titik tujuan di dalam gudang. Setiap level memiliki susunan rintangan yang berbeda dan tingkat tantangan yang semakin meningkat.*

---

## 📋 Daftar Isi
1. [Latar Belakang](#-latar-belakang)
2. [Konsep Pemrograman yang Digunakan](#-konsep-pemrograman-yang-digunakan)
3. [Fitur Permainan](#-fitur-permainan)
4. [Kontrol Keyboard](#-kontrol-keyboard)
5. [Prasyarat & Kompilasi](#-prasyarat--kompilasi)
6. [Struktur File](#-struktur-file)
7. [Tujuan Permainan](#-tujuan-permainan)
8. [Tim Pengembang](#-tim-pengembang)

---

## 🎯 Latar Belakang

Proyek ini dibuat sebagai pemenuhan Tugas Akhir (Final Project) mata kuliah Pemrograman Dasar. Konsep Sokoban dipilih karena dapat digunakan untuk menerapkan berbagai materi dasar pemrograman C++, seperti pengelolaan array dua dimensi, penggunaan fungsi, struktur data, pengolahan file, serta interaksi pengguna melalui terminal.

Melalui permainan ini, pemain dilatih untuk menyusun strategi sebelum bergerak. Kotak hanya dapat didorong dan tidak dapat ditarik kembali, sehingga setiap langkah perlu dipertimbangkan agar kotak tidak terjebak di posisi yang membuat level sulit atau tidak dapat diselesaikan.

---

## 🧠 Konsep Pemrograman yang Digunakan

1. **Array 2 Dimensi (Grid):** Digunakan untuk menyimpan dan mengelola peta permainan, posisi pemain, dinding, kotak, dan titik tujuan.
2. **Fungsi:** Program dibagi menjadi beberapa fungsi seperti muatLevel(), gambarPapan(), gerakPemain(), cekMenang(), dan lakukanUndo() agar alur program lebih terstruktur.
3. **Struct:** Struktur StatusLangkah digunakan untuk menyimpan kondisi papan, posisi pemain, dan jumlah langkah sebagai data riwayat untuk fitur Undo.
4. **File Handling:** Digunakan untuk menyimpan hasil permainan ke dalam file highscore.txt.
5. **Library NCurses:** Digunakan untuk menampilkan papan permainan berwarna, membaca input keyboard, dan memperbarui tampilan terminal secara interaktif.
6. **Pengelolaan Waktu:** Library ctime digunakan untuk menghitung durasi permainan.
   
---

## 🚀 Fitur Permainan

- **5 Level Permainan:** Tersedia lima level dengan tata letak dan tantangan yang berbeda.
- **Kontrol Interaktif:** Pemain dapat bergerak menggunakan tombol panah atau tombol WASD.
- **Sistem Dorong Kotak:** Kotak hanya dapat didorong satu per satu dan tidak dapat ditarik.
- **Validasi Gerakan:** Pemain dan kotak tidak dapat melewati dinding atau menumpuk dengan kotak lain.
- **Undo:** Mengembalikan permainan ke kondisi sebelum gerakan terakhir.
- **Reset Level:** Mengulang level yang sedang dimainkan dari kondisi awal.
- **Penghitung Langkah:** Menampilkan jumlah langkah pada level aktif dan total langkah permainan.
- **Penghitung Waktu:** Menampilkan durasi permainan dalam detik.
- **Peringatan Kotak Terjebak:** Memberikan peringatan ketika kotak terdeteksi terjebak di sudut.
- **Penyimpanan Skor:** Menyimpan nama pemain, total langkah, dan waktu penyelesaian ke file highscore.txt.

---

## ⌨️ Kontrol Keyboard

| Tombol  | Fungsi                              |
|-------- |-------------------------------------|
| ↑ ↓ ← → | Menggerakkan pemain                 |
| W A S D | Alternatif menggerakkan pemain      |
| Z       | Undo / membatalkan gerakan terakhir |
| R       | Reset level                         |
| Q       | Keluar dari permainan               |

---

## ⚙️ Prasyarat & Kompilasi

### 🛠 Kebutuhan Sistem
- Bahasa Pemrograman: **C++**
- Library: **NCurses**
- Compiler: **g++**
- Penyimpanan Skor: **File teks (highscore.txt)**

### 🛠 Langkah Menjalankan

**Buka terminal** dan arahkan ke folder utama proyek ini, lalu jalankan:
   
```bash
g++ main.cpp -o sokoban -lncurses && ./sokoban
```

**Jalankan game** yang sudah dikompilasi:

```bash
./sokoban
```

---

## 📁 Struktur File

text
SokobanPuzzleProject/
├── main.cpp       # Source code utama permainan
├── README.md      # Dokumentasi proyek
└── highscore.txt  # File hasil permainan

---

## 🏁 Tujuan Permainan

Selesaikan seluruh lima level dengan mendorong setiap kotak ke titik tujuan yang tersedia. Permainan dinyatakan selesai ketika semua kotak telah menempati titik tujuan.

---

## 👥 Tim Pengembang

**Universitas Lampung**

| Nama                     | NPM        |
| -----------------------  | ---------- |
| Muhammad Abizar Saputra  | 2617051043 |
| Devi Pratiwi             | 2617051016 |
| Dechasshyfa Adhrisma     | 2617051029 |

Dibuat oleh kami dengan sepenuh ❤ **C++**

---

## 🎮 Footage Game


<h2>🎮 Gameplay Preview</h2>

<p align="center">
  <img
    width="800"
    alt="Sokoban Puzzle Gameplay"
    src="assets/sokoban-demo.gif"
  />
</p>

