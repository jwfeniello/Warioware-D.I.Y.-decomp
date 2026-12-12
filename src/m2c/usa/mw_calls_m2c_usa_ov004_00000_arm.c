/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SpriteWidgetConstructor ov004_021dec84_usa_m2c
#define ConstructWidgetList_02011718 target_02011718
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
extern M2C_UNK target_021ed1c4;

void * SpriteWidgetConstructor(void *arg0) {
    ConstructWidgetList_02011718();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021ed1c4;
    M2C_FIELD(arg0, s32 *, 0x170) = 0;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0xD8) = 0x1000;
    M2C_FIELD(arg0, s16 *, 0xDC) = 0;
    M2C_FIELD(arg0, u8 *, 0xDF) = (u8) ((M2C_FIELD(arg0, u8 *, 0xDF) & ~1) | 1);
    return arg0;
}

