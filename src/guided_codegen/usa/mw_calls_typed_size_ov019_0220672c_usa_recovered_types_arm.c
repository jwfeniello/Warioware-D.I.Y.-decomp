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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021cad24;
s32 target_01ffd2b8(void **);
s32 target_0202d6f8(s32, s32, s32);
s32 target_0220843c(void);
s32 target_02208520(void);
s32 target_0220867c(void);
s32 target_02208788(void);
u32 target_0202d690(s32, s32, s32);
u32 target_021e389c(u32, u32, u32);
void target_01ff9e08(void *);
void target_01ff9e28(void *);
void target_01ffae8c(void **);
void target_0202d610(s32, s32, s32, s32);
void target_0208c29c(s32);

void ov019_0220672c_usa_recovered_types(void) {
    s32 temp_r4;
    s32 var_r8;
    s32 var_r9;
    u32 temp_r1;

    temp_r1 = M2C_FIELD(&target_021cad24, s32 *, 0xB54) + 1;
    temp_r4 = M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89;
    switch (temp_r1) {
    case 1:
        target_0202d610(temp_r4 + 0xF0, 0x34, 2, 1);
        return;
    case 2:
        target_0202d610(temp_r4 + 0xF0, 0x34, 2, 1);
        return;
    case 3:
        target_0202d610(temp_r4 + 0x78, 0x34, 2, 1);
        return;
    case 4:
        target_0202d610(temp_r4 + 0x78, 0x34, 2, 1);
        return;
    case 5:
        target_0202d610(temp_r4 + 0x3C0, 0x34, 2, 1);
        return;
    case 6:
        target_0202d610(temp_r4 + 0x138, 0x44, 2, 1);
        return;
    case 7:
        target_0202d610(temp_r4 + 0xA8, 0x44, 2, 1);
        return;
    case 8:
    case 16:
    case 24:
    case 32:
        var_r8 = 0;
        M2C_FIELD((temp_r4 + 0x2000), s8 *, 0xA90) = 1;
        do {
            var_r9 = 0;
loop_45:
            target_0202d610((u8 *)((var_r8 * 6) + (temp_r4 + 0x2A30)) + var_r9, 0, 4, 0);
            var_r9 += 1;
            if (var_r9 < 6) {
                goto loop_45;
            }
            var_r8 += 1;
        } while (var_r8 < 6);
        return;
    case 9:
        target_0202d610(temp_r4 + 0xF0, 0x34, 2, 1);
        return;
    case 10:
        target_0202d610(temp_r4 + 0xF0, 0x34, 2, 1);
        return;
    case 11:
        target_0202d610(temp_r4 + 0x348, 0x34, 2, 1);
        return;
    case 12:
        target_0202d610(temp_r4 + 0x350, 0x34, 2, 1);
        return;
    case 13:
        target_0202d610(temp_r4 + 0xF8, 0x34, 2, 1);
        return;
    case 14:
        target_0202d610(temp_r4 + 0xA8, 0x44, 2, 1);
        return;
    case 15:
        target_0202d610(temp_r4 + 0x378, 0x44, 2, 1);
        return;
    case 17:
        target_0202d610(temp_r4 + 0x1E8, 0x34, 2, 1);
        return;
    case 18:
        target_0202d610(temp_r4 + 0xF0, 0x34, 2, 1);
        return;
    case 19:
        target_0202d610(temp_r4 + 0x80, 0x34, 2, 1);
        return;
    case 20:
        target_0202d610(temp_r4 + 0xA8, 0x44, 2, 1);
        return;
    case 21:
        target_0202d610(temp_r4 + 0x30, 0x44, 2, 1);
        target_0202d610(temp_r4 + 0x3C, 0x44, 2, 1);
        target_0202d610(temp_r4 + 0x30, 0, 4, 0);
        target_0202d610(temp_r4 + 0x3C, 0, 4, 0);
        return;
    case 22:
        target_0202d610(temp_r4 + 0xA8, 0x44, 2, 1);
        return;
    case 23:
        target_0202d610(temp_r4 + 0xA8, 0x44, 2, 1);
        return;
    case 25:
        target_0202d610(temp_r4 + 0x258, 0x34, 2, 1);
        return;
    case 26:
        target_0202d610(temp_r4 + 0x260, 0x34, 2, 1);
        return;
    case 27:
        target_0202d610(temp_r4 + 0x80, 0x34, 2, 1);
        return;
    case 28:
        target_0202d610(temp_r4 + 0x710, 0x34, 2, 1);
        return;
    case 29:
        target_0202d610(temp_r4 + 0x300, 0x44, 2, 1);
        target_0202d610(temp_r4 + 0x30C, 0x44, 2, 1);
        target_0202d610(temp_r4 + 0x300, 0, 4, 0);
        target_0202d610(temp_r4 + 0x30C, 0, 4, 0);
        M2C_FIELD((temp_r4 + 0x2000), s8 *, 0xA6D) = 0;
        return;
    case 30:
        target_0202d610(temp_r4 + 0x3F0, 0x44, 2, 1);
        return;
    case 31:
        target_0202d610(temp_r4 + 0xA8, 0x44, 2, 1);
        return;
        return;
    default:
        return;
    }
}
