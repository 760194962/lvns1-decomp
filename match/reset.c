/* The values everything starts from */
#include "match.h"
#include "state.h"

// SYMBOL 0x418980 g_state
// SYMBOL 0x41BA94 g_bg_image
// SYMBOL 0x41BCA0 g_pal_target
// SYMBOL 0x41BAA0 g_pal_chr
// SYMBOL 0x413B60 g_pal_blank
// SYMBOL 0x414710 g_bg_table
// SYMBOL 0x41BDA4 g_back_buffer
// SYMBOL 0x418920 g_chr_image
// SYMBOL 0x41BB12 g_41BB12
// SYMBOL 0x41BB10 g_41BB10
// SYMBOL 0x41BD40 g_41BD40
// SYMBOL 0x418958 g_418958
// SYMBOL 0x41895C g_41895C
// SYMBOL 0x41BAF4 g_mode
// SYMBOL 0x41BD3B g_41BD3B
// SYMBOL 0x41BAEC g_41BAEC
// SYMBOL 0x41894A g_rand_used
// SYMBOL 0x41BDAE g_41BDAE
// SYMBOL 0x418940 g_font
// SYMBOL 0x41894C g_scn_event
// SYMBOL 0x418964 g_scn_text
// SYMBOL 0x41BB02 g_msg_end

// SYMBOL 0x41BD3C g_skip_on
// SYMBOL 0x418954 g_mem_418954

typedef struct { BYTE r, g, b, f; } Pal;
typedef struct { BYTE no, pal[3][3]; } BgEntry;

extern HGLOBAL g_bg_image, g_chr_image[8];
extern Pal     g_pal_target[16], g_pal_chr[16], g_pal_blank[16];
extern BgEntry g_bg_table[];
extern WORD    g_41BB12, g_41BB10, g_mode, g_41BAEC, g_rand_used, g_41BDAE;
extern WORD    g_skip_on, g_se_on, g_music_on, g_msg_end, g_view_w, g_view_h, g_window_w, g_window_h;
extern HGLOBAL g_41BD40, g_418958, g_41895C, g_knj, g_font, g_mem_418954, g_se_data, g_scn_text, g_scn_event;
extern BYTE    g_keys, g_keys_hit, g_pal_shown, g_41BD3B, g_save_valid;

HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     lfg_draw(HGLOBAL dst, HGLOBAL src, short x, short y);
void    str_format(char *out, char *fmt, ...);
void    pal_copy(Pal *dst, Pal *src);
void    buffer_clear(HGLOBAL h);
void    buffer_to_raw(HGLOBAL d, HGLOBAL s);
void    raw_to_buffer(HGLOBAL d, HGLOBAL s);
void    raw_to_buffer_half(HGLOBAL d, HGLOBAL s, int x);
void    bg_restore(BYTE pos);

// FUNCTION 0x40B380
void state_reset(void)
{
    short i;

    g_41BB12 = 1;
    g_skip_on = 0;
    g_se_on = 1;
    g_music_on = 1;
    g_msg_end = 0;
    g_view_w = 640;
    g_window_w = 640;
    g_41BB10 = 0;
    g_view_h = 400;
    g_keys_hit = 0;
    g_window_h = 400;
    g_keys = 0;
    g_mode = 0;
    g_41BD40 = 0;
    g_skip = 0;
    g_418958 = 0;
    g_41BAEC = 0;
    g_pal_shown = 0;
    g_rand_used = 0;
    g_41BD3B = 0;
    g_41BDAE = 3;
    g_41895C = 0;
    g_bg_image = 0;
    g_knj = 0;
    g_font = 0;
    for (i = 0; i < 8; i++)
        g_chr_image[i] = 0;
    g_mem_418954 = 0;
    g_se_data = 0;
    g_scn_text = 0;
    g_scn_event = 0;
    g_state.cg_no = 0xFF;
    g_state.a56 = 0xFF;
    g_state.bg_no = 0xFF;
    g_state.a54 = 0xFF;
    g_state.chr_l = 0xFF;
    g_state.chr_c = 0xFF;
    g_state.chr_r = 0xFF;
    g_state.a176 = 0;
    g_state.chr_count = 0;
    g_state.log_count = 0;
    memset(g_state.chr_list, 0xFF, 8);
    g_save_valid = 0;
    g_state.a4178 = 0;
    g_state.se_no = 0xFF;
    g_state.se_playing = 0;
}
