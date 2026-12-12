/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferModePrompt_Slot11 ov005_021e414c_usa_point_update
#define RestartControlAnimation target_0200f274
#define SetTransferSlotEnabled target_0220185c
#define ShowTransferModeIndicator target_0220356c
#define SetTransferPromptCallback target_021fc004_a2268080218
#define ConfigureTransferTransition target_0220276c_a1051944562
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
#define InitScene_021e1134 target_021e1134
#define DrawTransferMessageText target_021e452c
#define ShowTransferModePanel target_021e4690
#define OpenMenuResultDialog target_021e4ba4
#define OpenTransferSelectionPanel target_021ea204
#define LoadTransferScreenAssets target_021ef884
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPanelCallback target_021fbcd8
#define HideTransferPromptAndRestart target_021fbd50
#define SetTransferDialogText target_021fc71c
#define RefreshTransferPanelEntrySprites target_02201b00
#define HideTransferPanelControls3 target_02201c78
#define HideTransferPanelControls4 target_02202574
#define StartTransferPromptAnimation target_02202800
#define LoadTransferRecordData target_02202a90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022057b8;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206150;
extern M2C_UNK target_02206188;
extern M2C_UNK target_02206198;
extern M2C_UNK target_02206238;
extern s32 target_020c0b78;
extern s32 target_021a2760;
extern s32 target_021a2d24;
s8 * GetMessageString(M2C_UNK *, s32);
void SetControlVisibility(void *, s32);
void RestartControlAnimation(void *, u16);
void InitScene_021e1134(void *);
void DrawTransferMessageText(void *, s32, s32);
void ShowTransferModePanel(void *, s32, s32, s32);
void OpenMenuResultDialog(void *);
void OpenTransferSelectionPanel(void *);
void LoadTransferScreenAssets(void *, s32, s32);
void ShowTransferModePanelLayout(void *, u32);
void SetTransferPanelCallback(void *, s8, s32, s32);
void HideTransferPromptAndRestart(void *, s32, u8, s32, s32);
void target_021fc004(void *, s32, s32, s32);
void SetTransferDialogText(void *, s8 *, s32);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void RefreshTransferPanelEntrySprites(void *, void *, s32, s32);
void HideTransferPanelControls3(void *);
void HideTransferPanelControls4(void *);
void target_0220276c(void *, s32, u8, u8, s32);
void StartTransferPromptAnimation(void *, s32, s32);
void LoadTransferRecordData(void *, s32, s32);
void ShowTransferModeIndicator(void *, s32, s32);

void ShowTransferModePrompt_Slot11(void *arg0) {
    extern void SetTransferPromptCallback(void *, s32, Copy2);
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_c;
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r2;
    void *var_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x25E0) > 0) {
        SetTransferSlotEnabled(arg0, 0xB, 0, 0);
        var_r3 = arg0;
        if (arg0 != NULL) {
            var_r3 = arg0 + 0x38;
        }
        M2C_FIELD(arg0, void **, 0x2684) = var_r3;
        RestartControlAnimation(arg0 + 0x262C, 8U);
        {
            struct Point { s32 x, y; } point;
            point.x = M2C_FIELD(&target_02204fa0, s32 *, 0x2B0);
            point.y = M2C_FIELD(&target_02204fa0, s32 *, 0x2B4) - 0x70;
            *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x26E0)) = point;
        }
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
        return;
    }
    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02206198, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    ShowTransferModeIndicator(arg0, 0, 1);
}
