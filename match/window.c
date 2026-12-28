/* WinMain and the window procedure */
#include "match.h"
#include "state.h"

// SYMBOL 0x418980 g_state
// SYMBOL 0x4188D0 g_win_proc
// SYMBOL 0x413B60 g_pal_blank
// SYMBOL 0x413DF4 g_win_title
// SYMBOL 0x4188C8 g_win_other
// SYMBOL 0x41894A g_rand_used
// SYMBOL 0x41BAEC g_41BAEC
// SYMBOL 0x41BB06 g_win_found
// SYMBOL 0x41BB10 g_41BB10
// SYMBOL 0x41BDA8 g_can_skip
// SYMBOL 0x4188C4 g_hinst
// SYMBOL 0x4188D8 g_mouse_x
// SYMBOL 0x4188DA g_mouse_y
// SYMBOL 0x41AA34 g_click_x
// SYMBOL 0x41AA36 g_click_y
// SYMBOL 0x413B50 g_class_name
// SYMBOL 0x413DF0 g_about
// SYMBOL 0x413E00 g_sizes
// SYMBOL 0x418948 g_size_id
// SYMBOL 0x41BAE8 g_wnd_style
// SYMBOL 0x41BDC8 g_frame_h
// SYMBOL 0x41BDBE g_screen_h
// SYMBOL 0x41BDBC g_screen_w
// SYMBOL 0x41BD10 g_front_head
// SYMBOL 0x41BD60 g_back_head
// SYMBOL 0x41BDCC g_front_bmi
// SYMBOL 0x418944 g_back_bmi
// SYMBOL 0x41BCE4 g_back_dib
// SYMBOL 0x41BB0C g_back_pal
// SYMBOL 0x418950 g_back_bits

typedef struct { BYTE r, g, b, f; } Pal;

extern WNDENUMPROC g_win_proc;
extern WORD      g_win_found, g_size_id, g_frame_h, g_screen_h, g_screen_w;
extern WORD      g_bpp, g_fade_steps, g_window_w, g_window_h, g_view_w, g_view_h;
extern WORD      g_music_on, g_se_on, g_mode, g_can_skip, g_input_flags, g_mouse_x, g_mouse_y, g_click_x, g_click_y;
extern WORD      g_41BB10, g_cd_wait, g_rand_used, g_41BAEC;
extern HWND      g_win_other;
extern HINSTANCE g_hinst;
extern DWORD     g_wnd_style;
extern char     *g_win_title, *g_about, g_class_name[];
extern HPALETTE  g_hpal;
extern Pal       g_pal_blank[16], g_pal_target[16], g_pal_now[16];
extern BITMAPINFOHEADER g_front_head, g_back_head;
extern BITMAPINFO *g_front_bmi, *g_back_bmi, *g_lock, *g_back_dib;
extern WORD     *g_lock_pal, *g_back_pal;
extern BYTE     *g_lock_bits, *g_back_bits;
extern struct { short w, h; } g_sizes[8];

BOOL CALLBACK win_enum(HWND h, LPARAM l);
void    mem_init(void), mem_free_all(void), state_reset(void), input_poll(void), ini_write(void);
void    rect_set(RECT *r, int x0, int y0, int x1, int y1);
void    pal_copy(Pal *dst, Pal *src);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     game_init(void);
void    game_main(void), game_exit(char *msg);
void    cd_stop(void), cd_play(BYTE n), se_stop(void), se_play(WORD loops, WORD param);
BOOL CALLBACK    sound_dialog_proc(HWND h, UINT m, WPARAM w, LPARAM l);
LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

