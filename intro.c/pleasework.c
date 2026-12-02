/*
 * Terminal Tetris in C (single file, standard library + platform input).
 * Windows (MinGW/MSVC) and Linux/macOS.
 *
 * Controls: Left/Right or A/D = move | Up or W = rotate | Down or S = soft drop
 *           Space = hard drop | P = pause | R = restart | Q = quit
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>

#ifdef _WIN32
  #include <windows.h>
  #include <conio.h>
  #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
    #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
  #endif
#else
  #include <termios.h>
  #include <unistd.h>
#endif

#define W 10
#define H 20

enum { K_NONE, K_LEFT, K_RIGHT, K_DOWN, K_ROT, K_DROP, K_QUIT, K_PAUSE, K_RESTART };

/* 7 tetrominoes as 4x4 grids: I O T S Z J L */
static const char *SHAPES[7] = {
    "..X...X...X...X.",
    ".....XX..XX.....",
    "..X..XX...X.....",
    "..X..XX..X......",
    ".X...XX...X.....",
    "..X...X..XX.....",
    ".X...X...XX....."
};
static const char *COLORS[7] = {
    "\033[36m", "\033[33m", "\033[35m", "\033[32m",
    "\033[31m", "\033[34m", "\033[93m"
};

static int field[H][W];                 /* 0 = empty, else piece index + 1 */
static int cur, rot, px, py, nextp;
static int score, lines, level;
static int over, paused;
static int bag[7], bagpos = 7;
static volatile sig_atomic_t quit_flag = 0;

/* ---------------------------------------------------------- platform --- */
static int map_char(int c) {
    switch (c) {
        case 'a': case 'A': return K_LEFT;
        case 'd': case 'D': return K_RIGHT;
        case 's': case 'S': return K_DOWN;
        case 'w': case 'W': return K_ROT;
        case ' ':           return K_DROP;
        case 'q': case 'Q': return K_QUIT;
        case 'p': case 'P': return K_PAUSE;
        case 'r': case 'R': return K_RESTART;
    }
    return K_NONE;
}

static void on_exit_restore(void);

#ifdef _WIN32
static void term_init(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD m = 0;
    if (GetConsoleMode(h, &m)) SetConsoleMode(h, m | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    atexit(on_exit_restore);
}
static void on_exit_restore(void) { printf("\033[?25h\033[0m\n"); fflush(stdout); }
static void msleep(int ms) { Sleep(ms); }
static int get_key(void) {
    if (!_kbhit()) return K_NONE;
    int c = _getch();
    if (c == 0 || c == 224) {
        switch (_getch()) {
            case 72: return K_ROT;
            case 80: return K_DOWN;
            case 75: return K_LEFT;
            case 77: return K_RIGHT;
        }
        return K_NONE;
    }
    return map_char(c);
}
#else
static struct termios orig_term;
static void term_init(void) {
    tcgetattr(0, &orig_term);
    struct termios t = orig_term;
    t.c_lflag &= ~(ICANON | ECHO);
    t.c_cc[VMIN] = 0;
    t.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &t);
    atexit(on_exit_restore);
}
static void on_exit_restore(void) {
    tcsetattr(0, TCSANOW, &orig_term);
    printf("\033[?25h\033[0m\n");
    fflush(stdout);
}
static void msleep(int ms) { usleep(ms * 1000); }
static int read_byte(void) {
    unsigned char c;
    return read(0, &c, 1) == 1 ? c : -1;
}
static int get_key(void) {
    int c = read_byte();
    if (c < 0) return K_NONE;
    if (c == 27) {
        if (read_byte() == '[') {
            switch (read_byte()) {
                case 'A': return K_ROT;
                case 'B': return K_DOWN;
                case 'C': return K_RIGHT;
                case 'D': return K_LEFT;
            }
        }
        return K_NONE;
    }
    return map_char(c);
}
#endif

static void on_sigint(int s) { (void)s; quit_flag = 1; }

/* -------------------------------------------------------------- logic --- */
static int rotidx(int x, int y, int r) {
    switch (r & 3) {
        case 0:  return y * 4 + x;
        case 1:  return 12 + y - x * 4;
        case 2:  return 15 - y * 4 - x;
        default: return 3 - y + x * 4;
    }
}

static int cell_in(int p, int r, int i, int j) {
    return i >= 0 && i < 4 && j >= 0 && j < 4 && SHAPES[p][rotidx(i, j, r)] == 'X';
}

static int fits(int p, int r, int x, int y) {
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++) {
            if (!cell_in(p, r, i, j)) continue;
            int fx = x + i, fy = y + j;
            if (fx < 0 || fx >= W || fy >= H) return 0;
            if (fy >= 0 && field[fy][fx]) return 0;
        }
    return 1;
}

static int take_bag(void) {
    if (bagpos >= 7) {
        for (int i = 0; i < 7; i++) bag[i] = i;
        for (int i = 6; i > 0; i--) {
            int j = rand() % (i + 1), t = bag[i];
            bag[i] = bag[j];
            bag[j] = t;
        }
        bagpos = 0;
    }
    return bag[bagpos++];
}

