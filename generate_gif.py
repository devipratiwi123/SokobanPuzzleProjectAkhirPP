
from PIL import Image, ImageDraw, ImageFont
import os

# ==========================================
# SOKOBAN PUZZLE - AUTOMATIC GIF GENERATOR
# ==========================================

WIDTH = 900
HEIGHT = 600
CELL = 44

# Warna mengikuti game C++ asli
BG = (10, 13, 20)
CYAN = (0, 200, 255)
YELLOW = (255, 230, 0)
RED = (255, 65, 65)
MAGENTA = (255, 70, 220)
GREEN = (40, 255, 120)
WHITE = (235, 240, 245)
GRAY = (65, 80, 100)

# Level 1 dari main.cpp
level = [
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
]

# Posisi awal
player = [3, 2]
box = [5, 2]
target = [7, 2]

# Font
try:
    font = ImageFont.truetype(
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 19
    )
    bigfont = ImageFont.truetype(
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf", 27
    )
    smallfont = ImageFont.truetype(
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 14
    )
except OSError:
    font = ImageFont.load_default()
    bigfont = font
    smallfont = font

# Posisi papan
BOARD_X = (WIDTH - 12 * CELL) // 2
BOARD_Y = 115


def draw_center(draw, y, text, used_font, color):
    bbox = draw.textbbox((0, 0), text, font=used_font)
    text_width = bbox[2] - bbox[0]
    draw.text(
        ((WIDTH - text_width) // 2, y),
        text,
        font=used_font,
        fill=color
    )


def make_frame(px, py, bx, by, step, status):

    img = Image.new("RGB", (WIDTH, HEIGHT), BG)
    draw = ImageDraw.Draw(img)

    # Header
    draw_center(
        draw, 22,
        "SOKOBAN PUZZLE",
        bigfont, CYAN
    )

    draw_center(
        draw, 62,
        "ILKOM UNILA | C++ TERMINAL GAME",
        smallfont, WHITE
    )

    draw.line(
        (40, 95, WIDTH - 40, 95),
        fill=CYAN, width=1
    )

    # Informasi
    draw.text(
        (55, 540),
        "LEVEL: 1/5",
        font=smallfont,
        fill=CYAN
    )

    draw.text(
        (330, 540),
        f"LANGKAH: {step}",
        font=smallfont,
        fill=YELLOW
    )

    draw.text(
        (600, 540),
        "UNDO: Z | RESET: R",
        font=smallfont,
        fill=WHITE
    )

    # Papan permainan
    for y in range(10):
        for x in range(12):

            cell_value = level[y][x]

            x1 = BOARD_X + x * CELL
            y1 = BOARD_Y + y * CELL
            x2 = x1 + CELL - 3
            y2 = y1 + CELL - 3

            if cell_value == "#":

                draw.rounded_rectangle(
                    (x1, y1, x2, y2),
                    radius=5,
                    fill=(12, 38, 58),
                    outline=CYAN,
                    width=2
                )

            else:

                draw.rectangle(
                    (x1, y1, x2, y2),
                    fill=(17, 23, 34),
                    outline=(35, 48, 65),
                    width=1
                )

            # Target
            if [x, y] == target:

                draw.text(
                    (x1 + 10, y1 + 5),
                    ".",
                    font=bigfont,
                    fill=MAGENTA
                )

            # Kotak
            if [x, y] == [round(bx), round(by)]:

                box_color = GREEN if [x, y] == target else RED

                draw.rounded_rectangle(
                    (x1 + 5, y1 + 5, x2 - 5, y2 - 5),
                    radius=6,
                    fill=(65, 20, 25),
                    outline=box_color,
                    width=2
                )

                draw_center_box = "$"

                bbox = draw.textbbox(
                    (0, 0), draw_center_box, font=bigfont
                )

                tw = bbox[2] - bbox[0]
                th = bbox[3] - bbox[1]

                draw.text(
                    (x1 + (CELL - tw) // 2 - 1,
                     y1 + (CELL - th) // 2 - 5),
                    draw_center_box,
                    font=bigfont,
                    fill=box_color
                )

            # Pemain
            if [x, y] == [round(px), round(py)]:

                draw.ellipse(
                    (x1 + 6, y1 + 5, x2 - 6, y2 - 5),
                    fill=(65, 55, 10),
                    outline=YELLOW,
                    width=2
                )

                draw_center_player = "@"

                bbox = draw.textbbox(
                    (0, 0), draw_center_player, font=bigfont
                )

                tw = bbox[2] - bbox[0]
                th = bbox[3] - bbox[1]

                draw.text(
                    (x1 + (CELL - tw) // 2,
                     y1 + (CELL - th) // 2 - 5),
                    draw_center_player,
                    font=bigfont,
                    fill=YELLOW
                )

    # Status
    draw_center(
        draw, 570,
        status,
        smallfont,
        GREEN if "BERHASIL" in status else CYAN
    )

    return img


# ==========================================
# ANIMASI GERAKAN PEMAIN
# ==========================================

frames = []

def add_frame(px, py, bx, by, step, status, repeat=3):

    frame = make_frame(
        px, py, bx, by, step, status
    )

    for _ in range(repeat):
        frames.append(frame.copy())


def move_right(step, pushing=False):

    global player, box

    old_px, old_py = player
    old_bx, old_by = box

    new_px = old_px + 1
    new_bx = old_bx + 1 if pushing else old_bx

    # Animasi pergerakan halus
    for i in range(1, 7):

        t = i / 6

        px = old_px + (new_px - old_px) * t
        bx = old_bx + (new_bx - old_bx) * t

        status = (
            "KOTAK DIDORONG!"
            if pushing else "PEMAIN BERGERAK..."
        )

        frames.append(
            make_frame(
                px, old_py,
                bx, old_by,
                step, status
            )
        )

    player[0] = new_px

    if pushing:
        box[0] = new_bx


# Frame pembuka
add_frame(
    player[0], player[1],
    box[0], box[1],
    0, "PERMAINAN DIMULAI", 8
)

# Gerakan 1: pemain maju
move_right(1)

# Gerakan 2: pemain mendorong kotak
move_right(2, pushing=True)

# Gerakan 3: kotak masuk target
move_right(3, pushing=True)

# Frame kemenangan
add_frame(
    player[0], player[1],
    box[0], box[1],
    3, "BERHASIL! TARGET TERCAPAI!", 15
)

# ==========================================
# SIMPAN GIF
# ==========================================

os.makedirs("assets", exist_ok=True)

output = "assets/sokoban-demo.gif"

frames[0].save(
    output,
    save_all=True,
    append_images=frames[1:],
    duration=120,
    loop=0,
    optimize=False
)

print("\n================================")
print(" SOKOBAN GIF BERHASIL DIBUAT!")
print("================================")
print("Lokasi:", output)
print("Jumlah frame:", len(frames))
print("================================")

