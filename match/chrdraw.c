/* Draws a character into the back buffer and moves it to the front of the kept pictures */
#include "match.h"
#include "state.h"

// SYMBOL 0x418980 g_state
// SYMBOL 0x418920 g_chr_image
// SYMBOL 0x41BCA0 g_pal_target
// SYMBOL 0x41BAA0 g_pal_chr
// SYMBOL 0x414064 g_chr_x
// SYMBOL 0x41BDA4 g_back_buffer

typedef struct { BYTE r, g, b, f; } Pal;

extern HGLOBAL g_chr_image[8];
extern Pal     g_pal_target[16], g_pal_chr[4];
extern WORD    g_chr_x[];

int lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);

extern int ctx_chr_draw_0;
// FUNCTION 0x409A80
short chr_draw(BYTE pos, BYTE no)
{
    short   i, j;
    short   r;
    HGLOBAL h;

    if (no == 0x99)
        return 1;
    r = 0;
    for (i = 0; i < g_state.chr_count; i++) {
        if (g_state.chr_list[i] == no) {
            lfg_draw(g_back_buffer, g_chr_image[i], g_chr_x[pos], 0);
            for (j = 0; j < 4; j++) {
                g_pal_target[j].r = g_pal_chr[j].r;
                g_pal_target[j].g = g_pal_chr[j].g;
                g_pal_target[j].b = g_pal_chr[j].b;
            }
            g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
            (&g_state.chr_r)[pos] = no;
            h = g_chr_image[i];
            for (; i > 0; i--) {
                g_chr_image[i] = g_chr_image[i - 1];
                g_state.chr_list[i] = g_state.chr_list[i - 1];
            }
            g_state.chr_list[0] = no;
            g_chr_image[0] = h;
            r = 1;
            break;
        }
    }
    return r;
}
