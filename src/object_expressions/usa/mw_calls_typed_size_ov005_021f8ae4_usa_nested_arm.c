/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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

typedef struct { u32 words[2]; } GameWords2;
extern u8 target_022053e8[];
extern void target_021f8598(void *, s32);
extern void target_021f8c80(void *, s32);
extern void target_021fbd50_a2040643304(void *, s32, GameWords2, s32);
extern void target_0220185c(s32, s32, s32, s32);
extern void target_02201a5c(void *, void *, s32, s32);

void ov005_021f8ae4_usa_nested(void * arg0) {
    struct Node_4adc { u8 prefix[368]; u8 value; };

    target_021f8c80((void *)(((u32)arg0)), 0);
    target_02201a5c((void *)(((u32)arg0)), (void *)((((u32)((u8 *)((struct Node_4adc *)((u8 *)arg0 + 19164)) + 368)))), 1, 0);
    target_021f8598((void *)(((u32)arg0)), 0);
    target_0220185c(((u32)arg0), 2, 0, 0);
    GameWords2 value0 = *(GameWords2 *)(((u32)target_022053e8));
    target_021fbd50_a2040643304((void *)(((u32)arg0)), 0, value0, 0);
}