static void spawn(void) {
    cur = nextp;
    nextp = take_bag();
    rot = 0;
    px = W / 2 - 2;
    py = 0;
    if (!fits(cur, rot, px, py)) over = 1;
}

static void new_game(void) {
    memset(field, 0, sizeof field);
    score = lines = 0;
    level = 1;
    over = paused = 0;
    bagpos = 7;
    nextp = take_bag();
    spawn();
}

static void lock_piece(void) {
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++)
            if (cell_in(cur, rot, i, j) && py + j >= 0)
                field[py + j][px + i] = cur + 1;

    int cleared = 0;
    for (int y = H - 1; y >= 0; y--) {
        int full = 1;
        for (int x = 0; x < W; x++)
            if (!field[y][x]) { full = 0; break; }
        if (!full) continue;
        for (int yy = y; yy > 0; yy--) memcpy(field[yy], field[yy - 1], sizeof field[yy]);
        memset(field[0], 0, sizeof field[0]);
        cleared++;
        y++; /* re-check this row */
    }
    static const int pts[5] = {0, 100, 300, 500, 800};
    score += pts[cleared] * level;
    lines += cleared;
    level = lines / 10 + 1;
    spawn();
}

static int frames_per_drop(void) {
    int f = 30 - (level - 1) * 3;
    return f < 2 ? 2 : f;
}

/* ------------------------------------------------------------- render --- */
static void side_panel(int y) {
    printf("   ");
    switch (y) {
        case 1: printf("SCORE: %d", score); break;
        case 2: printf("LINES: %d", lines); break;
        case 3: printf("LEVEL: %d", level); break;
        case 5: printf("NEXT:"); break;
        case 6: case 7: case 8: case 9: {
            int r = y - 6;
            for (int i = 0; i < 4; i++)
                if (SHAPES[nextp][r * 4 + i] == 'X') printf("%s[]\033[0m", COLORS[nextp]);
                else printf("  ");
            break;
        }
        case 11: printf("Left/Right  move"); break;
        case 12: printf("Up          rotate"); break;
        case 13: printf("Down        soft drop"); break;
        case 14: printf("Space       hard drop"); break;
        case 15: printf("P pause  R restart"); break;
        case 16: printf("Q quit"); break;
    }
}

static void render(void) {
    int gy = py;
    while (fits(cur, rot, px, gy + 1)) gy++;

    printf("\033[H  T E T R I S\033[K\n +");
    for (int x = 0; x < W; x++) printf("--");
    printf("+\033[K\n");

    for (int y = 0; y < H; y++) {
        printf(" |");
        for (int x = 0; x < W; x++) {
            if (!over && cell_in(cur, rot, x - px, y - py))
                printf("%s[]\033[0m", COLORS[cur]);
            else if (field[y][x])
                printf("%s[]\033[0m", COLORS[field[y][x] - 1]);
            else if (!over && cell_in(cur, rot, x - px, y - gy))
                printf("\033[90m::\033[0m");
            else
                printf("  ");
        }
        printf("|");
        side_panel(y);
        printf("\033[K\n");
    }

    printf(" +");
    for (int x = 0; x < W; x++) printf("--");
    printf("+\033[K\n");

    if (over)        printf("  GAME OVER  -  R: restart   Q: quit\033[K\n");
    else if (paused) printf("  PAUSED  -  press P to resume\033[K\n");
    else             printf("\033[K\n");
    fflush(stdout);
}

/* --------------------------------------------------------------- main --- */
static void rotate_piece(void) {
    static const int kicks[5] = {0, -1, 1, -2, 2};
    int nr = (rot + 1) & 3;
    for (int k = 0; k < 5; k++)
        if (fits(cur, nr, px + kicks[k], py)) {
            rot = nr;
            px += kicks[k];
            return;
        }
}

int main(void) {
    signal(SIGINT, on_sigint);
    setvbuf(stdout, NULL, _IOFBF, 1 << 16);
    srand((unsigned)time(NULL));
    term_init();
    printf("\033[2J\033[?25l");
    new_game();

    int tick = 0;
    while (!quit_flag) {
        int k;
        while ((k = get_key()) != K_NONE) {
            if (k == K_QUIT) { quit_flag = 1; break; }
            if (k == K_RESTART) { new_game(); tick = 0; continue; }
            if (k == K_PAUSE && !over) { paused = !paused; continue; }
            if (paused || over) continue;

            switch (k) {
                case K_LEFT:  if (fits(cur, rot, px - 1, py)) px--; break;
                case K_RIGHT: if (fits(cur, rot, px + 1, py)) px++; break;
                case K_DOWN:  if (fits(cur, rot, px, py + 1)) { py++; score++; } break;
                case K_ROT:   rotate_piece(); break;
                case K_DROP:
                    while (fits(cur, rot, px, py + 1)) { py++; score += 2; }
                    lock_piece();
                    tick = 0;
                    break;
            }
        }

        if (!paused && !over && ++tick >= frames_per_drop()) {
            tick = 0;
            if (fits(cur, rot, px, py + 1)) py++;
            else lock_piece();
        }

        render();
        msleep(16);
    }
    return 0;
}