#include "match.h"

// SYMBOL 0x40BEB0 present_all
// SYMBOL 0x406BF0 trans_a
// SYMBOL 0x406E60 trans_b
// SYMBOL 0x41BCA0 g_pal_target
// SYMBOL 0x41BC20 g_pal_now
// SYMBOL 0x4188E0 g_pal_saved
// SYMBOL 0x418974 g_hpal
// SYMBOL 0x4188C0 g_bpp
// SYMBOL 0x41BB08 g_pal_shown

typedef struct { BYTE r, g, b, f; } Pal;

extern Pal      g_pal_target[32], g_pal_now[32], g_pal_saved[32];
extern HPALETTE g_hpal;
extern WORD     g_bpp;
extern BYTE     g_pal_shown;

void present_all(int now);
void trans_a(void);
void trans_b(void);

// FUNCTION 0x40B730
void pal_copy(Pal *d, Pal *s)
{
    int i;

    for (i = 0; i < 16; i++) {
        d[i].r = s[i].r;
        d[i].g = s[i].g;
        d[i].b = s[i].b;
        d[i].f = s[i].f = 1;
    }
}

// FUNCTION 0x40A5A0
void pal_apply(void)
{
    pal_copy(g_pal_now, g_pal_target);
    AnimatePalette(g_hpal, 0, 16, (PALETTEENTRY *)g_pal_now);
    if (g_bpp > 8)
        present_all(0);
    g_pal_shown = 1;
}

// FUNCTION 0x40A650
void pal_save(void)
{
    pal_copy(g_pal_saved, g_pal_target);
}

// FUNCTION 0x40A670
void pal_restore(void)
{
    pal_copy(g_pal_target, g_pal_saved);
}

// FUNCTION 0x409500
void trans_in_a(void)
{
    pal_apply();
    trans_a();
}

// FUNCTION 0x409510
void trans_in_b(void)
{
    pal_apply();
    trans_b();
}

// FUNCTION 0x4099B0
void trans_in_a2(void)
{
    pal_apply();
    trans_a();
}
