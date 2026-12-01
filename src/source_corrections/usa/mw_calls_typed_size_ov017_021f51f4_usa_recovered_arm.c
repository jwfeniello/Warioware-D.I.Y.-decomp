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


extern s32 target_021a2b8c;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern u32 target_021a2c94;
s32 target_021f5ec8(u32, u32, s32);
void * target_01ff81fc(void *);
void target_01ff81c4(void *);
void target_01ff82f0(void *, s32, u32);
void target_01ff84c8(void *, s32, s32, u32, u32, void *, s32, s32);
void target_01ff8ab0(void *, u8 *);
void target_01ff8bc4(void *, u8 *);
void target_01ff8d74(void *, s8 *, s32);

void ov017_021f51f4_usa_recovered(void *arg0) {
    struct { u32 words[10]; } sp38;
    struct { u32 words[10]; } sp10;
    s32 temp_r1;
    s32 var_r4;

    switch (target_021a2c94) {
    case 0:
        target_01ff8ab0(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), (u8 *) target_021f5ec8((u32) arg0, target_021a2c94, target_021a2c88));
        return;
    case 1:
        var_r4 = 0;
        do {
            target_01ff8ab0(arg0 + 0x1CE40 + (var_r4 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), (u8 *) target_021f5ec8((u32) arg0, target_021a2c94, var_r4));
            var_r4 += 1;
        } while (var_r4 < 4);
        return;
    case 2:
        target_01ff8d74(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), (s8 *) target_021f5ec8((u32) arg0, target_021a2c94, target_021a2c88), 1);
        return;
    case 3:
        target_01ff81c4(&sp38);
        target_01ff82f0(&sp38, 0x18, 0x10U);
        target_01ff8bc4(&sp38, (u8 *) target_021f5ec8((u32) arg0, target_021a2c94, target_021a2c88));
        target_01ff84c8(&sp38, target_021a2bc4 * 8, target_021a2b8c * 8, target_021a2c84 * 8, target_021a2bc0 * 8, arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), 0, 0);
        target_01ff8ab0(&sp38, (u8 *) target_021f5ec8((u32) arg0, target_021a2c94, target_021a2c88));
        target_01ff81fc(&sp38);
        return;
    case 4:
        target_01ff81c4(&sp10);
        temp_r1 = (M2C_FIELD(arg0, s32 *, 0x1CD90) + 1) * 2;
        target_01ff82f0(&sp10, temp_r1, (u32) temp_r1);
        target_01ff8bc4(&sp10, (u8 *) target_021f5ec8((u32) arg0, target_021a2c94, target_021a2c88));
        target_01ff84c8(&sp10, target_021a2bc4 * 8, target_021a2b8c * 8, target_021a2c84 * 8, target_021a2bc0 * 8, arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), 0, 0);
        target_01ff8ab0(&sp10, (u8 *) target_021f5ec8((u32) arg0, target_021a2c94, target_021a2c88));
        target_01ff81fc(&sp10);
        
        return;
    case 5:
        break;
    }
}

