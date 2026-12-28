#include "match.h"

// SYMBOL 0x413BB8 g_ini_file
// SYMBOL 0x413BBC g_ini_section
// SYMBOL 0x413BC0 g_ini_key
// SYMBOL 0x41BB20 g_ini_value
// SYMBOL 0x404480 cd_open
// SYMBOL 0x4045B0 cd_close
// SYMBOL 0x408430 font_load
// SYMBOL 0x408610 font_free
// SYMBOL 0x408620 pak_load
// SYMBOL 0x40F110 sub_40F110
// SYMBOL 0x40B4D0 handle_free
// SYMBOL 0x418960 g_knj
// SYMBOL 0x41BA94 g_bg_image
// SYMBOL 0x418920 g_chr_image
// SYMBOL 0x41894C g_scn_event
// SYMBOL 0x418964 g_scn_text
// SYMBOL 0x41BAE0 g_se_data
// SYMBOL 0x418954 g_mem_418954
// SYMBOL 0x41BAE4 g_hwnd

extern char   *g_ini_file, *g_ini_section, *g_ini_key;
extern char    g_ini_value[256];
extern HGLOBAL g_knj, g_bg_image, g_chr_image[8], g_scn_event, g_scn_text, g_se_data, g_mem_418954;

void    cd_open(int quiet);
void    cd_close(void);
int     font_load(void);
void    font_free(void);
HGLOBAL pak_load(char *name, DWORD *size);
void    sub_40F110(void);

// FUNCTION 0x40B260
int game_init(void)
{
    DWORD size;

    GetPrivateProfileString(g_ini_section, g_ini_key, 0, g_ini_value, 256, g_ini_file);
    cd_open(0);
    if (!font_load())
        return 0;
    g_knj = pak_load("KNJ_ALL.KNJ", &size);
    if (!g_knj)
        return 0;
    SetTimer(g_hwnd, 1, 60, 0);
    sub_40F110();
    return 1;
}

// FUNCTION 0x40B2F0
void game_free(void)
{
    short i;

    KillTimer(g_hwnd, 1);
    handle_free(&g_knj);
    handle_free(&g_bg_image);
    for (i = 0; i < 8; i++)
        handle_free(&g_chr_image[i]);
    handle_free(&g_scn_event);
    handle_free(&g_scn_text);
    handle_free(&g_se_data);
    handle_free(&g_mem_418954);
    font_free();
    cd_close();
}