// FUNCTION 0x407220
int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show)
{
    RECT     rc;
    WNDCLASS wc;
    MSG      msg;
    HWND     w;
    int      cx, cy;

    g_win_proc = win_enum;
    g_win_found = 0;
    EnumWindows(win_enum, 0);
    if (g_win_found == 1) {
        MessageBox(g_hwnd, "\212\371\202\311\216\300\215s\202\263\202\352\202\304\202\242\202\334\202\267", "\201u\216\264\201v\201|\202\265\202\270\202\255\201|", MB_ICONHAND);
        if (IsIconic(g_win_other))
            ShowWindow(g_win_other, SW_RESTORE);
        SetForegroundWindow(g_win_other);
        return 0;
    }
    if (prev)
        return 0;
    mem_init();
    state_reset();
    wc.style = 0;
    wc.lpfnWndProc = window_proc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = inst;
    wc.hIcon = LoadIcon(inst, "MAX_ICON");
    wc.hCursor = LoadCursor(inst, "MAX_CURSOR");
    wc.hbrBackground = GetStockObject(NULL_BRUSH);
    wc.lpszClassName = g_class_name;
    wc.lpszMenuName = "MAX_MENU";
    if (!RegisterClass(&wc))
        return 0;
    g_frame_h = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
    g_screen_h = GetSystemMetrics(SM_CYSCREEN);
    g_screen_w = GetSystemMetrics(SM_CXSCREEN);
    g_wnd_style = WS_OVERLAPPEDWINDOW;
    rect_set(&rc, 0, 0, 640, 400);
    AdjustWindowRect(&rc, g_wnd_style, TRUE);
    cx = rc.right - rc.left;
    cy = rc.bottom - rc.top;
    w = CreateWindow(g_class_name, g_win_title, g_wnd_style, (g_screen_w - cx) / 2, (g_screen_h - cy) / 2, cx, cy, NULL, NULL, inst, NULL);
    g_hinst = inst;
    ShowWindow(w, show);
    UpdateWindow(w);
    SendMessage(w, WM_USER, 0, 0);
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        input_poll();
    }
    mem_free_all();
    return msg.wParam;
}

