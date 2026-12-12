/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferModePrompt_Slot22 ov005_021f1e04_usa_point_update
#define gNoCallback target_020bfc00
#define RestartControlAnimation target_0200f274
#define SetTransferSlotEnabled target_0220185c
#define ShowTransferModeIndicator target_0220356c
#define SetTransferPromptCallback target_021fc004_a2268080218
#define ConfigureTransferTransition target_0220276c_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205598;
void RestartControlAnimation(void *, u16);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void ShowTransferModeIndicator(void *, s32, s32);

void ShowTransferModePrompt_Slot22(void *arg0) {
    extern void SetTransferPromptCallback(void *, s32, Copy2);
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_c;
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r2;
    void *var_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x25E0) > 0) {
        SetTransferSlotEnabled(arg0, 0x16, 0, 0);
        var_r3 = arg0;
        if (arg0 != NULL) {
            var_r3 = arg0 + 0x38;
        }
        M2C_FIELD(arg0, void **, 0x2684) = var_r3;
        RestartControlAnimation(arg0 + 0x262C, 8U);
        {
            struct Point { s32 x, y; } point;
            point.x = M2C_FIELD(&target_02204fa0, s32 *, 0x750);
            point.y = M2C_FIELD(&target_02204fa0, s32 *, 0x754) - 0x70;
            *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x26E0)) = point;
        }
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
        return;
    }
    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205598, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    ShowTransferModeIndicator(arg0, 0, 0);
}
