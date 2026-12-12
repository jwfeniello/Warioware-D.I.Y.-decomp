/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMusicSettingAndApply ov018_021e7768_usa_pointees
#define SetWidgetTextFromTable target_02037c78_a4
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


extern s32 target_021a2bac;
extern s32 target_021a2c48;
extern s32 target_021a2c50;
void  SetWidgetTextFromTable(void *, void *, s32, s32);

void SetMusicSettingAndApply(void *arg0, s32 arg1) {
    u32 var_r2;

    var_r2 = M2C_FIELD(arg0, u8 *, 0x2B728);
    M2C_FIELD(((u8 *)(((target_021a2bac * 0x114) + target_021a2c50)) + (s32)(target_021a2c48)), u8 *, 0x111) = var_r2;
    if (target_021a2c48 == 4) {
        var_r2 += 0x30;
    }
    SetWidgetTextFromTable(arg0, (void *) arg1, (s32) var_r2, target_021a2c48);
}

