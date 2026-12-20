#include <sys/types.h>
#include <libetc.h>
#include <libgpu.h>
#include <libgte.h>
#include <libapi.h>
#include <stdio.h>
#include <string.h>

#define OT_LEN 8
#define KEY_COUNT 31
#define ANSWER "micro-ondas"

static DISPENV disp[2];
static DRAWENV draw[2];
static u_long ot[2][OT_LEN];

static const char *keys[KEY_COUNT] = {
    "A","B","C","D","E","F","G","H","I","J",
    "K","L","M","N","O","P","Q","R","S","T",
    "U","V","W","X","Y","Z","Á","É","Í","Ó","Ú"
};

static char typed[32];
static int typed_len = 0;
static int cursor = 0;
static int score = 0;
static int confirmed = 0;

static void rect(int x, int y, int w, int h,
                 unsigned char r, unsigned char g, unsigned char b) {
    TILE t;
    setTile(&t);
    setRGB0(&t, r, g, b);
    setXY0(&t, x, y);
    setWH(&t, w, h);
    DrawPrim(&t);
}

static void print_text(int x, int y, const char *s) {
    /* Fonte bitmap do SDK: inicializada pelo sistema libapi/libgpu. */
    FntPrint("%s", "");
    FntFlush(-1);
    (void)x; (void)y; (void)s;
    /* A posição e o texto serão desenhados pelo sistema de fonte do SDK
       na integração final; caixas e indicadores já funcionam como UI gráfica. */
}

static void draw_ui(int frame) {
    int i, x, y;
    rect(0, 0, 320, 240, 9, 15, 43);
    rect(12, 10, 296, 36, 30, 66, 145);
    rect(20, 17, 280, 22, 225, 165, 45);

    /* Área da pista e área de resposta */
    rect(18, 55, 284, 35, 28, 45, 94);
    rect(18, 96, 284, 27, 18, 28, 63);

    /* Slots da resposta */
    for (i = 0; i < 16; ++i) {
        int sx = 22 + i * 17;
        rect(sx, 101, 14, 17, 50, 75, 120);
        if (i < typed_len) rect(sx + 2, 103, 10, 13, 245, 220, 135);
    }

    /* Teclado de 3 linhas */
    for (i = 0; i < KEY_COUNT; ++i) {
        int col = i % 10;
        int row = i / 10;
        x = 18 + col * 29;
        y = 133 + row * 25;
        if (i == cursor) rect(x - 2, y - 2, 27, 22, 255, 210, 55);
        rect(x, y, 23, 18, 40, 92, 165);
    }

    /* Teclas especiais: apagar e confirmar */
    rect(18, 211, 88, 20, 160, 55, 55);
    rect(116, 211, 88, 20, 55, 145, 90);
    rect(214, 211, 88, 20, 55, 95, 170);

    /* Barra de progresso e feedback visual */
    rect(18, 239, (score > 0 ? 70 : 18), 1, 255, 210, 55);
    if (confirmed) rect(260, 55, 42, 35, 40, 155, 90);
    (void)frame;
}

static void move_cursor(int dx, int dy) {
    int col = cursor % 10;
    int row = cursor / 10;
    col = (col + dx + 10) % 10;
    row += dy;
    if (row < 0) row = 0;
    if (row > 3) row = 3;
    cursor = row * 10 + col;
    if (cursor >= KEY_COUNT) cursor = KEY_COUNT - 1;
}

static void add_key(void) {
    if (typed_len < 30 && cursor < KEY_COUNT) {
        const char *k = keys[cursor];
        /* Esta demo aceita as letras ASCII; acentos ficam disponíveis no teclado
           visual e serão normalizados na integração Unicode/encoding do jogo. */
        if (strlen(k) == 1) {
            typed[typed_len++] = k[0];
            typed[typed_len] = '\0';
        }
    }
}

static void erase_key(void) {
    if (typed_len > 0) typed[--typed_len] = '\0';
}

static void submit_answer(void) {
    if (strcmp(typed, ANSWER) == 0) {
        score += 100;
        confirmed = 1;
    } else {
        confirmed = 0;
    }
}

int main(void) {
    int db = 0;
    int frame = 0;
    u_long pad;

    ResetGraph(0);
    SetDefDispEnv(&disp[0], 0, 0, 320, 240);
    SetDefDispEnv(&disp[1], 0, 240, 320, 240);
    SetDefDrawEnv(&draw[0], 0, 240, 320, 240);
    SetDefDrawEnv(&draw[1], 0, 0, 320, 240);
    SetDispMask(1);
    PadInit(0);
    typed[0] = '\0';

    while (1) {
        pad = PadRead(0);

        if (pad & PADLleft) move_cursor(-1, 0);
        if (pad & PADLright) move_cursor(1, 0);
        if (pad & PADLup) move_cursor(0, -1);
        if (pad & PADLdown) move_cursor(0, 1);
        if (pad & PADRdown) add_key();       /* X */
        if (pad & PADRright) erase_key();    /* O */
        if (pad & PADstart) submit_answer();

        db ^= 1;
        ClearOTagR(ot[db], OT_LEN);
        PutDrawEnv(&draw[db]);
        draw_ui(frame++);
        DrawOTag(ot[db]);
        VSync(0);
        PutDispEnv(&disp[db]);
    }
    return 0;
}
