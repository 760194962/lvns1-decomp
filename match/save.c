#include "match.h"

// SYMBOL 0x40B5D0 random_byte
// SYMBOL 0x418A2E g_log_count
// SYMBOL 0x418A32 g_log
// SYMBOL 0x4189AA g_scn_no

typedef struct { BYTE scn, msg; } LogEntry;

extern WORD     g_log_count;
extern LogEntry g_log[2000];
extern BYTE     g_scn_no;

BYTE random_byte(int lo);

#define SAVE_SIZE 4180u

typedef struct {
    BYTE a[70];
    WORD sum;
    BYTE b[4107];
    BYTE key;
} Save;

// FUNCTION 0x403D00
void log_add(BYTE msg)
{
    if (g_log_count == 0 || g_log[g_log_count - 1].scn != g_scn_no || g_log[g_log_count - 1].msg != msg) {
        if (g_log_count < 2000) {
            g_log[g_log_count].scn = g_scn_no;
            g_log[g_log_count].msg = msg;
            g_log_count++;
        }
    }
}

// FUNCTION 0x408110
void save_encode(Save *s)
{
    BYTE *p; WORD sum; BYTE k; short i;

    s->key = 0;
    s->sum = 0;
    sum = 0;
    p = (BYTE *)s;
    for (i = 0; i < SAVE_SIZE; i++)
        sum += *p++;
    s->sum = sum;
    p = (BYTE *)s;
    k = random_byte(1);
    for (i = 0; i < SAVE_SIZE; i++) {
        *p++ += k;
        k -= 0x57;
    }
}

// FUNCTION 0x408170
int save_decode(Save *s)
{
    BYTE *p; BYTE k; WORD want, sum; short i;

    k = s->key;
    p = (BYTE *)s + SAVE_SIZE;
    for (i = 0; i < SAVE_SIZE; i++) {
        p--; *p -= k;
        k += 0x57;
    }
    want = s->sum;
    s->key = 0;
    s->sum = 0;
    sum = 0;
    p = (BYTE *)s;
    for (i = 0; i < SAVE_SIZE; i++)
        sum += *p++;
    sum -= want;
    return sum == 0;
}

// FUNCTION 0x405ED0
void parse_2digits(BYTE *s, WORD *out)
{
    WORD c;

    c = *s++;
    if (c >= '0' && c <= '9')
        c -= '0';
    else
        c = 0;
    *out = c * 10;
    c = *s++;
    if (c >= '0' && c <= '9')
        c -= '0';
    else
        c = 0;
    *out = c + *out;
}
