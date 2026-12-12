/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawDateTimeSprites main_020419f4_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define LayoutKeyboardTextControls main_020422a8_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define SetTextPositionOffset main_020424a0_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetDateTimeFields target_0200131c
#define LoadKeyboardTilemap target_02040c48
#define SetKeyboardButtonsVisible target_02042388
#define SetEntryPointFromTableA target_020423c8
#define GetTextControlPos220 target_02042420
#define GetTextControlPos224 target_0204246c
#define GetTextControlPos22C target_020424b8
#define GetTextControlPos230 target_020424ec
#define SetRecordCoordinates target_02042520
#define SetMenuSpritePosition target_02042568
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
extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
s32 RuntimeU32Div(s32, s32);
void GetDateTimeFields(s32, s32 *, s32 *, s32 *, s32 *);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void LoadKeyboardTilemap(void *);
void SetKeyboardButtonsVisible(void *, s32);
void SetEntryPointFromTableA(void *);
void GetTextControlPos220(void *, void *);
void GetTextControlPos224(void *, void *);
void GetTextControlPos22C(void *, void *);
void GetTextControlPos230(void *, void *);
void SetRecordCoordinates(void *, s32, void *);
void SetMenuSpritePosition(void *, s32, void *);

void DrawDateTimeSprites(void *arg0, void *arg1, s32 arg2, u8 arg3, u8 arg4) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 var_r1;
    s32 var_r1_2;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r0_3;
    void *temp_r0_4;
    void *temp_r6;
    void *temp_r6_2;

    if (arg1 != NULL) {
        sp10 = 0;
        sp4 = 0;
        spC = 1;
        sp8 = 1;
        GetDateTimeFields(arg2, &sp10, &spC, &sp8, &sp4);
        temp_r0 = M2C_FIELD(arg1, void **, 0);
        if (temp_r0 != NULL) {
            SetControlVisibility(temp_r0, 1);
            SetEntryAnimation(M2C_FIELD(arg1, void **, 0), (s32) arg3, _s32_div_f(sp10, 0xA));
        }
        temp_r0_2 = M2C_FIELD(arg1, void **, 4);
        if (temp_r0_2 != NULL) {
            SetControlVisibility(temp_r0_2, 1);
            SetEntryAnimation(M2C_FIELD(arg1, void **, 4), (s32) arg3, SECOND_REG(target_020b3f68_pair(sp10, 0xA)));
        }
        temp_r6 = M2C_FIELD(arg1, void **, 8);
        if (temp_r6 != NULL) {
            if ((arg4 != 0) || (RuntimeU32Div(spC, 0xA) != 0)) {
                var_r1 = 1;
            } else {
                var_r1 = 0;
            }
            SetControlVisibility(temp_r6, var_r1);
            SetEntryAnimation(M2C_FIELD(arg1, void **, 8), (s32) arg3, _s32_div_f(spC, 0xA));
        }
        temp_r0_3 = M2C_FIELD(arg1, void **, 0xC);
        if (temp_r0_3 != NULL) {
            SetControlVisibility(temp_r0_3, 1);
            SetEntryAnimation(M2C_FIELD(arg1, void **, 0xC), (s32) arg3, SECOND_REG(target_020b3f68_pair(spC, 0xA)));
        }
        temp_r6_2 = M2C_FIELD(arg1, void **, 0x10);
        if (temp_r6_2 != NULL) {
            if ((arg4 != 0) || (RuntimeU32Div(sp8, 0xA) != 0)) {
                var_r1_2 = 1;
            } else {
                var_r1_2 = 0;
            }
            SetControlVisibility(temp_r6_2, var_r1_2);
            SetEntryAnimation(M2C_FIELD(arg1, void **, 0x10), (s32) arg3, _s32_div_f(sp8, 0xA));
        }
        temp_r0_4 = M2C_FIELD(arg1, void **, 0x14);
        if (temp_r0_4 != NULL) {
            SetControlVisibility(temp_r0_4, 1);
            SetEntryAnimation(M2C_FIELD(arg1, void **, 0x14), (s32) arg3, SECOND_REG(target_020b3f68_pair(sp8, 0xA)));
        }
    }
}

void LayoutKeyboardTextControls(void *arg0, s32 arg1) {
    s32 var_r4;
    s32 var_r4_2;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r1_3;
    void *temp_r1_4;
    void *temp_r2;
    void *temp_r2_2;

    if ((arg1 >= 0) && (arg1 < 3)) {
        M2C_FIELD(arg0, s32 *, 0x1C8) = arg1;
    }
    LoadKeyboardTilemap(arg0);
    SetEntryPointFromTableA(arg0);
    temp_r1 = M2C_FIELD(arg0, void **, 0x220);
    if (temp_r1 != NULL) {
        GetTextControlPos220(arg0, temp_r1);
    }
    temp_r1_2 = M2C_FIELD(arg0, void **, 0x224);
    if (temp_r1_2 != NULL) {
        GetTextControlPos224(arg0, temp_r1_2);
    }
    temp_r1_3 = M2C_FIELD(arg0, void **, 0x22C);
    if (temp_r1_3 != NULL) {
        GetTextControlPos22C(arg0, temp_r1_3);
    }
    temp_r1_4 = M2C_FIELD(arg0, void **, 0x230);
    if (temp_r1_4 != NULL) {
        GetTextControlPos230(arg0, temp_r1_4);
    }
    var_r4 = 0;
    do {
        temp_r2 = M2C_FIELD((arg0 + (var_r4 * 4)), void **, 0x234);
        if (temp_r2 != NULL) {
            SetRecordCoordinates(arg0, var_r4, temp_r2);
        }
        var_r4 += 1;
    } while (var_r4 < 0xF);
    var_r4_2 = 0;
    do {
        temp_r2_2 = M2C_FIELD((arg0 + (var_r4_2 * 4)), void **, 0x270);
        if (temp_r2_2 != NULL) {
            SetMenuSpritePosition(arg0, var_r4_2, temp_r2_2);
        }
        var_r4_2 += 1;
    } while (var_r4_2 < 6);
    SetKeyboardButtonsVisible(arg0, M2C_FIELD(arg0, s32 *, 0x1C8));
}

void SetTextPositionOffset(void *arg0, s32 *arg1, s32 arg2) {
    if (arg1 != NULL) {
        M2C_FIELD(arg1, s16 *, 0x14) = (s16) (arg2 + 0x51);
        M2C_FIELD(arg1, s16 *, 0x16) = 0x27;
    }
}

