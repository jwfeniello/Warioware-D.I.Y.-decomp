/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneActorMotionState ov024_021ecd7c_usa_flowtables
#define SetAnimationIfChanged target_0200aa6c
#define SetFourSpriteAnimations target_021ef7e8
#define GetSceneActorPositionIndex target_021ef6ec
#define LinearInterpolate target_0200c4b8
#define SelectLowerBackgroundLayer target_021ef180
#define SetPrimarySceneVariant target_021ef200
#define UpdateLowerBackgroundLayer target_021ef2e0
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8
#define SetPanelSpriteYPositions target_021ef77c
#define InterpolateQuadratic target_0200c4e8
#define SelectPrimaryResource target_021ef100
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


M2C_UNK SetAnimationIfChanged();
M2C_UNK SelectLowerBackgroundLayer();
M2C_UNK SetPrimarySceneVariant();
M2C_UNK UpdateLowerBackgroundLayer();
M2C_UNK UpdateSceneScrollOffset_021ef5f8();
M2C_UNK SetPanelSpriteYPositions();
M2C_UNK SetFourSpriteAnimations();
extern M2C_UNK target_021ef958;
extern M2C_UNK target_021ef95c;
extern M2C_UNK target_021ef960;
extern M2C_UNK target_021ef964;
extern M2C_UNK target_021ef968;
s16 GetSceneActorPositionIndex();
s32 LinearInterpolate();
s32 InterpolateQuadratic();
void SelectPrimaryResource();

void UpdateSceneActorMotionState(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 >= 0x10) {
        SetAnimationIfChanged(arg0 + 0x43280, GetSceneActorPositionIndex(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 6));
    } else if (temp_r4 >= 9) {
        SetAnimationIfChanged(arg0 + 0x43280, GetSceneActorPositionIndex(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 1));
    }
    if (temp_r4 <= 0xF) {
        M2C_FIELD(arg0, s32 *, 0x44758) = LinearInterpolate(temp_r4, 0, 0xF, 0x280000, 0x1A0000);
    } else if (temp_r4 <= 0x2D) {
        SetFourSpriteAnimations(arg0, 0x11, 9);
    } else {
        M2C_FIELD(arg0, s32 *, 0x44758) = InterpolateQuadratic(temp_r4, 0x2D, 0x69, 0x1A0000, -0x80000);
        SetFourSpriteAnimations(arg0, 9, 9);
    }
    SetPanelSpriteYPositions(arg0, (s32) M2C_FIELD(arg0, s32 *, 0x44758) >> 0xC);
    M2C_FIELD(arg0, s32 *, 0x44748) = LinearInterpolate(temp_r4, 1, 0x69, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    var_r3 = 0;
    while (var_r3 < 4) {
        temp_r5 = var_r3 * 0x14;
        if (temp_r4 <= (s32) *(u32 *)((u8 *)&target_021ef958 + (temp_r5))) {
            SelectPrimaryResource(arg0, *(u32 *)((u8 *)&target_021ef95c + (temp_r5)));
            SetPrimarySceneVariant(arg0, *(u32 *)((u8 *)&target_021ef960 + (temp_r5)));
            SelectLowerBackgroundLayer(arg0, *(u32 *)((u8 *)&target_021ef964 + (temp_r5)));
            UpdateLowerBackgroundLayer(arg0, *(u32 *)((u8 *)&target_021ef968 + (temp_r5)));
            UpdateSceneScrollOffset_021ef5f8(arg0, 1);
            return;
        }
        var_r3 += 1;
    }
    return;
}

