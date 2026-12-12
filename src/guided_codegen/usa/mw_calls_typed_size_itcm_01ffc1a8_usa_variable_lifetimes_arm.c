/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameObjectAnimations itcm_01ffc1a8_usa_variable_lifetimes
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define FX_Atan2 target_0208f860_a4
#define NextMicrogameRandomValue target_01ff8024
#define GetObjectAnimationByte target_02030fec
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020b7d28;
extern M2C_UNK target_020b7d3c;
extern M2C_UNK target_020ba9c0;
extern u64 target_020b4174_pair();
s16  FX_Atan2(s32, s32, s32, s32);
s32 NextMicrogameRandomValue(void *);
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 _s32_div_f(s32, s32);
s32 RuntimeU32Div(s32, s32);
u8 GetObjectAnimationByte(s32, s32);

void UpdateMicrogameObjectAnimations(void **arg0, s32 arg1) {
    s32 var_r6;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r7;
    s32 temp_r8;
    s32 var_r0;
    s32 temp_r0;

    var_r6 = 0;
    do {
        temp_r8 = (var_r6 * 0x2A14) + (s32) arg0;
        if ((M2C_FIELD(temp_r8, u8 *, 0x50) != 0) && (M2C_FIELD(temp_r8, s8 *, 0x56) = 0, temp_r0 = M2C_FIELD(temp_r8, s32 *, 0xA8), (temp_r0 != 0))) {
            if ((temp_r0 != 1) && (temp_r0 != 2)) {

            } else {
                temp_r7 = GetObjectAnimationByte16((s32) *arg0, var_r6, M2C_FIELD(temp_r8, s32 *, 0xA4));
                var_r0 = GetObjectAnimationByte15((s32) *arg0, var_r6, M2C_FIELD(temp_r8, s32 *, 0xA4));
                temp_r1 = M2C_FIELD(temp_r8, s32 *, 0xAC);
                if (temp_r1 != -1) {
                    var_r0 = temp_r1;
                }
                temp_r1_2 = *(u32 *)((u8 *)&target_020b7d3c + ((var_r0 * 4)));
                temp_r0_2 = M2C_FIELD(temp_r8, s32 *, 0xB4);
                if (M2C_FIELD(temp_r8, s32 *, 0xA8) == 1) {
                    temp_r0_3 = _s32_div_f(temp_r0_2, temp_r1_2);
                    M2C_FIELD(temp_r8, s32 *, 0xB0) = temp_r0_3;
                    if (temp_r0_3 >= temp_r7) {
                        if ((temp_r7 >= 2) && (M2C_FIELD(temp_r8, u8 *, 0x55) == 0)) {
                            M2C_FIELD(temp_r8, u8 *, 0x55) = 1U;
                            M2C_FIELD(temp_r8, s8 *, 0x56) = 1;
                        }
                        M2C_FIELD(temp_r8, s32 *, 0xB0) = (s32) (temp_r7 - 1);
                    }
                } else {
                    M2C_FIELD(temp_r8, s32 *, 0xB0) = SECOND_REG(target_020b4174_pair(RuntimeU32Div(temp_r0_2, temp_r1_2), temp_r7));
                }
                M2C_FIELD(temp_r8, s32 *, 0xB4) = (s32) (M2C_FIELD(temp_r8, s32 *, 0xB4) + arg1);
            }
        }
        var_r6 += 1;
    } while (var_r6 < 0xF);
}
