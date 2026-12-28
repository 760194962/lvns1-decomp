#include "match.h"
#include "state.h"

// SYMBOL 0x418980 g_state

// FUNCTION 0x403D00
void log_add(BYTE msg)
{
    if (g_state.log_count == 0 || g_state.log[g_state.log_count - 1].scn != g_state.scn_no
        || g_state.log[g_state.log_count - 1].msg != msg) {
        if (g_state.log_count < 2000) {
            g_state.log[g_state.log_count].scn = g_state.scn_no;
            g_state.log[g_state.log_count].msg = msg;
            g_state.log_count++;
        }
    }
}
