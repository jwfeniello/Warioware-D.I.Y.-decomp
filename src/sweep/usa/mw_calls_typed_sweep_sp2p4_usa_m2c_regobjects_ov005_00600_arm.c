/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseTransferPromptAfterDelay ov005_021fc480_usa_m2c_regobjects_sweep_sp2p4_registers_open
#define HideTransferPromptControls target_020387d4
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define SetTransferPromptCallback target_021fc004_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK HideTransferPromptControls();
extern M2C_UNK gNoCallback;
s32 MarkTransferPromptRequestAndCheckIdle();

void CloseTransferPromptAfterDelay(void *arg0) {
    extern void SetTransferPromptCallback();
    if (MarkTransferPromptRequestAndCheckIdle() == 0) {
        return;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2534) < 0x3C) {
        return;
    }
    HideTransferPromptControls(arg0);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

