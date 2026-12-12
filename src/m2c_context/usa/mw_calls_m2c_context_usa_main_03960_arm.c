/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSoundStatusLocked main_0209681c_usa_context
#define SendSoundCommand1B main_02096100_usa_context
#define SendSoundCommand1E main_02096194_usa_context
#define SendSoundCommand1F main_020961b4_usa_context
#define SendSoundCommand1A main_020960e0_usa_context
#define SendSoundCommand20_020961d4 main_020961d4_usa_context
#define IsTickBeforeCurrent main_02096848_usa_context
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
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


 SetIrqDisableBit();
 target_020962ac();
extern M2C_UNK *target_021d4a20;
extern s32 DisableIrq();

s32 GetSoundStatusLocked(void) {
    s32 temp_r0;
    s32 var_r4;

    temp_r0 = DisableIrq();
    if (M2C_FIELD(&target_021d4a20, s32 *, 8) == 0) {
        var_r4 = M2C_FIELD(&target_021d4a20, s32 *, 4);
    } else {
        var_r4 = M2C_FIELD(&target_021d4a20, s32 *, 0x20);
    }
    SetIrqDisableBit(temp_r0);
    return var_r4;
}

void SendSoundCommand1B(s32 arg0, s32 arg1) {
    target_020962ac(0x1B, arg0, arg1, 0U, 0);
}

void SendSoundCommand1E(s32 arg0, s32 arg1) {
    target_020962ac(0x1E, arg0, arg1, 0U, 0);
}

void SendSoundCommand1F(s32 arg0, s32 arg1) {
    target_020962ac(0x1F, arg0, arg1, 0U, 0);
}

void SendSoundCommand1A(s32 arg0, s32 arg1) {
    target_020962ac(0x1A, arg0, arg1, 0U, 0);
}

void SendSoundCommand20_020961d4(s32 arg0, s32 arg1) {
    target_020962ac(0x20, arg0, arg1, 0U, 0);
}

s32 IsTickBeforeCurrent(u32 arg0) {
    s32 temp_r0;
    s32 var_r4;

    temp_r0 = DisableIrq();
    if (arg0 > (u32) M2C_FIELD(&target_021d4a20, u32 *, 4)) {
        if ((u32) (arg0 - M2C_FIELD(&target_021d4a20, u32 *, 4)) < 0x80000000U) {
            var_r4 = 0;
        } else {
            var_r4 = 1;
        }
    } else if ((u32) (M2C_FIELD(&target_021d4a20, u32 *, 4) - arg0) < 0x80000000U) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    SetIrqDisableBit(temp_r0);
    return var_r4;
}

