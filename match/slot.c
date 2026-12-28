/* Save files, sizuku.ini, scenario text for the viewer, second start */
#include "match.h"
#include "state.h"

// SYMBOL 0x418980 g_state
// SYMBOL 0x413B48 g_save_a
// SYMBOL 0x413B4C g_save_b
// SYMBOL 0x41AA40 g_kept
// SYMBOL 0x41BB04 g_save_valid
// SYMBOL 0x40A690 str_format
// SYMBOL 0x408260 file_load
// SYMBOL 0x408360 file_save
// SYMBOL 0x408110 save_encode
// SYMBOL 0x408170 save_decode
// SYMBOL 0x40AFA0 mem_alloc
// SYMBOL 0x40B080 mem_free
// SYMBOL 0x40B4D0 handle_free
// SYMBOL 0x40B1B0 mem_unwire
// SYMBOL 0x408620 pak_load
// SYMBOL 0x40DF20 lzss_decode_alloc
// SYMBOL 0x40BF90 str_same
// SYMBOL 0x41BDD0 g_view_no
// SYMBOL 0x41BDD4 g_view_text
// SYMBOL 0x413DF4 g_win_title
// SYMBOL 0x413DF8 g_win_same
// SYMBOL 0x413DFC g_win_count
// SYMBOL 0x4188C8 g_win_other
// SYMBOL 0x41BB06 g_win_found
// SYMBOL 0x413BB8 g_ini_file
// SYMBOL 0x413BBC g_ini_section
// SYMBOL 0x413BC4 g_ini_music
// SYMBOL 0x413BC8 g_ini_pcm
// SYMBOL 0x413BCC g_ini_skip
// SYMBOL 0x413BD0 g_ini_low
// SYMBOL 0x413BD4 g_ini_on
// SYMBOL 0x413BD8 g_ini_off
// SYMBOL 0x4188CC g_music_on
// SYMBOL 0x41BCE0 g_se_on
// SYMBOL 0x41BD3C g_skip_on
// SYMBOL 0x41BC60 g_low

extern BYTE   *g_save_a, *g_save_b;
extern State   g_kept;
extern BYTE    g_save_valid, g_view_no;
extern HGLOBAL g_view_text;
extern char   *g_win_title;
extern WORD    g_win_same, g_win_count, g_win_found;
extern HWND    g_win_other;
extern char   *g_ini_file, *g_ini_section, *g_ini_music, *g_ini_pcm, *g_ini_skip, *g_ini_low, *g_ini_on, *g_ini_off;
extern WORD    g_music_on, g_se_on, g_skip_on, g_low;

void    str_format(char *out, char *fmt, ...);
HGLOBAL file_load(char *name, DWORD *size);
int     file_save(char *name, void *p, DWORD size);
void    save_encode(void *s);
short   save_decode(void *s);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     mem_free(HGLOBAL h);
void    mem_unwire(HGLOBAL h);
HGLOBAL pak_load(char *name, DWORD *size);
HGLOBAL lzss_decode_alloc(void *p, char *tag);
int     str_same(char *a, char *b, int exact);

extern int ctx_view_load_0;
// FUNCTION 0x403C40
void view_load(BYTE no)
{
    char    name[32];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;

    if (no != g_view_no || g_view_text == 0) {
        if (g_view_text) {
            mem_unwire(g_view_text);
            mem_free(g_view_text);
            g_view_text = 0;
        }
        str_format(name, "SCN%03d.DAT", no);
        h = pak_load(name, &size);
        p = mem_lock(h);
        g_view_text = lzss_decode_alloc(p + (((WORD *)p)[1] << 4), "VIEW MES DATA");
        mem_unlock(h);
        mem_free(h);
        g_view_no = no;
    }
}

// FUNCTION 0x407190
BOOL CALLBACK win_enum(HWND h, LPARAM l)
{
    char  buf[84];
    short i;
    WORD  same;

    GetWindowText(h, buf, 80);
    buf[GetWindowTextLength(h)] = 0;
    g_win_count += same = 1;
    for (i = 0; i < 4u; i++) {
        if (g_win_title[i] != buf[i]) {
            same = 0;
            break;
        }
    }
    if (same == 1) {
        g_win_same++;
        g_win_other = h;
        g_win_found = 1;
    }
    return g_win_found == 0;
}

