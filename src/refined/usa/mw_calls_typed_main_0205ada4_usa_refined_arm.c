/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetField00 target_0204f800
#define GetArrayElement target_0204f808
#define FreeEntryListWithCallbacks target_0204f7b8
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


s32 GetField00(s32 *);
s32 GetArrayElement(s32 *, s32);
void FreeEntryListWithCallbacks(s32 *);
void target_0205a620(s32 *);
void target_0205ac24(void *);

void main_0205ada4_usa_refined(void *arg0) {
    s32 *temp_r0;
    s32 *temp_r0_3;
    s32 var_r4;
    s32 temp_r0_2;

    temp_r0 = M2C_FIELD(arg0, s32 **, 0x164);
    if (temp_r0 != NULL) {
        temp_r0_2 = GetField00(temp_r0);
        var_r4 = 0;
        if (temp_r0_2 > 0) {
            do {
                target_0205ac24((void *) GetArrayElement(M2C_FIELD(arg0, s32 **, 0x164), var_r4));
                var_r4 += 1;
            } while (var_r4 < temp_r0_2);
        }
        FreeEntryListWithCallbacks(M2C_FIELD(arg0, s32 **, 0x164));
        M2C_FIELD(arg0, s32 **, 0x164) = NULL;
    }
    temp_r0_3 = M2C_FIELD(arg0, s32 **, 0x160);
    if ((temp_r0_3 != NULL) && (M2C_FIELD(temp_r0_3, s32 *, 0x18) != 0)) {
        target_0205a620(temp_r0_3);
        M2C_FIELD(arg0, s32 **, 0x160) = NULL;
    }
}

