/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBlendFadeBrightness target_02091460
#define HaltIfNotInitializedLocked target_020a4de4
#define WM_SetParentParameter target_0209f090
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


 SetBlendFadeBrightness();
 HaltIfNotInitializedLocked();
 target_0223fcd0();
 target_0223fd4c();
 target_0224241c();
 target_02242690();
 target_02244c20();
extern M2C_UNK target_022557c4;
extern u16 *target_022557c0;
extern void *target_022557bc;
s32 WM_SetParentParameter();
s32 target_020a0bb0();
s32 target_0223fe1c();
s32 target_0223feb8();
s32 target_02242414();
void target_0223e894();
void target_0223ee60();
void target_0223ef4c();
void target_0223fdb0();

void ov030_0223e834_usa_m2c(s32 arg0) {
    M2C_FIELD(target_022557bc, s8 *, 0x1A) = (s8) (M2C_FIELD(target_022557bc, s8 *, 0x1A) - 1);
    SetBlendFadeBrightness(0x04000050, M2C_FIELD(target_022557bc, s8 *, 0x1A));
    if ((s32) M2C_FIELD(target_022557bc, s8 *, 0x1A) > -0xC) {
        return;
    }
    target_02244c20(arg0, target_0223e894);
}

s32 ov030_0223f5a8_usa_m2c(void) {
    u16 var_r6;

    if (M2C_FIELD(target_022557c0, u16 *, 2) == 0) {
        return 0;
    }
    var_r6 = 1;
loop_3:
    if ((M2C_FIELD(target_022557c0, u16 *, 2) & (1 << var_r6)) && (target_020a0bb0(var_r6) == 0)) {
        return 0;
    }
    var_r6 += 1;
    if ((u32) var_r6 >= 0x10U) {
        return 1;
    }
    goto loop_3;
}

void ov030_0223ecd8_usa_m2c(s32 arg0, s32 arg1) {
    M2C_UNK sp4;
    s32 sp0;
    s32 temp_r0;
    s32 var_r2;
    s32 var_r8;

    temp_r0 = target_02242414();
    var_r8 = 0;
    if (temp_r0 <= 0) {
        return;
    }
    do {
        target_02242690(arg0, var_r8, &sp4, &sp0);
        if ((sp0 >= arg1) && (sp0 < 0xC0)) {
            var_r2 = 0;
        } else {
            var_r2 = 0x200;
        }
        target_0224241c(arg0, var_r8, var_r2, 0);
        var_r8 += 1;
    } while (var_r8 < temp_r0);
}

void ov030_0223fe80_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fd4c();
        target_0223fcd0(9);
        return;
    }
    if (target_0223feb8() != 0) {
        return;
    }
    target_0223fcd0(9);
}

void ov030_0223ee24_usa_m2c(s32 arg0) {
    M2C_FIELD(target_022557bc, u8 *, 0x1D) = (u8) (M2C_FIELD(target_022557bc, u8 *, 0x1D) + 1);
    if ((u32) M2C_FIELD(target_022557bc, u8 *, 0x1D) < 8U) {
        return;
    }
    target_02244c20(arg0, target_0223ee60);
}

void ov030_0223f71c_usa_m2c(void) {
    if ((M2C_FIELD(target_022557c0, u16 *, 0) == 4) && (M2C_FIELD(target_022557c0, u16 *, 2) == M2C_FIELD(target_022557c0, u16 *, 0xC))) {
        HaltIfNotInitializedLocked();
    }
}

void ov030_0223eef0_usa_m2c(s32 arg0) {
    M2C_FIELD(target_022557bc, s8 *, 0x1A) = (s8) (M2C_FIELD(target_022557bc, s8 *, 0x1A) + 1);
    SetBlendFadeBrightness(0x04000050, M2C_FIELD(target_022557bc, s8 *, 0x1A));
    if ((s32) M2C_FIELD(target_022557bc, s8 *, 0x1A) < 0) {
        return;
    }
    target_02244c20(arg0, target_0223ef4c);
}

void ov030_0223fdb0_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fd4c();
        target_0223fcd0(9);
        return;
    }
    if (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x13AC) != 0) {
        if (target_0223fe1c() != 0) {
            return;
        }
        target_0223fcd0(9);
        return;
    }
    if (target_0223feb8() != 0) {
        return;
    }
    target_0223fcd0(9);
}

s32 ov030_0223fd6c_usa_m2c(void) {
    target_0223fcd0(3);
    if (WM_SetParentParameter(target_0223fdb0, M2C_FIELD(&target_022557c4, s32 *, 4)) == 2) {
        return 1;
    }
    target_0223fd4c();
    target_0223fcd0(9);
    return 0;
}

void ov030_0223fc94_usa_m2c(u16 *arg0) {
    M2C_FIELD(&target_022557c4, u16 **, 4) = arg0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(M2C_FIELD(&target_022557c4, u16 **, 4), s32 *, 0x13A8) = 0;
    M2C_FIELD(M2C_FIELD(&target_022557c4, u16 **, 4), s32 *, 0x13AC) = 0;
    M2C_FIELD(M2C_FIELD(&target_022557c4, u16 **, 4), s32 *, 0x13B0) = 0;
}

void ov030_0223fd4c_usa_m2c(s32 arg0) {
    if ((u32) (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40) - 9) > 1U) {
        M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x54) = arg0;
    }
}

