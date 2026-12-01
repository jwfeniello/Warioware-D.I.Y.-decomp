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
s32 target_0201e46c();
s32 target_0201e4a8();
s32 target_02094b6c();
s32 target_02094b80();
s32 target_02094c8c();
s32 target_0209dde0();
s32 target_0209e784();
s32 target_0209eabc();
s32 target_0209f268();
s32 target_020a0a8c();
u16 target_0209ebfc();
u8 target_0201e18c();
u8 target_0201ef4c();
void target_0201856c();
void target_02019fe8();
void target_0201a75c();
void target_0201de24();
void target_0201eab0();
void target_0201eb48();
void target_0201ef74();
void target_0201f248();
void target_0201fc64();
void target_0201fea0();
void target_02020104();

void main_0201f248_usa_return_path(void *arg0, s8 arg1, u32 arg2, void *arg3, void *arg4) {
    s32 temp_r2;
    u32 var_r3;
    u32 var_r3_2;
    u8 temp_r1;
    u8 temp_r1_2;
    void *temp_r0;
    void *temp_r0_2;

    if (arg2 >= 0x10U) {
        target_0201856c(0x1C87);
    }
    temp_r2 = (arg2 * 0x23) + (s32) (arg0 + 0x17CA);
    M2C_FIELD(temp_r2, s8 *, 0x20) = arg1;
    if (arg1 != 0) {
        M2C_FIELD(temp_r2, s8 *, 0x21) = 1;
    } else {
        M2C_FIELD(temp_r2, s8 *, 0x22) = 1;
    }
    if (arg1 != 0) {
        M2C_FIELD(temp_r2, s8 *, 1) = (s8) arg2;
        if (arg3 != NULL) {
            var_r3 = 0;
            do {
                temp_r1 = *(u8 *)((u8 *)arg3 + var_r3);
                temp_r0 = temp_r2 + var_r3;
                var_r3 += 1;
                M2C_FIELD(temp_r0, u8 *, 2) = temp_r1;
            } while (var_r3 < 0x18U);
        }
        if (arg4 == NULL) {
            return;
        }
        var_r3_2 = 0;
        do {
            temp_r1_2 = *(u8 *)((u8 *)arg4 + var_r3_2);
            temp_r0_2 = temp_r2 + var_r3_2;
            var_r3_2 += 1;
            M2C_FIELD(temp_r0_2, u8 *, 0x1A) = temp_r1_2;
        } while (var_r3_2 < 6U);
    } else {
        return;
    }
}
