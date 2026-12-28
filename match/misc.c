#include "match.h"

// SYMBOL 0x40B4D0 handle_free
// SYMBOL 0x40B560 pump_messages
// SYMBOL 0x40B180 mem_lock
// SYMBOL 0x40B1A0 mem_unlock
// SYMBOL 0x41BDA4 g_back_buffer
// SYMBOL 0x41BAF8 g_front_buffer
// SYMBOL 0x4189BD g_chr_l
// SYMBOL 0x4189BC g_chr_c
// SYMBOL 0x4189BB g_chr_r
// SYMBOL 0x418A24 g_menu_x
// SYMBOL 0x418A26 g_menu_y
// SYMBOL 0x40C470 menu_run
// SYMBOL 0x4133D0 g_title_items
// SYMBOL 0x4133B8 g_title_flags
// SYMBOL 0x409D40 fade_out
// SYMBOL 0x40B930 screen_clear_front
// SYMBOL 0x40B990 buffer_clear
// SYMBOL 0x406BF0 trans_a
// SYMBOL 0x406E60 trans_b
// SYMBOL 0x413B44 g_save_cur
// SYMBOL 0x413B48 g_save_a
// SYMBOL 0x413B4C g_save_b
// SYMBOL 0x41BB04 g_save_valid
// SYMBOL 0x4189AA g_scn_no
// SYMBOL 0x41894C g_scn_event
// SYMBOL 0x418964 g_scn_text
// SYMBOL 0x418940 g_font
// SYMBOL 0x40B9E0 buffer_copy
// SYMBOL 0x40BEB0 present_all
// SYMBOL 0x40A5F0 pal_black
// SYMBOL 0x40A3D0 pal_fade_in
// SYMBOL 0x41BDC4 g_skip
// SYMBOL 0x41BA98 g_input_flags
// SYMBOL 0x41BA94 g_bg_image
// SYMBOL 0x4189B7 g_bg_no
// SYMBOL 0x40B830 rect_fill

extern BYTE  g_chr_l, g_chr_c, g_chr_r;
extern short g_menu_x, g_menu_y;
extern char *g_title_items[], g_title_flags[];
extern char *g_save_cur, *g_save_a, *g_save_b;
extern BYTE  g_save_valid, g_scn_no, g_bg_no;
extern HGLOBAL g_scn_event, g_scn_text, g_font, g_bg_image;
extern WORD  g_input_flags;

int  menu_run(char *flags, int n, char **items, int def, int a, int b);
void fade_out(void);
void screen_clear_front(HGLOBAL h);
void buffer_clear(HGLOBAL h);
void trans_a(void);
void trans_b(void);
void buffer_copy(HGLOBAL d, HGLOBAL s);
void present_all(int now);
void pal_black(void);
void pal_fade_in(int n);
void rect_fill(HGLOBAL h, int x0, int y0, int x1, int y1, short col);

// FUNCTION 0x401980
void nop_401980(void)
{
}

// FUNCTION 0x402670
int title_menu(int def)
{
    g_menu_x = 240;
    g_menu_y = 200;
    return menu_run(g_title_flags, 6, g_title_items, def, 0, 0);
}

// FUNCTION 0x402B70
void scene_clear(void)
{
    fade_out();
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_chr_r = g_chr_c = g_chr_l = 0xFF;
}

// FUNCTION 0x403520
void scene_clear_a(void)
{
    buffer_clear(g_back_buffer);
    trans_a();
    g_chr_r = g_chr_c = g_chr_l = 0xFF;
}

// FUNCTION 0x403550
void scene_clear_b(void)
{
    buffer_clear(g_back_buffer);
    trans_b();
    g_chr_r = g_chr_c = g_chr_l = 0xFF;
}

// FUNCTION 0x4039C0
void scene_clear_now(void)
{
    screen_clear_front(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_chr_r = g_chr_c = g_chr_l = 0xFF;
}

// FUNCTION 0x403A00
void scene_clear2(void)
{
    scene_clear();
}

// FUNCTION 0x403D70
void state_keep_b(void)
{
    short i;

    for (i = 0; i < 4180u; i++)
        g_save_b[i] = g_save_cur[i];
}

// FUNCTION 0x403DA0
void state_keep_a(void)
{
    short i;

    for (i = 0; i < 4180u; i++)
        g_save_a[i] = g_save_cur[i];
    g_save_valid = 1;
}

// FUNCTION 0x404E60
void scn_free(BYTE no)
{
    if (g_scn_no != no) {
        handle_free(&g_scn_event);
        handle_free(&g_scn_text);
        g_scn_no = 0xFF;
    }
}

// FUNCTION 0x406810
void trans_cut(void)
{
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
}

// FUNCTION 0x408610
void font_free(void)
{
    handle_free(&g_font);
}

// FUNCTION 0x408A30
void trans_cut_fade(void)
{
    pal_black();
    buffer_copy(g_front_buffer, g_back_buffer);
    present_all(0);
    pump_messages();
    pal_fade_in(1);
}

// FUNCTION 0x40B790
void rect_grow(RECT *r, int x0, int y0, int x1, int y1)
{
    if (r->left > x0)
        r->left = x0;
    if (r->top > y0)
        r->top = y0;
    if (r->right < x1)
        r->right = x1;
    if (r->bottom < y1)
        r->bottom = y1;
}

extern int ctx_wait_ticks_0,ctx_wait_ticks_1,ctx_wait_ticks_2,ctx_wait_ticks_3,ctx_wait_ticks_4,ctx_wait_ticks_5,ctx_wait_ticks_6,ctx_wait_ticks_7,ctx_wait_ticks_8,ctx_wait_ticks_9,ctx_wait_ticks_10,ctx_wait_ticks_11,ctx_wait_ticks_12,ctx_wait_ticks_13;
// FUNCTION 0x40BD10
void wait_ticks(short n)
{
    int t;

    if (n == 0)
        return;
    t = GetTickCount();
    do {
        pump_messages();
        if (abs((int)GetTickCount() - t) > n * 10)
            break;
    } while (g_skip != 1);
}

// FUNCTION 0x40BD60
DWORD tick_now(void)
{
    return GetTickCount();
}

// FUNCTION 0x40BEA0
void input_clear(void)
{
    g_input_flags = 0;
}

// FUNCTION 0x40BF90
int str_same(char *a, char *b, int exact)
{
    int  same = 1;
    char x, y;

    do {
        x = *a++;
        y = *b++;
        if (!exact) {
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
        }
        if (y != x) {
            same = 0;
            break;
        }
    } while (x);
    return same;
}

// FUNCTION 0x40E460
void bg_free(void)
{
    handle_free(&g_bg_image);
    g_bg_no = 0xFF;
}

// FUNCTION 0x40E480
void bg_fill(WORD col)
{
    g_chr_r = g_chr_c = g_chr_l = 0xFF;
    rect_fill(g_back_buffer, 0, 0, 639, 399, (short)(col & 15));
}

// FUNCTION 0x40F100
char ret_zero(void)
{
    return 0;
}
