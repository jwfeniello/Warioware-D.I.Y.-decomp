/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateMicrogamePreviewRuntime ov012_021e7014_usa_m2c_abi_sweep_sp2p4_natural
#define SetCreationCapacitySprite ov012_021e87d4_usa_m2c_abi_sweep_sp2p4_byte
#define SetCreationPreviewSprite ov012_021e88a0_usa_m2c_abi_sweep_sp2p4_natural
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define InitCanvasSurface target_01ff82f0
#define DrawMicrogameThumbnail target_0202c934
#define _s32_div_f target_020b3f68
#define DestructMicrogameRuntime target_01ff9ca0
#define ResetMicrogameRuntime target_01ff9ccc
#define DecodeMicrogameRulesAndInitializeObjects target_01ff9e48
#define OperatorDelete_02002878 target_02002878
#define gRandom target_01ffe200
#define gSaveManagerHigh target_021cad24
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define Alloc target_02002840
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

M2C_UNK InitCanvasSurface();
M2C_UNK DestructMicrogameRuntime();
M2C_UNK ResetMicrogameRuntime();
M2C_UNK DecodeMicrogameRulesAndInitializeObjects();
M2C_UNK OperatorDelete_02002878();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();
M2C_UNK DrawMicrogameThumbnail();
extern M2C_UNK gRandom;
extern M2C_UNK gSaveManagerHigh;
extern u64 target_020b3f68_pair();
s32 * ConstructMicrogameRuntime_01ff9bc0();
s32 * Alloc();
s32 NextMicrogameRandomValue();
s32 _s32_div_f();

void CreateMicrogamePreviewRuntime(s32 arg0) {
    s32 *var_r4;

    var_r4 = Alloc(0x321E4);
    if (var_r4 != NULL) {
        var_r4 = ConstructMicrogameRuntime_01ff9bc0();
    }
    ResetMicrogameRuntime(var_r4, NextMicrogameRandomValue(&gRandom));
    *var_r4 = M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB2C);
    DecodeMicrogameRulesAndInitializeObjects(var_r4);
    InitCanvasSurface(arg0 + 0x25A0, 0x18, 0x10);
    InitCanvasSurface(arg0 + 0x25C8, 0x18, 0x10);
    InitCanvasSurface(arg0 + 0x25F0, 8, 8);
    InitCanvasSurface(arg0 + 0x2618, 8, 8);
    DrawMicrogameThumbnail(var_r4, arg0 + 0x25A0, 0, 0, 1);
    DrawMicrogameThumbnail(var_r4, arg0 + 0x25C8, 1, 0, 1);
    DrawMicrogameThumbnail(var_r4, arg0 + 0x25F0, 0, 1, 4);
    DrawMicrogameThumbnail(var_r4, arg0 + 0x2618, 1, 1, 4);
    if (var_r4 == NULL) {
        return;
    }
    DestructMicrogameRuntime(var_r4);
    OperatorDelete_02002878(var_r4);
}

void SetCreationCapacitySprite(void *arg0, s32 arg1) {
    s32 var_r1;
    s32 var_r1_2;

    SetSpriteAnimationIndex(((void *)arg0) + 0xDA04, (s16) (SECOND_REG(target_020b3f68_pair(arg1, 0xA)) + 0x93));
    SetSpriteAnimationIndex(((void *)arg0) + 0xDB74, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(arg1, 0xA), 0xA)) + 0x93));
    SetSpriteAnimationIndex(((void *)arg0) + 0xDCE4, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(arg1, 0x64), 0xA)) + 0x93));
    SetControlVisibility(((void *)arg0) + 0xD93C, 1);
    if (arg1 >= 0xA) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(((void *)arg0) + 0xDAAC, var_r1);
    if (arg1 >= 0x64) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility(((void *)arg0) + 0xDC1C, var_r1_2);
}

void SetCreationPreviewSprite(s32 arg0, s32 arg1) {
    s32 var_r1;
    s32 var_r1_2;

    SetSpriteAnimationIndex(arg0 + 0xDA04, (s16) (SECOND_REG(target_020b3f68_pair(arg1, 0xA)) + 0xA7));
    SetSpriteAnimationIndex(arg0 + 0xDB74, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(arg1, 0xA), 0xA)) + 0xA7));
    SetSpriteAnimationIndex(arg0 + 0xDCE4, (s16) (SECOND_REG(target_020b3f68_pair(_s32_div_f(arg1, 0x64), 0xA)) + 0xA7));
    SetControlVisibility(arg0 + 0xD93C, 1);
    if (arg1 >= 0xA) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(arg0 + 0xDAAC, var_r1);
    if (arg1 >= 0x64) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility(arg0 + 0xDC1C, var_r1_2);
}

