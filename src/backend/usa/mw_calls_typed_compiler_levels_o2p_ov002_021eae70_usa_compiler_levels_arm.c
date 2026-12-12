/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuStatPanel ov002_021eae70_usa_compiler_levels
#define SetControlVisibility target_0200ea20
#define AnimateEntryScoreWidget target_021e65f4_a3
#define DisplayMenuStatRows target_021ea950
#define DisplayMenuRecordStats target_021eab08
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


extern M2C_UNK target_020bfc00;
extern s32 target_020c0b64;
extern s32 target_021a2c04;
extern s32 target_021a2c60;
extern s32 target_021a2d24;
void  AnimateEntryScoreWidget(void *, s32, s32);
void SetControlVisibility(void *, s32);
void DisplayMenuStatRows(void *, M2C_UNK *);
void DisplayMenuRecordStats(void *, M2C_UNK *);

void RefreshMenuStatPanel(void *arg0, s32 arg1) {
    s32 *var_r1;
    s32 var_r8;

    {
        struct CopyPair4 { s32 first, second; };
        *(struct CopyPair4 *)&(M2C_FIELD(arg0, s32 *, 0x110D8)) = *(const struct CopyPair4 *)&(M2C_FIELD(&target_020bfc00, s32 *, 0));
    }
    if (target_021a2c04 == 0) {
        if (target_021a2c60 == 0) {
            SetControlVisibility(arg0 + 0x1107C, 1);
            AnimateEntryScoreWidget(arg0, (s32) (arg0 + 0x1107C), arg1);
        }
        if (arg1 != 0) {
            var_r8 = 1;
            do {
                SetControlVisibility((void *) ((var_r8 * 0x170) + (s32) (arg0 + 0x11154)), 0);
                var_r8 += 1;
            } while (var_r8 < 0x10);
            if (target_020c0b64 == 4) {
                var_r1 = M2C_FIELD(arg0, s32 **, 0x21B08);
            } else {
                var_r1 = &target_021a2d24;
            }
            if (((u32) (M2C_FIELD(arg0, u8 *, 0x2DC53) << 0x1E) >> 0x1F) != 0) {
                DisplayMenuRecordStats(arg0, var_r1);
            } else {
                DisplayMenuStatRows(arg0, var_r1);
            }
            M2C_FIELD(arg0, u8 *, 0x2DC52) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC52) | 0x80);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0x2DC52) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC52) & ~0x80);
        return;
    }
    SetControlVisibility(arg0 + 0x1107C, 0);
    M2C_FIELD(arg0, u8 *, 0x2DC52) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC52) & ~0x80);
}

