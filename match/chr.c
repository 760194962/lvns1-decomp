/* Pictures kept in memory, event pictures, dimmed palette */
#include "match.h"
#include "state.h"

// SYMBOL 0x418980 g_state
// SYMBOL 0x418920 g_chr_image
// SYMBOL 0x40A690 str_format
// SYMBOL 0x408620 pak_load
// SYMBOL 0x40B4D0 handle_free
// SYMBOL 0x40E460 bg_free
// SYMBOL 0x40B990 buffer_clear
// SYMBOL 0x40D940 lfg_draw
// SYMBOL 0x40B730 pal_copy
// SYMBOL 0x40A5A0 pal_apply
// SYMBOL 0x40A5F0 pal_black
// SYMBOL 0x40A3D0 pal_fade_in
// SYMBOL 0x40A440 pal_fade_out
// SYMBOL 0x41BCA0 g_pal_target
// SYMBOL 0x41BB08 g_pal_shown
// SYMBOL 0x4134C0 g_pal_vis21
// SYMBOL 0x4134F0 g_pal_vis28
// SYMBOL 0x41BAA0 g_pal_chr
// SYMBOL 0x414064 g_chr_x
// SYMBOL 0x41BDA4 g_back_buffer
// SYMBOL 0x41BDC4 g_skip

typedef struct { BYTE r, g, b, f; } Pal;

extern HGLOBAL g_chr_image[8];
extern Pal     g_pal_target[16];
extern BYTE    g_pal_shown;
extern BYTE    g_pal_vis21[16][3], g_pal_vis28[16][3];
extern Pal     g_pal_chr[4];
extern WORD    g_chr_x[];

void    chr_free(BYTE no);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);
void    bg_free(void);
void    buffer_clear(HGLOBAL h);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, int x, short y);
void    pal_copy(Pal *d, Pal *s);
void    pal_apply(void);
void    pal_black(void);
void    pal_fade_in(short n);
void    pal_fade_out(short n);