// FUNCTION 0x407FD0
short save_read(short slot)
{
    char    name[64];
    DWORD   size;
    HGLOBAL h;
    BYTE   *p;
    short   i;

    str_format(name, "MAX_%02d.SAV", slot);
    h = file_load(name, &size);
    p = mem_lock(h);
    i = 0;
    g_save_valid = 0;
    memset(g_state.flags, 0, 90);
    if (save_decode(p)) {
        for (; i < 4180u; i++) {
            g_save_a[i] = *(p + i);
            g_save_b[i] = g_save_a[i];
        }
        i = 1;
    }
    handle_free(&h);
    return i;
}

extern int ctx_save_write_0;
// FUNCTION 0x408080
void save_write(short slot)
{
    char    name[64];
    HGLOBAL h;
    BYTE   *p;
    short   i;

    h = mem_alloc(4180 + 15, "save tmp");
    p = mem_lock(h);
    for (i = 0; i < 4180u; i++)
        *(p + i) = g_save_b[i];
    save_encode(p);
    str_format(name, "MAX_%02d.SAV", slot);
    file_save(name, p, 4180);
    handle_free(&h);
}

extern int ctx_flags_keep_0,ctx_flags_keep_1,ctx_flags_keep_2,ctx_flags_keep_3,ctx_flags_keep_4,ctx_flags_keep_5,ctx_flags_keep_6,ctx_flags_keep_7,ctx_flags_keep_8,ctx_flags_keep_9,ctx_flags_keep_10,ctx_flags_keep_11,ctx_flags_keep_12,ctx_flags_keep_13,ctx_flags_keep_14,ctx_flags_keep_15,ctx_flags_keep_16,ctx_flags_keep_17,ctx_flags_keep_18,ctx_flags_keep_19,ctx_flags_keep_20;
// FUNCTION 0x4081D0
void flags_keep(void)
{
    BYTE a;
    int i;


    memcpy(g_state.flags + 11, g_kept.flags + 11, 30);
    a = 0;
    for (i = 0; i < 10; i++)
        g_state.flags[41 + i] = g_kept.flags[41 + i];
    for (i = 0; i < 10; i++)
        g_state.flags[51 + i] = g_kept.flags[51 + i];
    g_state.flags[69] = g_kept.flags[69];
    g_state.flags[70] = g_kept.flags[70];
    g_state.flags[85] = g_kept.flags[85];
    g_state.flags[86] = g_kept.flags[86];

}

// FUNCTION 0x40F110
void ini_read(void)
{
    char buf[256];

    GetPrivateProfileString(g_ini_section, g_ini_music, g_ini_on, buf, 256, g_ini_file);
    g_music_on = str_same(buf, g_ini_on, 0);
    GetPrivateProfileString(g_ini_section, g_ini_pcm, g_ini_on, buf, 256, g_ini_file);
    g_se_on = str_same(buf, g_ini_on, 0);
    GetPrivateProfileString(g_ini_section, g_ini_skip, g_ini_on, buf, 256, g_ini_file);
    g_skip_on = str_same(buf, g_ini_on, 0);
    GetPrivateProfileString(g_ini_section, g_ini_low, g_ini_off, buf, 256, g_ini_file);
    g_low = str_same(buf, g_ini_on, 0);
}

// FUNCTION 0x40F230
void ini_write(void)
{
    char *s;

    if (g_music_on)
        s = g_ini_on;
    else
        s = g_ini_off;
    WritePrivateProfileString(g_ini_section, g_ini_music, s, g_ini_file);
    if (g_se_on)
        s = g_ini_on;
    else
        s = g_ini_off;
    WritePrivateProfileString(g_ini_section, g_ini_pcm, s, g_ini_file);
    if (g_skip_on)
        s = g_ini_on;
    else
        s = g_ini_off;
    WritePrivateProfileString(g_ini_section, g_ini_skip, s, g_ini_file);
    if (g_low)
        s = g_ini_on;
    else
        s = g_ini_off;
    WritePrivateProfileString(g_ini_section, g_ini_low, s, g_ini_file);
}
