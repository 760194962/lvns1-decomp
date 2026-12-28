/* Everything that goes into a save file: 4180 bytes at 0x418980. */
typedef struct { BYTE scn, msg; } LogEntry;

typedef struct {
    BYTE     a0[42];
    BYTE     scn_no;            /* 0x4189AA */
    BYTE     a43;
    WORD     a44;               /* 0x4189AC */
    BYTE     cd_no;             /* 0x4189AE */
    BYTE     se_no;
    BYTE     se_playing;
    BYTE     a49;
    WORD     se_loops;          /* 0x4189B2 */
    WORD     se_param;
    BYTE     a54;
    BYTE     bg_no;             /* 0x4189B7 */
    BYTE     a56;
    BYTE     cg_no;             /* 0x4189B9 */
    BYTE     chr_count;
    BYTE     chr_r, chr_c, chr_l;   /* 0x4189BB */
    BYTE     chr_list[8];       /* 0x4189BE: pictures in g_chr_image */
    WORD     sum;               /* 0x4189C6 */
    BYTE     flags[90];         /* 0x4189C8 */
    WORD     text_off;          /* 0x418A22: where the text on screen starts in the scenario */
    WORD     menu_x, menu_y;    /* 0x418A24 */
    WORD     col, shadow;       /* 0x418A28 */
    BYTE     a172[2];
    WORD     log_count;         /* 0x418A2E */
    WORD     a176;
    LogEntry log[2000];         /* 0x418A32 */
    BYTE     a4178;             /* 0x4199D2 */
    BYTE     key;
} State;

extern State g_state;           /* 0x418980 */
