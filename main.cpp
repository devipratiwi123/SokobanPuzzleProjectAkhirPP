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
