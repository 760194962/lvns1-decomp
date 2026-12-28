#include "match.h"

// SYMBOL 0x41BB08 g_pal_shown
// SYMBOL 0x41BDC4 g_skip
// SYMBOL 0x4188C2 g_fade_steps
// SYMBOL 0x4188C0 g_bpp
// SYMBOL 0x40A5A0 pal_apply
// SYMBOL 0x40A1E0 pal_mix
// SYMBOL 0x40BD60 tick_now
// SYMBOL 0x40BD70 wait_since
// SYMBOL 0x40BEB0 present_all
// SYMBOL 0x41BC20 g_pal_now
// SYMBOL 0x418974 g_hpal

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal      g_pal_now[32];
extern HPALETTE g_hpal;
extern BYTE g_pal_shown;
extern WORD g_fade_steps, g_bpp;

void  pal_apply(void);
void  pal_mix(short a, short b);
void  present_all(int now);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  pal_black(void);

extern int ctx_pal_fade_in_0;
// FUNCTION 0x40A3D0
void pal_fade_in(short n)
{
    short i;
    DWORD t;

    if (g_pal_shown == 1)
        return;
    if (g_skip) {
        pal_apply();
        g_pal_shown = 1;
        return;
    }
    for (i = 0; i <= g_fade_steps; i++) {
        t = tick_now();
        pal_mix(i, 0);
        wait_since(t, n);
    }
    g_pal_shown = 1;
}

// FUNCTION 0x40A440
void pal_fade_out(short n)
{
    short i;
    DWORD t;

    if (g_pal_shown == 0)
        return;
    if (g_skip) {
        pal_black();
        g_pal_shown = 0;
        return;
    }
    for (i = g_fade_steps; i >= 0; i--) {
        t = tick_now();
        pal_mix(i, 0);
        wait_since(t, n);
    }
    g_pal_shown = 0;
}

// FUNCTION 0x40A4B0
void pal_white_in(short n)
{
    short i;
    DWORD t;

    if (g_pal_shown == 1)
        return;
    if (g_skip) {
        pal_apply();
        g_pal_shown = 1;
        return;
    }
    for (i = g_fade_steps; i >= 0; i--) {
        t = tick_now();
        pal_mix(g_fade_steps, i);
        wait_since(t, n);
    }
    g_pal_shown = 1;
}

extern int ctx_pal_white_out_0,ctx_pal_white_out_1;
// FUNCTION 0x40A520
void pal_white_out(short n)
{
    short i;
    DWORD t;

    if (g_pal_shown == 2)
        return;
    if (g_skip) {
        pal_mix(0, g_fade_steps);
        g_pal_shown = 2;
        return;
    }
    for (i = 0; g_fade_steps >= i; i++) {
        t = tick_now();
        pal_mix(g_fade_steps, i);
        wait_since(t, n);
    }
    g_pal_shown = 2;
}

// FUNCTION 0x40A5F0
void pal_black(void)
{
    short i;

    for (i = 0; i < 16; i++)
        g_pal_now[i].r = g_pal_now[i].g = g_pal_now[i].b = 0;
    AnimatePalette(g_hpal, 0, 16, (PALETTEENTRY *)g_pal_now);
    if (g_bpp > 8)
        present_all(0);
    g_pal_shown = 0;
}
