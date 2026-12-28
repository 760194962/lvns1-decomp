/* Runs a menu: draws the items, follows the mouse, returns the choice */
#include "match.h"
#include "state.h"

// SYMBOL 0x418980 g_state
// SYMBOL 0x4188D8 g_mouse_x
// SYMBOL 0x4188DA g_mouse_y
// SYMBOL 0x41BAF4 g_mode
// SYMBOL 0x41BB02 g_msg_end
// SYMBOL 0x41BB08 g_pal_shown

extern WORD g_window_w, g_window_h, g_view_w, g_view_h, g_mouse_x, g_mouse_y, g_input_flags, g_mode, g_msg_end;
extern BYTE g_pal_shown;

BYTE *script_run(short x, short y, BYTE *text, WORD col, int a, int b, int c);
void  rect_set(RECT *r, int x0, int y0, int x1, int y1);
void  rect_copy(RECT *d, RECT *s);
void  rect_union(RECT *d, RECT *s);
void  present_all(RECT *r);
void  pal_dim_in(void);
void  mouse_move(WORD x, WORD y);
void  input_clear(void);
void  rclick_menu(void);
void  msg_redraw(BYTE *end);

#define SCALE_X(v) ((v) * g_window_w / g_view_w)
#define SCALE_Y(v) ((v) * g_window_h / g_view_h)

// FUNCTION 0x40C470
short menu_run(BYTE **items, short n, BYTE *enable, short def, short cancel, short game)
{
    short pos[12][2];
    RECT  rc[12];
    char  first;
    short i, cur;
    WORD  x, y, color;

    first = 1;
    if (n > 12)
        n = 12;
    cur = def;
    for (;;) {
        if (first) {
            for (i = 0; i < n; i++) {
                rect_set(&g_dirty_rect, 640, 400, 0, 0);
                if (enable[i])
                    color = cur == i ? 15 : 4;
                else
                    color = 4;
                pos[i][0] = g_state.menu_x;
                pos[i][1] = g_state.menu_y;
                script_run(g_state.menu_x, pos[i][1], items[i], color, 0, 0, 0);
                rect_copy(&rc[i], &g_dirty_rect);
                g_state.menu_y += 4;
            }
            first = 0;
            for (i = 0; i < n; i++)
                rect_union(&g_dirty_rect, &rc[i]);
            present_all(&g_dirty_rect);
            if (g_pal_shown == 0)
                pal_dim_in();
        }
        if (cur != def) {
            rect_set(&g_dirty_rect, 640, 400, 0, 0);
            if (def >= 0)
                script_run(pos[def][0], pos[def][1], items[def], 4, 0, 0, 0);
            if (cur >= 0) {
                color = enable[cur] ? 15 : 4;
                script_run(pos[cur][0], pos[cur][1], items[cur], color, 0, 0, 0);
            }
            present_all(&g_dirty_rect);
        }
        def = cur;
        cur = -1;
        for (i = 0; i < n; i++) {
            if (SCALE_X(rc[i].left) <= g_mouse_x && SCALE_X(rc[i].right) >= g_mouse_x && SCALE_Y(rc[i].top) <= g_mouse_y && SCALE_Y(rc[i].bottom) >= g_mouse_y) {
                cur = i;
                break;
            }
        }
        if (g_input_flags & 9) {
            if (cur == -1)
                cur = n - 1;
            else {
                cur += n - 1;
                if (cur >= n)
                    cur -= n;
            }
            x = SCALE_X((WORD)((rc[cur].right + rc[cur].left) / 2));
            y = SCALE_Y((WORD)((rc[cur].top + rc[cur].bottom) / 2));
            mouse_move(x, y);
        } else if (g_input_flags & 6) {
            if (cur == -1)
                cur = 0;
            else {
                cur++;
                if (cur >= n)
                    cur -= n;
            }
            x = SCALE_X((WORD)((rc[cur].right + rc[cur].left) / 2));
            y = SCALE_Y((WORD)((rc[cur].top + rc[cur].bottom) / 2));
            mouse_move(x, y);
        }
        if (g_input_flags & 0x10) {
            input_clear();
            if (game && g_mode == 4) {
                rclick_menu();
                if (g_msg_end) {
                    cur = -1;
                    break;
                }
                msg_redraw(items[0]);
                g_state.menu_y += 12;
                present_all(&g_dirty_rect);
                first = 1;
            }
            if (cancel) {
                cur = -1;
                break;
            }
        } else if (g_input_flags & 0x20) {
            input_clear();
            if (cur != -1 && enable[cur]) {
                script_run(pos[cur][0], pos[cur][1], items[cur], 15, 0, 0, 0);
                present_all(&g_dirty_rect);
                break;
            }
        }
        pump_messages();
    }
    return cur;
}
