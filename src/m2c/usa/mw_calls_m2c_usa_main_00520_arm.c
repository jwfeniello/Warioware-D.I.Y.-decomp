/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTimerDelta main_0201139c_usa_m2c
#define ConstructSpriteObject main_020119c8_usa_m2c
#define UpdateEditorAnimationE8 main_02011910_usa_m2c
#define ConstructWidgetList_02011718 target_02011718
#define ResetNodeAndUpdate target_02089b3c
#define MemClear target_020b68d0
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


 ConstructWidgetList_02011718();
 ResetNodeAndUpdate();
 MemClear();
extern M2C_UNK target_020c076c;

void UpdateTimerDelta(void *arg0) {
    M2C_UNK sp0;
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    MemClear(&sp0, 1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - temp_r4);
}

void * ConstructSpriteObject(void *arg0) {
    ConstructWidgetList_02011718();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c076c;
    M2C_FIELD(arg0, s32 *, 0x170) = 0;
    M2C_FIELD(arg0, s32 *, 0x174) = 0;
    M2C_FIELD(arg0, s32 *, 0x178) = 0;
    M2C_FIELD(arg0, s32 *, 0x17C) = 0;
    M2C_FIELD(arg0, s32 *, 0x180) = 0;
    M2C_FIELD(arg0, s32 *, 0x184) = 0;
    M2C_FIELD(arg0, s32 *, 0x188) = 0;
    M2C_FIELD(arg0, u8 *, 0xDF) = (u8) ((M2C_FIELD(arg0, u8 *, 0xDF) & ~1) | 1);
    return arg0;
}

void UpdateEditorAnimationE8(s32 arg0) {
    ResetNodeAndUpdate(arg0 + 0xE8);
}