extern int ctx_vis_load_0,ctx_vis_load_1,ctx_vis_load_2,ctx_vis_load_3,ctx_vis_load_4,ctx_vis_load_5,ctx_vis_load_6,ctx_vis_load_7,ctx_vis_load_8,ctx_vis_load_9,ctx_vis_load_10,ctx_vis_load_11,ctx_vis_load_12,ctx_vis_load_13,ctx_vis_load_14;
// FUNCTION 0x404220
void vis_load(WORD no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    short   i;

    g_state.a54 = 0xFF;
    bg_free();
    g_state.cg_no = 0xFF;
    if (g_state.a56 != (BYTE)no) {
        g_state.a56 = (BYTE)no;
        buffer_clear(g_back_buffer);
        if (no) {
            if (no < 80)
                g_state.flags[41 + (no >> 3)] |= 1 << (no & 7);
            if (no == 21)
                str_format(name, "VIS%02d.LFG", 2);
            else if (no == 28)
                str_format(name, "VIS%02d.LFG", 4);
            else
                str_format(name, "VIS%02d.LFG", no);
            h = pak_load(name, &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            if (no == 21) {
                for (i = 0; i < 16; i++) {
                    g_pal_target[i].r = g_pal_vis21[i][0];
                    g_pal_target[i].g = g_pal_vis21[i][1];
                    g_pal_target[i].b = g_pal_vis21[i][2];
                }
            } else if (no == 28) {
                for (i = 0; i < 16; i++) {
                    g_pal_target[i].r = g_pal_vis28[i][0];
                    g_pal_target[i].g = g_pal_vis28[i][1];
                    g_pal_target[i].b = g_pal_vis28[i][2];
                }
            }
            g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
        }
    }
}

extern int ctx_cg_load_0,ctx_cg_load_1,ctx_cg_load_2,ctx_cg_load_3,ctx_cg_load_4,ctx_cg_load_5,ctx_cg_load_6,ctx_cg_load_7;
// FUNCTION 0x404150
void cg_load(WORD no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;

    g_state.a54 = 0xFF;
    bg_free();
    g_state.a56 = 0xFF;
    if (g_state.cg_no != (BYTE)no) {
        g_state.cg_no = (BYTE)no;
        buffer_clear(g_back_buffer);
        if (no) {
            if (no < 80)
                g_state.flags[51 + (no >> 3)] |= 1 << (no & 7);
            str_format(name, "HVS%02d.LFG", no);
            h = pak_load(name, &size);
            lfg_draw(g_back_buffer, h, 0, 0);
            handle_free(&h);
            g_pal_target[15].r = g_pal_target[15].g = g_pal_target[15].b = 0xFF;
        }
    }
}

extern int ctx_chr_load_0,ctx_chr_load_1,ctx_chr_load_2,ctx_chr_load_3,ctx_chr_load_4;
extern int ctx_chr_load_0,ctx_chr_load_1,ctx_chr_load_2,ctx_chr_load_3,ctx_chr_load_4,ctx_chr_load_5,ctx_chr_load_6,ctx_chr_load_7,ctx_chr_load_8;
extern int ctx_chr_load_0,ctx_chr_load_1,ctx_chr_load_2,ctx_chr_load_3,ctx_chr_load_4,ctx_chr_load_5,ctx_chr_load_6,ctx_chr_load_7,ctx_chr_load_8,ctx_chr_load_9,ctx_chr_load_10,ctx_chr_load_11,ctx_chr_load_12,ctx_chr_load_13,ctx_chr_load_14,ctx_chr_load_15,ctx_chr_load_16,ctx_chr_load_17;
// FUNCTION 0x4099C0
void chr_load(BYTE no)
{
    char  name[32];
    DWORD size;
    short i;

    for (i = 0; i < g_state.chr_count; i++)
        if (g_state.chr_list[i] == no)
            return;
    if (g_state.chr_count >= 8)
        chr_free(g_state.chr_list[7]);
    for (i = g_state.chr_count; i > 0; i--) {
        g_chr_image[i] = g_chr_image[i - 1];
        g_state.chr_list[i] = g_state.chr_list[i - 1];
    }
    str_format(name, "MAX_C%02x.LFG", no);
    g_chr_image[0] = pak_load(name, &size);
    g_state.chr_list[0] = no;
    g_state.chr_count++;
}

// FUNCTION 0x409BA0
void chr_free(BYTE no)
{
    short i;

    if (g_state.chr_count > 0) {
        if (no == 0xFF) {
            for (i = 0; i < g_state.chr_count; i++)
                handle_free(&g_chr_image[i]);
            g_state.chr_count = 0;
        } else {
            for (i = 0; i < g_state.chr_count; i++) {
                if (g_state.chr_list[i] == no) {
                    handle_free(&g_chr_image[i]);
                    for (; i < g_state.chr_count - 1; i++) {
                        g_state.chr_list[i] = g_state.chr_list[i + 1];
                        g_chr_image[i] = g_chr_image[i + 1];
                        g_chr_image[i + 1] = 0;
                    }
                    g_state.chr_count--;
                    break;
                }
            }
        }
    }
}

// FUNCTION 0x409C80
void pal_dim_in(void)
{
    Pal   save[16];
    short i;

    if (g_pal_shown == 0) {
        pal_copy(save, g_pal_target);
        for (i = 0; i < 15; i++) {
            g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
            g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
            g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
        }
        if (g_skip)
            pal_apply();
        else
            pal_fade_in(1);
        pal_copy(g_pal_target, save);
        g_pal_shown = 3;
    }
}

// FUNCTION 0x409D40
void fade_out(void)
{
    Pal   save[16];
    short i;

    if (g_pal_shown != 0) {
        pal_copy(save, g_pal_target);
        for (i = 0; i < 15; i++) {
            g_pal_target[i].r = g_pal_target[i].r * 10 / 15;
            g_pal_target[i].g = g_pal_target[i].g * 10 / 15;
            g_pal_target[i].b = g_pal_target[i].b * 10 / 15;
        }
        if (g_skip)
            pal_black();
        else
            pal_fade_out(1);
        pal_copy(g_pal_target, save);
        g_pal_shown = 0;
    }
}
