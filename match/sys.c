#include "match.h"

// SYMBOL 0x40B500 game_exit
// SYMBOL 0x40B650 input_poll
// SYMBOL 0x404600 cd_poll
// SYMBOL 0x40B080 mem_free
// SYMBOL 0x40B2F0 game_free
// SYMBOL 0x40F330 exit
// SYMBOL 0x40B180 mem_lock
// SYMBOL 0x40B1A0 mem_unlock
// SYMBOL 0x41BAE4 g_hwnd
// SYMBOL 0x41BDA4 g_back_buffer
// SYMBOL 0x41BAF8 g_front_buffer
// SYMBOL 0x418974 g_hpal
// SYMBOL 0x416CBE g_mem_count
// SYMBOL 0x416CC0 g_mem_table
// SYMBOL 0x4188D8 g_mouse_x
// SYMBOL 0x4188DA g_mouse_y
// SYMBOL 0x41BA98 g_input_flags
// SYMBOL 0x40BEA0 input_clear
// SYMBOL 0x41BDC4 g_skip
// SYMBOL 0x40D9B0 lfg_decode

typedef struct {
    HGLOBAL h;
    DWORD   size;
    char    tag[20];
} MemSlot;

extern short    g_mem_count;
extern MemSlot  g_mem_table[256];
extern HPALETTE g_hpal;
extern WORD     g_mouse_x, g_mouse_y, g_input_flags;

void game_exit(char *msg);
void input_poll(void);
void cd_poll(void);
int  mem_free(HGLOBAL h);
void game_free(void);
void input_clear(void);
int  lfg_decode(char *bits, char *head, void *src, int w, int h, int x, short y, int trans);

// FUNCTION 0x40B1F0
int mem_free_all(void)
{
    short i;

    for (i = 0; i < g_mem_count; i++) {
        mem_free(g_mem_table[i].h);
        g_mem_table[i].h = 0;
        g_mem_table[i].size = 0;
        memset(g_mem_table[i].tag, ' ', 16);
    }
    return 1;
}

// FUNCTION 0x40B500
void game_exit(char *msg)
{
    if (msg)
        MessageBox(g_hwnd, msg, "\217I\227\271\202\265\202\334\202\267", MB_ICONHAND);  /* 終了します */
    DeleteObject(g_hpal);
    mem_free(g_back_buffer);
    mem_free(g_front_buffer);
    PostQuitMessage(0);
    game_free();
    exit(1);
}

// FUNCTION 0x40B560
int pump_messages(void)
{
    MSG m;
    int quit = 0;

    if (PeekMessage(&m, 0, 0, 0, PM_NOREMOVE)) {
        if (m.message == WM_QUIT) {
            game_exit(0);
            quit = 1;
        } else {
            
            PeekMessage(&m, 0, 0, 0, PM_REMOVE);
            TranslateMessage(&m);
            DispatchMessage(&m);
            input_poll();
            quit = 0;
        }
    }
    cd_poll();
    return quit;
}

// FUNCTION 0x40B930
void screen_clear_front(HGLOBAL h)
{
    char *p;

    p = (char *)mem_lock(h) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, p
        xor eax, eax
        rep stosd
        popad
        popfd
    }
    mem_unlock(h);
    InvalidateRect(g_hwnd, 0, 0);
    UpdateWindow(g_hwnd);
}

// FUNCTION 0x40B990
void buffer_clear(HGLOBAL h)
{
    char *p;

    p = (char *)mem_lock(h) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, p
        xor eax, eax
        rep stosd
        popad
        popfd
    }
    mem_unlock(h);
}

// FUNCTION 0x40B9E0
void buffer_copy(HGLOBAL d, HGLOBAL s)
{
    char *dst, *src;

    dst = (char *)mem_lock(d) + 0x428;
    src = (char *)mem_lock(s) + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, dst
        mov esi, src
        rep movsd
        popad
        popfd
    }
    mem_unlock(d);
    mem_unlock(s);
}

// FUNCTION 0x40BDB0
short wait_since_key(int t, short n)
{
    short hit = 0;

    do {
        pump_messages();
        if (g_input_flags & 0x30) {
            hit = 1;
            input_clear();
            break;
        }
        if (abs((int)GetTickCount() - t) > n * 10)
            break;
    } while (g_skip != 1);
    return hit;
}

// FUNCTION 0x40BE40
void mouse_move(WORD x, WORD y)
{
    POINT p;

    p.x = x;
    p.y = y;
    ClientToScreen(g_hwnd, &p);
    SetCursorPos(p.x, p.y);
    g_mouse_x = x;
    g_mouse_y = y;
}

// FUNCTION 0x40D940
int lfg_draw(HGLOBAL dst, HGLOBAL src, int x, short y)
{
    char *s, *d;
    int   r;

    s = mem_lock(src);
    d = mem_lock(dst);
    r = lfg_decode(d + 0x428, d + 0x28, s, 640, 400, x, y, 1);
    mem_unlock(dst);
    mem_unlock(src);
    return r;
}
