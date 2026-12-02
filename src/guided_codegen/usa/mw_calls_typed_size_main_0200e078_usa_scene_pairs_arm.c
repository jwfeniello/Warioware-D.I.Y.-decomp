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
extern M2C_UNK target_020bfc00;
extern s32 target_020b3d50();
s32 target_0200c4e8(s32, s32, s32, s32, s32);
s32 target_0200c51c(s32, s32, s32, s32, s32);
s32 target_0200c574(s32, u16, s32, s32, s32);
s32 target_0200c614(s32, u16, s32, s32, s32);
s32 target_0200c6c0(s32, u16, s32, s32, s32);
s32 target_0200c734(s32, u16, s32, s32, s32);
s32 target_0200c8a8(s32, u16, s32, s32, s32);
s32 target_020b3f68(s32, s32);
void target_0200ca50(s32, u16, s32, s32, s32);
void target_0200cab0(s32, u16, s32, s32, s32);
void target_0200cd1c(void *);
void target_0200d814(void *);
void target_0200ea20(void *, s32);

s32 main_0200e078_usa_scene_pairs(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    s32 temp_r2_2;
    s32 temp_r4_3;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r0_2;
    u16 temp_r1;
    u16 temp_r1_2;
    u16 temp_r3;
    u16 temp_r3_2;
    u16 temp_r4;
    u16 temp_r4_2;
    u16 temp_r6_2;
    u16 temp_r7;
    u32 temp_r2;

    temp_r2 = (u32) (M2C_FIELD(arg0, u8 *, 0x20) << 0x1D) >> 0x1D;
    switch (temp_r2) {
    case 0:
        return 0;
    case 1:
        temp_r3 = M2C_FIELD(arg0, u16 *, 0x1A);
        if (arg1 < (s32) (0 - temp_r3)) {
            return 0;
        }
        if (arg1 >= (s32) temp_r3) {
            return 0;
        }
        temp_r1 = M2C_FIELD(arg0, u16 *, 0x1C);
        if (arg2 < (s32) (0 - temp_r1)) {
            return 0;
        }
        if (arg2 >= (s32) temp_r1) {
            return 0;
        }
        
        break;
    case 2:
        temp_r2_2 = (arg1 * 2) + 1;
        temp_r7 = M2C_FIELD(arg0, u16 *, 0x1A);
        temp_r4 = M2C_FIELD(arg0, u16 *, 0x1C);
        temp_r6 = (arg2 * 2) + 1;
        temp_r5 = target_020b3f68(target_020b3f68(temp_r2_2 * (temp_r2_2 << 0xC), (s32) temp_r7), (s32) temp_r7);
        temp_r0 = target_020b3f68(target_020b3f68(temp_r6 * (temp_r6 << 0xC), (s32) temp_r4), (s32) temp_r4);
        if ((s32) (temp_r5 / 4 + temp_r0 / 4) <= 0x1000) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    case 3:
        temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x1A);
        if (arg1 < (s32) (0 - temp_r3_2)) {
            return 0;
        }
        if (arg1 > (s32) temp_r3_2) {
            return 0;
        }
        temp_r1_2 = M2C_FIELD(arg0, u16 *, 0x1C);
        if (arg2 < (s32) (0 - temp_r1_2)) {
            return 0;
        }
        if (arg2 > (s32) temp_r1_2) {
            return 0;
        }
        
        break;
    case 4:
        temp_r6_2 = M2C_FIELD(arg0, u16 *, 0x1C);
        temp_r4_2 = M2C_FIELD(arg0, u16 *, 0x1A);
        temp_r4_3 = target_020b3f68(target_020b3f68(arg1 * (arg1 << 0xC), (s32) temp_r4_2), (s32) temp_r4_2);
        if ((s32) (temp_r4_3 + target_020b3f68(target_020b3f68(arg2 * (arg2 << 0xC), (s32) temp_r6_2), (s32) temp_r6_2)) <= 0x1000) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        return var_r0_2;
    default:
        break;
    }
    return 1;
}
