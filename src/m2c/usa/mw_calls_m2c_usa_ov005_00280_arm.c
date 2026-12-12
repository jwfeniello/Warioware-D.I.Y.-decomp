/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferPromptIfReady ov005_021ecc98_usa_m2c
#define SetTransferSlotEnabled target_0220185c
#define ResetTransferWidgetsAndRefresh target_021ff318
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


 SetTransferSlotEnabled();
extern s32 target_021a2b84;
s32 ResetTransferWidgetsAndRefresh();

void UpdateTransferPromptIfReady(void *arg0, s32 arg1) {
    M2C_UNK var_r2;

    if (ResetTransferWidgetsAndRefresh(arg0, arg1, 0) == 0) {
        return;
    }
    if ((s32) target_021a2b84 >= 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    SetTransferSlotEnabled(arg0, 2, var_r2, 0);
}

