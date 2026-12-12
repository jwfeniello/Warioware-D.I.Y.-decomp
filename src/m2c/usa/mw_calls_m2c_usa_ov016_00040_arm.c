/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordSelectionSceneMode ov016_021e28bc_usa_m2c
#define MarkField10Dirty_021e2938 ov016_021e2938_usa_m2c
#define SetWidgetSpriteAnimation ov016_021e2834_usa_m2c
#define GetPaletteWidgetState ov016_021e3890_usa_m2c
#define SetScrollScale ov016_021e4034_usa_m2c
#define SetSpriteAnimation target_02002288
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define MathOp208f764ThenConvert target_0208f6e8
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


 SetSpriteAnimation();
 RequestSceneMode();
 SetSceneDirtyFlag();
extern M2C_UNK target_020c94f4;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2c24;
extern s32 target_021a2c60;
extern s32 target_021a2c90;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
s32 MathOp208f764ThenConvert();

void SetRecordSelectionSceneMode(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = target_021a2c90;
    target_021a2b98 = 0;
    target_021a2c60 = 1;
    target_020c0b55 = 1;
    target_021a2b67 = 0;
    target_020c0b56 = 1;
    target_021a2b68 = 0;
}

void MarkField10Dirty_021e2938(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void SetWidgetSpriteAnimation(void *arg0) {
    switch (target_021a2c24) {
    case 0:
        switch (target_021a2c90) {
        default:
        case 0:
            SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0xA);
            return;
        case 1:
            SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0x10);
            return;
        case 2:
            SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0x12);
            return;
        }
        break;
    case 2:
        SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0xF);
        return;
    }
}

s32 GetPaletteWidgetState(void *arg0) {
    s32 var_r1;

    if (M2C_FIELD(arg0, s32 *, 0xC6C8) == M2C_FIELD(arg0, s32 *, 0xC6D0)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    return var_r1 + (M2C_FIELD(arg0, s32 *, 0xC6D4) * 2);
}

void SetScrollScale(void *arg0) {
    s32 temp_r0;

    temp_r0 = MathOp208f764ThenConvert(M2C_FIELD(arg0, s32 *, 0xC6EC));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1BC) = temp_r0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C8) = temp_r0;
}

