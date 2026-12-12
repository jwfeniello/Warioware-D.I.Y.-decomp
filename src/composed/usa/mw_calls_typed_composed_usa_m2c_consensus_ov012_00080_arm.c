/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectCreationModeTab ov012_021e7b80_usa_m2c_consensus_composed
#define SetSelectionAndStopAnim target_021e7c18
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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern s32 target_021a2bd4;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
void SetSelectionAndStopAnim();

void SelectCreationModeTab(void *arg0) {
    s16 temp_r1;
    s32 var_r1;
    s32 var_r1_2;

    temp_r1 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r1) {
    case 0:
        if (target_021a2ca8 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 2;
        }
        SetSelectionAndStopAnim(arg0, var_r1);
        return;
    case 1:
        SetSelectionAndStopAnim(arg0, 3);
        return;
    case 2:
        SetSelectionAndStopAnim(arg0, target_021a2ca4 + 4);
        return;
    case 3:
        if (target_021a2bd4 == 0) {
            var_r1_2 = 7;
        } else {
            var_r1_2 = 8;
        }
        SetSelectionAndStopAnim(arg0, var_r1_2);
        return;
    default:
        SetSelectionAndStopAnim(arg0, 0);
        return;
    }
}

