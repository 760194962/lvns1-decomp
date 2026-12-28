#include "match.h"

// SYMBOL 0x40B180 mem_lock
// SYMBOL 0x40B1A0 mem_unlock
// SYMBOL 0x40B790 rect_grow
// SYMBOL 0x41BD90 g_dirty_rect
// SYMBOL 0x41BD50 g_dirty_window
// SYMBOL 0x41BDAA g_window_w
// SYMBOL 0x41BDAC g_window_h
// SYMBOL 0x41BDB4 g_view_w
// SYMBOL 0x41BDB6 g_view_h
// SYMBOL 0x41BAE4 g_hwnd

extern RECT g_dirty_window;
extern WORD g_window_w, g_window_h, g_view_w, g_view_h;

void rect_grow(RECT *r, int x0, int y0, int x1, int y1);

// FUNCTION 0x40B830
void rect_fill(HGLOBAL dib, short x0, short y0, short x1, short y1, WORD col)
{
    short i, j, h, w;
    BYTE *p;
    WORD  c2;
    DWORD c4;

    c2 = col * 0x101;
    c4 = c2 + (c2 << 16);
    w = x1 - x0 + 1;
    h = y1 - y0 + 1;
    p = (BYTE *)mem_lock(dib) + 0x428;
    p += (399 - y0) * 640 + x0;
    for (i = 0; i < h; i++) {
        if (w & 1)
            *p++ = (BYTE)col;
        if (w & 2)
            *((WORD *)p)++ = c2;
        for (j = 0; j < w / 4; j++)
            *((DWORD *)p)++ = c4;
        p -= 640 + w;
    }
    mem_unlock(dib);
}

// FUNCTION 0x40BA50
void rect_copy_buffer(HGLOBAL d, HGLOBAL s, RECT *r)
{
    int   w, h, off;
    BYTE *src, *dst;

    off = (399 - r->top) * 640 + r->left;
    w = r->right - r->left + 1;
    h = r->bottom - r->top + 1;
    dst = (BYTE *)mem_lock(d) + off + 0x428;
    src = (BYTE *)mem_lock(s) + off + 0x428;
    __asm {
        pushfd
        pushad
        cld
        mov ecx, 0xFA00
        mov edi, dst
        mov esi, src
        mov edx, w
        mov eax, w
        add edx, 640
        mov ebx, h
    row:
        mov ecx, eax
        shr ecx, 1
        jnc L1
        movsb
    L1:
        shr ecx, 1
        jnc L2
        movsw
    L2:
        rep movsd
        sub edi, edx
        sub esi, edx
        dec ebx
        jnz row
        popad
        popfd
    }
    mem_unlock(d);
    mem_unlock(s);
}

// FUNCTION 0x40BB10
void rect_grab(HGLOBAL d, HGLOBAL s, short x, short y, short w, short h)
{
    BYTE *src, *dst;
    short i, j;

    dst = mem_lock(d);
    src = (BYTE *)mem_lock(s) + 0x428 + (399 - y) * 640 + x;
    for (i = 0; i < h; i++) {
        if (w & 1)
            *dst++ = *src++;
        if (w & 2)
            *((WORD *)dst)++ = *((WORD *)src)++;
        for (j = 0; j < w / 4; j++)
            *((DWORD *)dst)++ = *((DWORD *)src)++;
        src -= 640 + w;
    }
    mem_unlock(d);
    mem_unlock(s);
}

// FUNCTION 0x40BBF0
void rect_put(HGLOBAL d, HGLOBAL s, short x, short y, short w, short h)
{
    BYTE *src, *dst;
    short i, j;

    dst = (BYTE *)mem_lock(d) + 0x428 + (399 - y) * 640 + x;
    src = mem_lock(s);
    for (i = 0; i < h; i++) {
        if (w & 1)
            *dst++ = *src++;
        if (w & 2)
            *((WORD *)dst)++ = *((WORD *)src)++;
        for (j = 0; j < w / 4; j++)
            *((DWORD *)dst)++ = *((DWORD *)src)++;
        dst -= 640 + w;
    }
    mem_unlock(d);
    mem_unlock(s);
    rect_grow(&g_dirty_rect, x, y, x + w, y + h);
}

// FUNCTION 0x40BEB0
void present_all(RECT *r)
{
    if (r == 0) {
        InvalidateRect(g_hwnd, 0, 0);
    } else {
        if (r->right <= r->left || r->bottom <= r->top)
            return;
        g_dirty_window.left = r->left * g_window_w / g_view_w;
        g_dirty_window.top = r->top * g_window_h / g_view_h;
        g_dirty_window.right = r->right * g_window_w / g_view_w + 1;
        g_dirty_window.bottom = r->bottom * g_window_h / g_view_h + 1;
        InvalidateRect(g_hwnd, &g_dirty_window, 0);
        r->left = 640;
        r->top = 400;
        r->right = 0;
        r->bottom = 0;
    }
    UpdateWindow(g_hwnd);
}
