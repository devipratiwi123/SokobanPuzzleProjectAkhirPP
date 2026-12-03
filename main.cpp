#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <utility>
#include <ncurses.h>

using namespace std;

const int MAX_BARIS = 10, MAX_KOLOM = 12, TOTAL_LEVEL = 5, MAX_UNDO = 200;

enum WarnaPair { PAIR_DINDING = 1, PAIR_PEMAIN, PAIR_KOTAK, PAIR_TARGET, PAIR_SUKSES, PAIR_INFO };

char masterLevel[TOTAL_LEVEL][MAX_BARIS][MAX_KOLOM + 1] = {
    { // LEVEL 1: Pengenalan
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
    { // LEVEL 2: Dua Kotak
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
    { // LEVEL 3: Lorong Sempit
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
    { // LEVEL 4: Tiga Kotak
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
    { // LEVEL 5: Tantangan Akhir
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
char papan[MAX_BARIS][MAX_KOLOM], petaTarget[MAX_BARIS][MAX_KOLOM];
int posPemainX, posPemainY, jumlahUndo = 0;

struct StatusLangkah {
    char papanSimpan[MAX_BARIS][MAX_KOLOM];
    int x, y, langkah;
} riwayatUndo[MAX_UNDO];

void aturWarna() {
    if (!has_colors()) return;
    start_color();
    use_default_colors();
    init_pair(PAIR_DINDING, COLOR_CYAN, -1);
    init_pair(PAIR_PEMAIN, COLOR_YELLOW, -1);
    init_pair(PAIR_KOTAK, COLOR_RED, -1);
    init_pair(PAIR_TARGET, COLOR_MAGENTA, -1);
    init_pair(PAIR_SUKSES, COLOR_GREEN, -1);
    init_pair(PAIR_INFO, COLOR_WHITE, -1);
}

void simpanSnapshot(int langkahSaatIni) {
    if (jumlahUndo >= MAX_UNDO) return;
    for (int i = 0; i < MAX_BARIS; i++)
        for (int j = 0; j < MAX_KOLOM; j++)
            riwayatUndo[jumlahUndo].papanSimpan[i][j] = papan[i][j];
    riwayatUndo[jumlahUndo].x = posPemainX;
    riwayatUndo[jumlahUndo].y = posPemainY;
    riwayatUndo[jumlahUndo++].langkah = langkahSaatIni;
}

bool lakukanUndo(int &langkahSaatIni) {
    if (jumlahUndo <= 0) return false;
    jumlahUndo--;
    for (int i = 0; i < MAX_BARIS; i++)
        for (int j = 0; j < MAX_KOLOM; j++)
            papan[i][j] = riwayatUndo[jumlahUndo].papanSimpan[i][j];
    posPemainX = riwayatUndo[jumlahUndo].x;
    posPemainY = riwayatUndo[jumlahUndo].y;
    langkahSaatIni = riwayatUndo[jumlahUndo].langkah;
    return true;
}

void muatLevel(int level) {
    for (int i = 0; i < MAX_BARIS; i++) {
        for (int j = 0; j < MAX_KOLOM; j++) {
            char sel = masterLevel[level][i][j];
            papan[i][j] = sel;
            petaTarget[i][j] = (sel == '.' || sel == '*' || sel == '+') ? '.' : ' ';
            if (sel == '@' || sel == '+') { posPemainY = i; posPemainX = j; }
        }
    }
    jumlahUndo = 0;
}

void gambarPapan(int level, int langkahLevel, int totalLangkah, int detik, string nama) {
    int masuk = 0, total = 0;
    bool terjebak = false;
    clear();

    for (int i = 0; i < MAX_BARIS; i++) {
        for (int j = 0; j < MAX_KOLOM; j++) {
            char sel = papan[i][j];
            if (petaTarget[i][j] == '.') { total++; if (sel == '*') masuk++; }
            if (sel == '$' && i > 0 && i < MAX_BARIS - 1 && j > 0 && j < MAX_KOLOM - 1) {
                bool v = (papan[i - 1][j] == '#' || papan[i + 1][j] == '#');
                bool h = (papan[i][j - 1] == '#' || papan[i][j + 1] == '#');
                if (v && h) terjebak = true;
            }
            int pair = (sel == '#') ? PAIR_DINDING : (sel == '@' || sel == '+') ? PAIR_PEMAIN :
                       (sel == '$') ? PAIR_KOTAK : (sel == '.') ? PAIR_TARGET :
                       (sel == '*') ? PAIR_SUKSES : PAIR_INFO;
            if (has_colors()) attron(COLOR_PAIR(pair) | A_BOLD);
            mvaddch(6 + i, 4 + (j * 2), sel);
            if (has_colors()) attroff(COLOR_PAIR(pair) | A_BOLD);
        }
    }

    if (has_colors()) attron(COLOR_PAIR(PAIR_INFO) | A_BOLD);
    mvprintw(1, 2, "=== SOKOBAN PUZZLE - ILKOM UNILA ===");
    if (has_colors()) attroff(COLOR_PAIR(PAIR_INFO) | A_BOLD);
    mvprintw(2, 2, "Pemain: %s | Level: %d/%d | Target: %d/%d | Waktu: %ds",
             nama.c_str(), level + 1, TOTAL_LEVEL, masuk, total, detik);
    mvprintw(3, 2, "Langkah Level: %d | Total Langkah: %d | Undo: %d",
             langkahLevel, totalLangkah + langkahLevel, jumlahUndo);
    mvprintw(4, 2, "Kontrol: Panah/WASD = Gerak | Z = Undo | R = Reset | Q = Keluar");
    mvprintw(17, 2, "Legenda: [@] Pemain  [$] Kotak  [.] Target  [*] Kotak Masuk Target");

    if (terjebak) {
        if (has_colors()) attron(COLOR_PAIR(PAIR_KOTAK) | A_BOLD);
        mvprintw(18, 2, "Peringatan: Kotak terjebak di pojok! Tekan [Z] Undo atau [R] Reset.");
        if (has_colors()) attroff(COLOR_PAIR(PAIR_KOTAK) | A_BOLD);
    }
    refresh();
}

bool gerakPemain(int dx, int dy, int &langkahLevel) {
    int tx = posPemainX + dx, ty = posPemainY + dy;
    if (tx < 0 || tx >= MAX_KOLOM || ty < 0 || ty >= MAX_BARIS || papan[ty][tx] == '#') return false;

    if (papan[ty][tx] == '$' || papan[ty][tx] == '*') {
        int bx = tx + dx, by = ty + dy;
        if (bx < 0 || bx >= MAX_KOLOM || by < 0 || by >= MAX_BARIS) return false;
        if (papan[by][bx] != ' ' && papan[by][bx] != '.') return false;
        simpanSnapshot(langkahLevel);
        papan[by][bx] = (petaTarget[by][bx] == '.') ? '*' : '$';
    } else {
        simpanSnapshot(langkahLevel);
    }

    papan[posPemainY][posPemainX] = petaTarget[posPemainY][posPemainX];
    posPemainX = tx; posPemainY = ty;
    papan[ty][tx] = (petaTarget[ty][tx] == '.') ? '+' : '@';
    return true;
}

bool cekMenang() {
    for (int i = 0; i < MAX_BARIS; i++)
        for (int j = 0; j < MAX_KOLOM; j++)
            if (papan[i][j] == '$') return false;
    return true;
}

int main() {
    string nama;
    cout << "Masukkan nama pemain: ";
    getline(cin, nama);
    if (nama.empty()) nama = "Pemain";

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    aturWarna();

    int levelSekarang = 0;
    int totalLangkah = 0;
    time_t waktuMulai = time(0);
    bool keluar = false;

    while (levelSekarang < TOTAL_LEVEL && !keluar) {
        muatLevel(levelSekarang);
        int langkahLevel = 0;

        while (true) {
            int detik = difftime(time(0), waktuMulai);
            gambarPapan(levelSekarang, langkahLevel, totalLangkah, detik, nama);

            if (cekMenang()) {
                totalLangkah += langkahLevel;
                if (has_colors()) attron(COLOR_PAIR(PAIR_SUKSES) | A_BOLD);
                mvprintw(19, 2, "Level %d Selesai! Tekan tombol apa saja untuk lanjut...", levelSekarang + 1);
                if (has_colors()) attroff(COLOR_PAIR(PAIR_SUKSES) | A_BOLD);
                refresh();
                getch();
                levelSekarang++;
                break;
            }

            int ch = getch();
            bool bergerak = false;

            if (ch == KEY_UP || ch == 'w' || ch == 'W') bergerak = gerakPemain(0, -1, langkahLevel);
            else if (ch == KEY_DOWN || ch == 's' || ch == 'S') bergerak = gerakPemain(0, 1, langkahLevel);
            else if (ch == KEY_LEFT || ch == 'a' || ch == 'A') bergerak = gerakPemain(-1, 0, langkahLevel);
            else if (ch == KEY_RIGHT || ch == 'd' || ch == 'D') bergerak = gerakPemain(1, 0, langkahLevel);
            else if (ch == 'z' || ch == 'Z') lakukanUndo(langkahLevel);
            else if (ch == 'r' || ch == 'R') {
                muatLevel(levelSekarang);
                langkahLevel = 0;
            }
            else if (ch == 'q' || ch == 'Q') {
                keluar = true;
                break;
            }

            if (bergerak) langkahLevel++;
        }
    }

    int totalDetik = difftime(time(0), waktuMulai);
    endwin();

    if (!keluar) {
        cout << "\nSelamat " << nama << "! Semua level selesai!\n";
        cout << "Total Langkah: " << totalLangkah << " | Total Waktu: " << totalDetik << " detik\n";

        ofstream fileSkor("highscore.txt", ios::app);
        if (fileSkor.is_open()) {
            fileSkor << nama << " - Langkah: " << totalLangkah << " - Waktu: " << totalDetik << "s\n";
            fileSkor.close();
        }
    } else {
        cout << "\nPermainan dihentikan.\n";
    }

    return 0;
}
