/* Scene transitions: 402A90 clears the picture, 408980 brings the new one in */
#include "match.h"
#include "state.h"

// SYMBOL 0x418980 g_state
// SYMBOL 0x41BDC4 g_skip
// SYMBOL 0x41BC60 g_low
// SYMBOL 0x41BAF8 g_front_buffer
// SYMBOL 0x41BDA4 g_back_buffer
// SYMBOL 0x402BB0 out_2
// SYMBOL 0x402F60 out_3
// SYMBOL 0x403160 out_4
// SYMBOL 0x403350 out_5
// SYMBOL 0x403580 out_8
// SYMBOL 0x4036A0 out_9
// SYMBOL 0x4037F0 out_10
// SYMBOL 0x402B70 scene_clear
// SYMBOL 0x403520 scene_clear_a
// SYMBOL 0x403550 scene_clear_b
// SYMBOL 0x4039C0 scene_clear_now
// SYMBOL 0x403A00 scene_clear2
// SYMBOL 0x408A30 trans_cut_fade
// SYMBOL 0x408A70 in_2
// SYMBOL 0x408E50 in_3
// SYMBOL 0x409060 in_4
// SYMBOL 0x4092D0 in_5
// SYMBOL 0x409500 trans_in_a
// SYMBOL 0x409510 trans_in_b
// SYMBOL 0x409520 in_8
// SYMBOL 0x409650 in_9
// SYMBOL 0x4097C0 in_10
// SYMBOL 0x409980 trans_in_11
// SYMBOL 0x4099B0 trans_in_a2
// SYMBOL 0x40A5A0 pal_apply
// SYMBOL 0x40BD60 tick_now
// SYMBOL 0x40BD70 wait_since
// SYMBOL 0x40B990 buffer_clear
// SYMBOL 0x40BEB0 present_all

extern WORD g_low;

void scene_clear(void), scene_clear_a(void), scene_clear_b(void), scene_clear_now(void), scene_clear2(void);
void out_2(void), out_3(void), out_4(void), out_5(void), out_8(void), out_9(void), out_10(void), out_11(void);
void in_2(void), in_3(void), in_4(void), in_5(void), in_8(void), in_9(void), in_10(void), in_11(void);
void trans_cut_fade(void), trans_in_a(void), trans_in_b(void), trans_in_11(void), trans_in_a2(void);
void  pal_apply(void);
DWORD tick_now(void);
void  wait_since(DWORD t, short n);
void  buffer_clear(HGLOBAL h);
void  present_all(RECT *r);

extern int ctx_trans_out_0,ctx_trans_out_1,ctx_trans_out_2,ctx_trans_out_3,ctx_trans_out_4,ctx_trans_out_5,ctx_trans_out_6,ctx_trans_out_7,ctx_trans_out_8,ctx_trans_out_9,ctx_trans_out_10,ctx_trans_out_11,ctx_trans_out_12,ctx_trans_out_13;
// FUNCTION 0x402A90
void trans_out(short n)
{
    if (g_skip == 1)
        n = 11;
    if (g_low == 1)
        n = 0;
    switch (n) {
    default:
        scene_clear();
        break;
    case 0:
        scene_clear();
        break;
    case 1:
        out_2();
        break;
    case 2:
        out_3();
        break;
    case 3:
        out_4();
        break;
    case 4:
        out_5();
        break;
    case 5:
        scene_clear_a();
        break;
    case 6:
        scene_clear_b();
        break;
    case 7:
        out_8();
        break;
    case 8:
        out_9();
        break;
    case 9:
        out_10();
        break;
    case 10:
        out_11();
        break;
    case 11:
        scene_clear_now();
        break;
    case 12:
        scene_clear2();
        break;
    }
    g_state.cg_no = g_state.a56 = g_state.a54 = 0xFF;
}

// FUNCTION 0x403910
void out_11(void)
{
    BYTE *dst;
    DWORD t;
    int   i;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    for (i = 0; i < 16; i++) {
        t = tick_now();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            add edi, i
            xor eax, eax
            mov ecx, 16000
        dot:
            stosb
            add edi, 15
            loop dot
            popad
            popfd
        }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unlock(g_front_buffer);
    buffer_clear(g_back_buffer);
    g_state.chr_r = g_state.chr_c = g_state.chr_l = 0xFF;
}

extern int ctx_trans_in_0;
// FUNCTION 0x408980
void trans_in(short n)
{
    if (g_skip == 1)
        n = 11;
    if (g_low == 1)
        n = 0;
    switch (n) {
    default:
        trans_cut_fade();
        break;
    case 0:
        trans_cut_fade();
        break;
    case 1:
        in_2();
        break;
    case 2:
        in_3();
        break;
    case 3:
        in_4();
        break;
    case 4:
        in_5();
        break;
    case 5:
        trans_in_a();
        break;
    case 6:
        trans_in_b();
        break;
    case 7:
        in_8();
        break;
    case 8:
        in_9();
        break;
    case 9:
        in_10();
        break;
    case 10:
        in_11();
        break;
    case 11:
        trans_in_11();
        break;
    case 12:
        trans_in_a2();
        break;
    }
}

// FUNCTION 0x4098D0
void in_11(void)
{
    BYTE *dst, *src;
    DWORD t;
    int   i;

    pal_apply();
    dst = (BYTE *)mem_lock(g_front_buffer) + 0x428;
    src = (BYTE *)mem_lock(g_back_buffer) + 0x428;
    for (i = 0; i < 16; i++) {
        t = tick_now();
        __asm {
            pushfd
            pushad
            cld
            mov edi, dst
            mov esi, src
            add edi, i
            add esi, i
            mov ecx, 16000
        dot:
            movsb
            add edi, 15
            add esi, 15
            loop dot
            popad
            popfd
        }
        present_all(0);
        wait_since(t, 1);
    }
    mem_unlock(g_front_buffer);
    mem_unlock(g_back_buffer);
}
