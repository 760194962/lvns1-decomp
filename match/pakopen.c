/* Opens MAX_DATA.PAK and reads its directory */
#include "match.h"

// SYMBOL 0x413BE0 g_pak_name
// SYMBOL 0x41BB20 g_ini_value
// SYMBOL 0x413F60 g_pak_magic
// SYMBOL 0x413F68 g_pak_key
// SYMBOL 0x41BB00 g_pak_count
// SYMBOL 0x418940 g_font

extern char    g_pak_name[], g_ini_value[];
extern char    g_pak_magic[];
extern BYTE    g_pak_key[];
extern WORD    g_pak_count;
extern HGLOBAL g_font;

void    str_format(char *out, char *fmt, ...);
void    game_exit(char *msg);
HGLOBAL mem_alloc(DWORD size, char *tag);

extern int ctx_p0;
extern int ctx_p1;
extern int ctx_p2;
extern int ctx_p3;
extern int ctx_p4;
extern int ctx_p5;
extern int ctx_p6;
extern int ctx_p7;
extern int ctx_p8;
extern int ctx_p9;
extern int ctx_p10;
extern int ctx_p11;
extern int ctx_p12;
extern int ctx_p13;

extern int ctx_p15;
// FUNCTION 0x408430
int font_load(void)
{
    char     msg[80];
    char     path[256];
    OFSTRUCT of;
    BYTE    *p;
    HFILE    f;
    int      size;
    short    i;

    str_format(path, "%s\\%s", g_ini_value, g_pak_name);
    f = OpenFile(path, &of, OF_READ);
    if (f == HFILE_ERROR) {
        str_format(msg, "\203t\203@\203C\203\213\202\252\212J\202\257\202\334\202\271\202\361 : %s", g_pak_name);  /* ファイルが開けません */
        game_exit(msg);
        return 0;
    }
    _lread(f, msg, 8);
    for (i = 0; i < 8; i++) {
        if (msg[i] != g_pak_magic[i]) {
            str_format(msg, "\203t\203@\203C\203\213\202\252\210\341\202\242\202\334\202\267 : %s", g_pak_name);  /* ファイルが違います */
            game_exit(msg);
            return 0;
        }
    }
    _lread(f, &g_pak_count, 2);
    size = g_pak_count * 24;
    g_font = mem_alloc(size, "PACK FILE INDEX");
    if (!g_font) {
        _lclose(f);
        str_format(msg, "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : %s", g_pak_name);  /* メモリ不足です */
        game_exit(msg);
        return 0;
    }
    p = GlobalLock(g_font);
    _llseek(f, -size, 2);
    _lread(f, p, size);
    _lclose(f);
    for (i = 0; i < size; i++)
        p[i] -= g_pak_key[i % 11];
    for (i = 0; g_pak_count > i; i++)
        p[i * 24 + 11] = 0;
    mem_unlock(g_font);
    return 1;
}
