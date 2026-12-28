#include "match.h"

// SYMBOL 0x4047E0 cd_stop
// SYMBOL 0x40B4D0 handle_free
// SYMBOL 0x40B560 pump_messages
// SYMBOL 0x41BAE4 g_hwnd
// SYMBOL 0x41BCE8 g_cd_state
// SYMBOL 0x41BDC0 g_cd_dev
// SYMBOL 0x41BD38 g_cd_loop
// SYMBOL 0x418968 g_cd_mode
// SYMBOL 0x4189B0 g_se_playing
// SYMBOL 0x4189AF g_se_no
// SYMBOL 0x4189B2 g_se_loops
// SYMBOL 0x41BAE0 g_se_data
// SYMBOL 0x41BAFC g_se_size
// SYMBOL 0x41BCE0 g_se_on
// SYMBOL 0x4046A0 cd_play
// SYMBOL 0x4049F0 se_stop

extern int     g_cd_state, g_cd_mode;
extern MCIDEVICEID g_cd_dev;
extern WORD    g_cd_loop, g_se_on, g_se_loops;
extern BYTE    g_se_playing, g_se_no;
extern HGLOBAL g_se_data;
extern DWORD   g_se_size;

void cd_play(BYTE n);
void cd_stop(void);
void se_stop(void);

// SYMBOL 0x41896C g_wave
// SYMBOL 0x41BC70 g_wave_hdr
// SYMBOL 0x40B1B0 mem_unwire
// SYMBOL 0x409BA0 msg_icon
// SYMBOL 0x40A690 str_format
// SYMBOL 0x408620 pak_load
extern HWAVEOUT g_wave;
extern WAVEHDR  g_wave_hdr;
void    mem_unwire(HGLOBAL h);
void    msg_icon(BYTE n);
void    str_format(char *out, char *fmt, ...);
HGLOBAL pak_load(char *name, DWORD *size);

// FUNCTION 0x4045B0
void cd_close(void)
{
    MCI_GENERIC_PARMS p;
    MCI_GENERIC_PARMS *q;

    if (g_cd_state == 4) {
        p.dwCallback = (DWORD)g_hwnd;
        q = &p;
        mciSendCommand(g_cd_dev, MCI_STOP, MCI_NOTIFY, (DWORD)q);
        mciSendCommand(g_cd_dev, MCI_CLOSE, MCI_NOTIFY, (DWORD)q);
    }
}

// FUNCTION 0x4047C0
void cd_play_once(BYTE n)
{
    cd_play(n);
    g_cd_loop = 0;
}

// FUNCTION 0x404860
void cd_pause_mark(void)
{
    g_cd_mode = 2;
}

// FUNCTION 0x404870
void cd_stop2(void)
{
    cd_stop();
}

// FUNCTION 0x404AC0
void se_free(void)
{
    if (g_se_playing == 1)
        se_stop();
    if (g_se_data) {
        handle_free(&g_se_data);
        g_se_size = 0;
    }
    g_se_playing = 0;
    g_se_no = 0xFF;
}

// FUNCTION 0x404B00
void nop_404b00(void)
{
}

// FUNCTION 0x404B10
void nop_404b10(void)
{
}

// FUNCTION 0x404B20
void se_wait(void)
{
    if (g_se_on == 1) {
        if (g_se_loops == 0)
            se_stop();
        else
            while (g_se_playing)
                pump_messages();
    } else
        se_stop();
}

// FUNCTION 0x4049F0
void se_stop(void)
{
    if (g_se_playing == 1) {
        if (g_se_on == 1) {
            waveOutReset(g_wave);
            waveOutUnprepareHeader(g_wave, &g_wave_hdr, sizeof g_wave_hdr);
            waveOutClose(g_wave);
            mem_unwire(g_se_data);
        }
        g_se_playing = 0;
    }
}

// FUNCTION 0x404A50
void se_load(BYTE n)
{
    char name[64];

    if (g_se_playing == 1)
        se_stop();
    if (g_se_no != 0xFF)
        se_free();
    msg_icon(0xFF);
    g_se_no = n;
    str_format(name, "SZ_VD%02d.P16", n);
    g_se_data = pak_load(name, &g_se_size);
}
