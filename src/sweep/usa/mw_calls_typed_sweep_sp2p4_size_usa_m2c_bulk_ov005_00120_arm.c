/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferButtonDialog ov005_021e68d8_usa_m2c_bulk_sweep_sp2p4_value_0_s
#define SetTransferSlotEnabled target_0220185c
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferDialogText target_021fc71c
#define SetTransferSelectionAnimation target_021fce78
#define SetTransferSelectionControlVisibility target_02201cac
#define StartTransferPromptAnimation target_02202800
#define GetMessageString target_0200c3cc
#define ConfigureSceneCallbacks_021e6860 target_021e6860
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
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferDialogText();
M2C_UNK target_021fcbf4();
M2C_UNK SetTransferSelectionAnimation();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK SetTransferSelectionControlVisibility();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02205668;
s32 GetMessageString();
void ConfigureSceneCallbacks_021e6860();

void ShowTransferButtonDialog(void *arg0) {
    extern const Copy2 target_020bfc00_a902;
    extern const Copy2 target_02205668_a902;
    s32 var_r1;

    StartTransferPromptAnimation(arg0, target_020bfc00_a902);
    SetTransferSlotEnabled(arg0, 1, 1, 1);
    SetTransferSlotEnabled(arg0, 3, 1, 1);
    SetTransferSlotEnabled(arg0, 4, 1, 1);
    if (M2C_FIELD(arg0, u8 *, 0x25A8) != 0) {
        SetTransferPanelCallback(arg0, target_02205668_a902, 0);
        return;
    }
    ConfigureSceneCallbacks_021e6860(arg0);
    target_021fcbf4(arg0, 0, M2C_FIELD(arg0, u8 *, 0x25AA), M2C_FIELD(arg0, s32 *, 0x25D0), M2C_FIELD(arg0, s32 *, 0x25D4));
    SetTransferSelectionAnimation(arg0, M2C_FIELD(arg0, s32 *, 0x25CC), 0, 0);
    SetTransferSelectionControlVisibility(arg0, 0, 1);
    if (M2C_FIELD(arg0, u8 *, 0x25AA) != 0) {
        var_r1 = 0x7000D;
    } else {
        var_r1 = 0x7000E;
    }
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, var_r1), 0);
}

