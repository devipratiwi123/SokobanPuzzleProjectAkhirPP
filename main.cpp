#include <iostream>
#include <fstream>
#include <string>
#include <ncurses.h>

using namespace std;

// Konstanta ukuran maksimal peta dan jumlah level
const int MAX_BARIS = 10;
const int MAX_KOLOM = 12;
const int TOTAL_LEVEL = 5;

// ==========================================
// DATA LEVEL (ARRAY 3 DIMENSI: [Level][Baris][Kolom])
// Keterangan Simbol:
// '#' = Dinding
// '@' = Pemain
// '$' = Kotak
// '.' = Target
// '*' = Kotak di atas Target
// '+' = Pemain di atas Target
// ' ' = Lantai kosong
// ==========================================
char masterLevel[TOTAL_LEVEL][MAX_BARIS][MAX_KOLOM + 1] = {
    // LEVEL 1: Pengenalan
    {
        "############",
        "#          #",
        "#  @ $ .   #",
        "#          #",
        "#          #",
        "#          #",
        "#          #",
        "#          #",
        "#          #",
        "############"
    },
    // LEVEL 2: Dua Kotak
    {
        "############",
        "#   #      #",
        "# @ $  .   #",
        "#   #  .   #",
        "#   $      #",
        "#          #",
        "#          #",
        "#          #",
        "#          #",
        "############"
    },
    // LEVEL 3: Lorong Sempit
    {
        "############",
        "#  #####   #",
        "#  #   #   #",
        "#  # $ #   #",
        "# @  $ . . #",
        "#  #   #   #",
        "#  #####   #",
        "#          #",
        "#          #",
        "############"
    },
    // LEVEL 4: Tiga Kotak
    {
        "############",
        "# .        #",
        "# .  $     #",
        "# .  $  @  #",
        "#    $     #",
        "#          #",
        "#          #",
        "#          #",
        "#          #",
        "############"
    },
    // LEVEL 5: Tantangan Akhir
    {
        "############",
        "#   #  .   #",
        "#   $  .   #",
        "# ### ###  #",
        "#  $ @ $   #",
        "#  # . #   #",
        "#  #####   #",
        "#          #",
        "#          #",
        "############"
    }
};

// Array 2D untuk papan permainan aktif & peta target
char papan[MAX_BARIS][MAX_KOLOM];
char petaTarget[MAX_BARIS][MAX_KOLOM];
int posPemainX, posPemainY;
// ==========================================
// FUNGSI-FUNGSI PERMAINAN
// ==========================================

// Memuat data dari masterLevel ke papan permainan aktif
void muatLevel(int level) {
    for (int y = 0; y < MAX_BARIS; y++) {
        for (int x = 0; x < MAX_KOLOM; x++) {
            char karakter = masterLevel[level][y][x];
            
            // Simpan lokasi target secara terpisah agar tidak hilang saat terinjak
            if (karakter == '.' || karakter == '*' || karakter == '+') {
                petaTarget[y][x] = '.';
            } else {
                petaTarget[y][x] = ' ';
            }

            // Simpan posisi awal pemain
            if (karakter == '@' || karakter == '+') {
                posPemainX = x;
                posPemainY = y;
            }

            papan[y][x] = karakter;
        }
    }
}

// Menampilkan papan dan UI ke layar terminal
void gambarPapan(int level, int langkah) {
    clear();
    printw("=== SOKOBAN CLI (LEVEL %d / %d) ===\n", level + 1, TOTAL_LEVEL);
    printw("Langkah: %d\n\n", langkah);

    for (int y = 0; y < MAX_BARIS; y++) {
        for (int x = 0; x < MAX_KOLOM; x++) {
            printw("%c ", papan[y][x]);
        }
        printw("\n");
    }

    printw("\nKontrol:\n");
    printw("[W/A/S/D] atau [Panah] : Bergerak\n");
    printw("[R] : Ulangi Level  |  [Q] : Keluar\n");
    refresh();
}

// Mengecek apakah semua target sudah terisi kotak
bool cekMenang() {
    for (int y = 0; y < MAX_BARIS; y++) {
        for (int x = 0; x < MAX_KOLOM; x++) {
            // Jika masih ada titik target yang belum menjadi '*'
            if (petaTarget[y][x] == '.' && papan[y][x] != '*') {
                return false;
            }
        }
    }
    return true;
}