extern int ctx_window_proc_0,ctx_window_proc_1,ctx_window_proc_2,ctx_window_proc_3,ctx_window_proc_4,ctx_window_proc_5,ctx_window_proc_6,ctx_window_proc_7,ctx_window_proc_8,ctx_window_proc_9,ctx_window_proc_10,ctx_window_proc_11,ctx_window_proc_12,ctx_window_proc_13,ctx_window_proc_14,ctx_window_proc_15,ctx_window_proc_16,ctx_window_proc_17,ctx_window_proc_18,ctx_window_proc_19,ctx_window_proc_20,ctx_window_proc_21,ctx_window_proc_22,ctx_window_proc_23;
// FUNCTION 0x407470
LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    HDC         dc;
    RECT        rc;
    PAINTSTRUCT ps;
    HLOCAL      mem;
    LOGPALETTE *lp;
    HMENU       menu;
    int         i, w, h;
    short       music, se, new_music, new_se;
    WORD        track;

    g_hwnd = hwnd;
    switch (msg) {
    case WM_CREATE: {
        HDC dc;
        HLOCAL mem;
        LOGPALETTE *lp;
        HMENU menu;
        int i;

        dc = GetDC(hwnd);
        g_bpp = GetDeviceCaps(dc, BITSPIXEL);
        g_fade_steps = g_bpp > 8 ? 15 : 47;
        mem = LocalAlloc(LMEM_MOVEABLE, 512);
        lp = LocalLock(mem);
        lp->palVersion = 0x300;
        lp->palNumEntries = 16;
        pal_copy((Pal *)lp->palPalEntry, g_pal_blank);
        pal_copy(g_pal_target, g_pal_blank);
        pal_copy(g_pal_now, g_pal_blank);
        g_hpal = CreatePalette(lp);
        SetPaletteEntries(g_hpal, 0, 16, (PALETTEENTRY *)g_pal_now);
        LocalUnlock(mem);
        LocalFree(mem);
        g_front_head.biSize = sizeof(BITMAPINFOHEADER);
        g_front_head.biWidth = g_view_w;
        g_front_head.biHeight = g_view_h;
        g_front_head.biPlanes = 1;
        g_front_head.biBitCount = 8;
        g_front_head.biCompression = BI_RGB;
        g_front_head.biSizeImage = (g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4;
        g_front_head.biXPelsPerMeter = 0;
        g_front_head.biYPelsPerMeter = 0;
        g_front_head.biClrUsed = 0;
        g_front_head.biClrImportant = 0;
        g_front_buffer = mem_alloc((g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4 + 0x428, "VmemDIB");
        g_lock = g_front_bmi = mem_lock(g_front_buffer);
        g_lock_pal = (WORD *)((BYTE *)g_front_bmi + 40);
        g_lock_bits = (BYTE *)g_front_bmi + 40 + 1024;
        g_front_bmi->bmiHeader = g_front_head;
        g_back_head.biSize = sizeof(BITMAPINFOHEADER);
        g_back_head.biWidth = g_view_w;
        g_back_head.biHeight = g_view_h;
        g_back_head.biPlanes = 1;
        g_back_head.biBitCount = 8;
        g_back_head.biCompression = BI_RGB;
        g_back_head.biSizeImage = (g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4;
        g_back_head.biXPelsPerMeter = 0;
        g_back_head.biYPelsPerMeter = 0;
        g_back_head.biClrUsed = 0;
        g_back_head.biClrImportant = 0;
        g_back_buffer = mem_alloc((g_view_w * 8 / 8 + 3) / 4 * g_view_h * 4 + 0x428, "VbufDIB");
        g_back_dib = g_back_bmi = mem_lock(g_back_buffer);
        g_back_pal = (WORD *)((BYTE *)g_back_bmi + 40);
        g_back_bits = (BYTE *)g_back_bmi + 40 + 1024;
        g_back_bmi->bmiHeader = g_back_head;
        for (i = 0; i < 16; i++)
            g_lock_pal[i] = i;
        for (; i < 256; i++)
            g_lock_pal[i] = 0;
        for (i = 0; i < 640 * 400; i++)
            g_lock_bits[i] = 0;
        mem_unlock(g_back_buffer);
        mem_unlock(g_front_buffer);
        menu = GetMenu(g_hwnd);
        for (i = 0; i < 8; i++) {
            if (g_sizes[i].w > g_screen_w || g_sizes[i].h > g_screen_h)
                EnableMenuItem(menu, 40000 + i, MF_GRAYED | MF_DISABLED);
        }
        EnableMenuItem(menu, 40030, MF_GRAYED | MF_DISABLED);
        g_size_id = 40002;
        ReleaseDC(g_hwnd, dc);
        InvalidateRect(g_hwnd, NULL, FALSE);
        break;
    }
    case WM_SIZE:
        g_window_w = LOWORD(lParam);
        g_window_h = HIWORD(lParam);
        if (g_sizes[g_size_id - 40000].w != g_window_w || g_sizes[g_size_id - 40000].h != g_window_h)
            g_size_id = 40008;
        InvalidateRect(hwnd, NULL, FALSE);
        break;
    case WM_PAINT:
        BeginPaint(hwnd, &ps);
        if (g_bpp > 8)
            SetPaletteEntries(g_hpal, 0, 16, (PALETTEENTRY *)g_pal_now);
        SelectPalette(ps.hdc, g_hpal, FALSE);
        RealizePalette(ps.hdc);
        g_lock = mem_lock(g_front_buffer);
        g_lock_bits = (BYTE *)g_lock + 40 + 1024;
        if (g_size_id != 40002)
            StretchDIBits(ps.hdc, 0, 0, g_window_w, g_window_h, 0, 0, g_view_w, g_view_h, g_lock_bits, g_lock, DIB_PAL_COLORS, SRCCOPY);
        else
            SetDIBitsToDevice(ps.hdc, 0, 0, g_view_w, g_view_h, 0, 0, 0, g_view_h, g_lock_bits, g_lock, DIB_PAL_COLORS);
        mem_unlock(g_front_buffer);
        EndPaint(g_hwnd, &ps);
        break;
    case WM_DISPLAYCHANGE: {
        HMENU menu;
        int   i;

        g_frame_h = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYMENU);
        g_screen_h = GetSystemMetrics(SM_CYSCREEN);
        g_screen_w = GetSystemMetrics(SM_CXSCREEN);
        menu = GetMenu(g_hwnd);
        for (i = 0; i < 8; i++) {
            if (g_sizes[i].w > g_screen_w || g_sizes[i].h > g_screen_h)
                EnableMenuItem(menu, 40000 + i, MF_GRAYED | MF_DISABLED);
            else
                EnableMenuItem(menu, 40000 + i, MF_ENABLED);
        }
        SendMessage(hwnd, WM_COMMAND, 40002, 0);
        break;
    }
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 40000:
        case 40001:
        case 40002:
        case 40003:
        case 40004:
        case 40005:
        case 40006:
        case 40007: {
            int w, h;

            if (g_size_id == LOWORD(wParam))
                break;
            w = g_sizes[LOWORD(wParam) - 40000].w;
            h = g_sizes[LOWORD(wParam) - 40000].h;
            if (g_screen_w >= w && g_screen_h >= h) {
                g_size_id = LOWORD(wParam);
                rect_set(&rc, 0, 0, w, h);
                AdjustWindowRect(&rc, g_wnd_style, TRUE);
                w = rc.right - rc.left;
                g_window_w = g_view_w;
                h = rc.bottom - rc.top;
                g_window_h = g_view_h;
                MoveWindow(g_hwnd, (g_screen_w - w) / 2, (g_screen_h - h) / 2, w, h, TRUE);
                InvalidateRect(g_hwnd, NULL, FALSE);
            } else {
                MessageBox(hwnd, "\202\261\202\314\203T\203C\203Y\202\311\202\315\225\317\215X\202\305\202\253\202\334\202\271\202\361", "\203T\203C\203Y\225\317\215X", MB_ICONHAND);
            }
            break;
        }
        case 40020:
            music = g_music_on;
            se = g_se_on;
            DialogBox(g_hinst, "MAX_DIALOG", hwnd, sound_dialog_proc);
            new_music = g_music_on;
            new_se = g_se_on;
            ini_write();
            if (music != g_music_on) {
                track = g_state.cd_no;
                g_music_on = music;
                cd_stop();
                g_music_on = new_music;
                cd_play(track);
            }
            if (se != g_se_on) {
                g_se_on = se;
                se_stop();
                g_se_on = new_se;
                if (g_state.se_loops != 1)
                    se_play(g_state.se_loops, g_state.se_param);
            }
            break;
        case 40030:
            if (g_mode == 4 && g_can_skip == 1)
                g_skip = 1;
            break;
        case 40040:
            MessageBox(hwnd, g_about, "Leaf Visual Novel Series Vol.1 \201u\216\264\201v", MB_ICONASTERISK);
            break;
        case 40050:
            if (MessageBox(hwnd, "\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H", "\217I\227\271\202\265\202\334\202\267", MB_ICONQUESTION | MB_OKCANCEL) == IDOK)
                game_exit(0);
            break;
        }
        break;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE) {
            if (MessageBox(hwnd, "\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H", "\217I\227\271\202\265\202\334\202\267", MB_ICONQUESTION | MB_OKCANCEL) == IDOK)
                game_exit(0);
        } else {
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
        break;
    case WM_TIMER:
        g_41BB10++;
        if (g_cd_wait > 0)
            g_cd_wait--;
        if (g_rand_used > 0)
            g_rand_used--;
        if (g_41BAEC > 0)
            g_41BAEC--;
        break;
    case WM_MOUSEMOVE:
        g_mouse_x = LOWORD(lParam);
        g_mouse_y = HIWORD(lParam);
        break;
    case WM_LBUTTONDOWN:
        g_input_flags |= 0x20;
        g_click_x = LOWORD(lParam);
        g_click_y = HIWORD(lParam);
        break;
    case WM_RBUTTONDOWN:
        g_input_flags |= 0x10;
        g_click_x = LOWORD(lParam);
        g_click_y = HIWORD(lParam);
        break;
    case WM_QUERYNEWPALETTE:
        dc = GetDC(hwnd);
        SelectPalette(dc, g_hpal, FALSE);
        if (RealizePalette(dc))
            InvalidateRect(g_hwnd, NULL, FALSE);
        ReleaseDC(g_hwnd, dc);
        break;
    case WM_PALETTECHANGED:
        if (LOWORD(hwnd) != LOWORD(wParam)) {
            dc = GetDC(hwnd);
            SelectPalette(dc, g_hpal, FALSE);
            if (RealizePalette(dc))
                UpdateColors(dc);
            ReleaseDC(g_hwnd, dc);
        }
        break;
    case MM_WOM_DONE:
        se_stop();
        break;
    case WM_USER:
        if (game_init() == 1)
            game_main();
    case WM_DESTROY:
        game_exit(0);
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}
