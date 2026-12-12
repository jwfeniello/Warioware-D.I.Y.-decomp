/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceTransferWhenIdle ov005_021ea154_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferSelectionDialog_021ea6ac ov005_021ea6ac_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define IsTransferPanelTransitionComplete target_021fafc0
#define IsTransferIdleFlagClear target_0220286c
#define GetMessageString target_0200c3cc
#define StartTransferTransitionWithSound target_021faf08
#define SetTransferDialogText target_021fc71c
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferWidgetAnimations target_022025a8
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
extern M2C_UNK target_02205ba8;
extern M2C_UNK target_02205be8;
extern s32 target_021a2760;
s32 IsTransferPanelTransitionComplete();
s32 IsTransferIdleFlagClear();
s8 * GetMessageString();
void StartTransferTransitionWithSound();
void SetTransferDialogText();
void RefreshTransferPanelEntrySprites();
void SetTransferWidgetAnimations();

void AdvanceTransferWhenIdle(void *arg0) {
    if (IsTransferPanelTransitionComplete() == 0) {
        return;
    }
    if (IsTransferIdleFlagClear(arg0) == 0) {
        return;
    }
    StartTransferTransitionWithSound(arg0, M2C_FIELD(&target_02205be8, const Copy2 *, 0x0));
}

void ShowTransferSelectionDialog_021ea6ac(void *arg0, void *arg1) {
    s32 var_r4;
    u32 temp_r0;
    u32 var_r1;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x25EC);
    var_r1 = 0;
    var_r4 = 0;
    switch (temp_r0) {
    default:
        break;
    case 0:
        var_r4 = 0x70030;
        break;
    case 1:
        var_r4 = 0x70033;
        break;
    case 2:
        var_r4 = 0x70031;
        var_r1 = 2;
        break;
    case 3:
        var_r4 = 0x70032;
        var_r1 = 2;
        break;
    }
    SetTransferWidgetAnimations(arg0, var_r1);
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, var_r4), 0);
    RefreshTransferPanelEntrySprites(arg0, arg1, M2C_FIELD(&target_02205ba8, const Copy2 *, 0x0));
}