// Memproses pergerakan pemain dan dorongan kotak
void gerakPemain(int dx, int dy, int &langkah) {
    int targetX = posPemainX + dx;
    int targetY = posPemainY + dy;
    char selTujuan = papan[targetY][targetX];

    // 1. Jika menabrak dinding, batalkan gerakan
    if (selTujuan == '#') {
        return;
    }

    // 2. Jika di depan pemain ada kotak ('$' atau '*')
    if (selTujuan == '$' || selTujuan == '*') {
        int kotakNextX = targetX + dx;
        int kotakNextY = targetY + dy;
        char selSetelahKotak = papan[kotakNextY][kotakNextX];

        // Kotak hanya bisa didorong jika di depannya lantai kosong atau target
        if (selSetelahKotak == ' ' || selSetelahKotak == '.') {
            // Pindahkan kotak ke posisi baru
            papan[kotakNextY][kotakNextX] = (petaTarget[kotakNextY][kotakNextX] == '.') ? '*' : '$';
        } else {
            return; // Kotak terhalang dinding atau kotak lain
        }
    }

    // 3. Kembalikan ubin lama yang ditinggalkan pemain (lantai kosong atau target)
    papan[posPemainY][posPemainX] = (petaTarget[posPemainY][posPemainX] == '.') ? '.' : ' ';

    // 4. Pindahkan pemain ke posisi baru
    posPemainX = targetX;
    posPemainY = targetY;
    papan[posPemainY][posPemainX] = (petaTarget[posPemainY][posPemainX] == '.') ? '+' : '@';
    
    langkah++;
}

// Menyimpan skor/progres ke file eksternal (memanfaatkan <fstream>)
void simpanProgres(int levelSelesai, int totalLangkah) {
    ofstream fileSimpan("skor_sokoban.txt", ios::app);
    if (fileSimpan.is_open()) {
        fileSimpan << "Level " << levelSelesai + 1 << " selesai dalam " << totalLangkah << " langkah.\n";
        fileSimpan.close();
    }
}

// ==========================================
// FUNGSI UTAMA
// ==========================================
int main() {
    // Inisialisasi ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE); // Mengaktifkan tombol panah
    curs_set(0);          // Menyembunyikan kursor

    int levelSekarang = 0;
    int langkah = 0;
    bool keluar = false;

    muatLevel(levelSekarang);

    while (!keluar && levelSekarang < TOTAL_LEVEL) {
        gambarPapan(levelSekarang, langkah);

        // Cek kondisi menang pada level saat ini
        if (cekMenang()) {
            simpanProgres(levelSekarang, langkah);
            printw("\nSELAMAT! Level %d selesai dalam %d langkah!", levelSekarang + 1, langkah);
            printw("\nTekan tombol apa saja untuk lanjut...");
            refresh();
            getch();

            levelSekarang++;
            if (levelSekarang < TOTAL_LEVEL) {
                langkah = 0;
                muatLevel(levelSekarang);
                continue;
            } else {
                break;
            }
        }

        // Baca input pengguna
        int input = getch();
        switch (input) {
            case 'w': case 'W': case KEY_UP:
                gerakPemain(0, -1, langkah);
                break;
            case 's': case 'S': case KEY_DOWN:
                gerakPemain(0, 1, langkah);
                break;
            case 'a': case 'A': case KEY_LEFT:
                gerakPemain(-1, 0, langkah);
                break;
            case 'd': case 'D': case KEY_RIGHT:
                gerakPemain(1, 0, langkah);
                break;
            case 'r': case 'R':
                langkah = 0;
                muatLevel(levelSekarang);
                break;
            case 'q': case 'Q':
                keluar = true;
                break;
        }
    }

    // Tampilan akhir jika menamatkan semua level
    if (!keluar && levelSekarang == TOTAL_LEVEL) {
        clear();
        printw("========================================\n");
        printw("  LUAR BIASA! SEMUA LEVEL TELAH TAMAT!  \n");
        printw("========================================\n");
        printw("Catatan skor tersimpan di 'skor_sokoban.txt'.\n");
        printw("Tekan tombol apa saja untuk keluar...");
        refresh();
        getch();
    }

    // Tutup mode ncurses
    endwin();
    return 0;
}
