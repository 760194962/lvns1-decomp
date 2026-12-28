#include "match.h"
#include "state.h"

// SYMBOL 0x4047E0 cd_stop
// SYMBOL 0x40A690 str_format
// SYMBOL 0x41BAE4 g_hwnd
// SYMBOL 0x41BCE8 g_cd_state
// SYMBOL 0x41BDC0 g_cd_dev
// SYMBOL 0x41BD38 g_cd_loop
// SYMBOL 0x418968 g_cd_mode
// SYMBOL 0x4188CC g_music_on
// SYMBOL 0x418980 g_state
// SYMBOL 0x41BDCA g_cd_wait
// SYMBOL 0x413B28 g_cd_tracks
// SYMBOL 0x4135F0 g_str_cd_err
// SYMBOL 0x4135F4 g_str_cd_busy

extern int   g_cd_mode, g_cd_state;
extern MCIDEVICEID g_cd_dev;
extern WORD  g_cd_loop, g_music_on, g_cd_wait;
extern BYTE  g_cd_tracks[];
extern char *g_str_cd_err, *g_str_cd_busy;

void cd_play(BYTE n);
void cd_stop(void);
void str_format(char *out, char *fmt, ...);

// FUNCTION 0x404480
void cd_open(int quiet)
{
    MCI_OPEN_PARMS op;
    MCI_SET_PARMS  set;
    char           buf[256];
    DWORD          err;

    if (!quiet)
        g_state.cd_no = 0xFF;
    g_cd_state = 4;
    g_cd_mode = 0;
    op.lpstrDeviceType = "cdaudio";
    g_cd_loop = 1;
    op.dwCallback = (DWORD)g_hwnd;
    err = mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_NOTIFY, (DWORD)&op);
    if (err) {
        g_cd_dev = 0;
        g_cd_state = 0;
        if (!quiet) {
            if (err == 265 || err == 291)
                str_format(buf, "%s%s", g_str_cd_err, g_str_cd_busy);
            else
                str_format(buf, g_str_cd_err);
            MessageBox(g_hwnd, buf, "\203f\203o\203C\203X\202\252\203I\201[\203v\203\223\202\305\202\253\202\334\202\271\202\361\201B", MB_ICONHAND);  /* デバイスがオープンできません。 */
        }
        return;
    }
    g_cd_dev = op.wDeviceID;
    if (g_cd_state == 4) {
        set.dwTimeFormat = MCI_FORMAT_TMSF;
        set.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_dev, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set);
    }
}

// FUNCTION 0x4045B0
void cd_close(void)
{
    short unused2[7];
    MCI_GENERIC_PARMS gp;
    double unused;

    if (g_cd_state != 4)
        return;
    {
        gp.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_dev, MCI_STOP, MCI_NOTIFY, (DWORD)&gp);
        mciSendCommand(g_cd_dev, MCI_CLOSE, MCI_NOTIFY, (DWORD)&gp);
    }
}

// FUNCTION 0x404600
void cd_poll(void)
{
    MCI_STATUS_PARMS st;
    BYTE             n;

    if (g_music_on && g_cd_state == 4 && g_state.cd_no != 0xFF && g_cd_loop == 1 && g_cd_mode == 1
        && g_cd_wait == 0) {
        st.dwItem = MCI_STATUS_MODE;
        st.dwCallback = (DWORD)g_hwnd;
        mciSendCommand(g_cd_dev, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)&st);
        if (st.dwReturn == MCI_MODE_STOP) {
            n = g_state.cd_no;
            cd_stop();
            cd_play(n);
        }
        g_cd_wait = 10;
    }
}

// FUNCTION 0x4046A0
void cd_play(BYTE n)
{
    MCI_PLAY_PARMS p;
    BYTE           track;

    if (n == 0xFF)
        return;
    if (n == g_state.cd_no && g_cd_mode == 1)
        return;
    if (!g_music_on) {
        g_state.cd_no = n;
        g_cd_mode = 1;
        g_cd_loop = 1;
        return;
    }
    if (g_cd_state == 0)
        cd_open(1);
    if (g_cd_state != 4) {
        g_state.cd_no = n;
        g_cd_mode = 1;
        g_cd_loop = 1;
        return;
    }
    if (g_cd_mode == 1)
        cd_stop();
    g_state.cd_no = n;
    track = g_cd_tracks[n] + 1;
    p.dwCallback = (DWORD)g_hwnd;
    p.dwFrom = track + 1;
    p.dwTo = track + 2;
    if (!mciSendCommand(g_cd_dev, MCI_PLAY, MCI_NOTIFY | MCI_FROM | MCI_TO, (DWORD)&p))
        g_cd_mode = 1;
    g_cd_wait = 10;
    if (n == 0 || n == 14 || n == 23 || n == 24)
        g_cd_loop = 0;
    else
        g_cd_loop = 1;
}
