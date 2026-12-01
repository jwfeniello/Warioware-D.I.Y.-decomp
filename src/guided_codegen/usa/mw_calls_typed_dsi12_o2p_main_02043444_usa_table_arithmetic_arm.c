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
extern M2C_UNK target_020b8056;
extern M2C_UNK target_020b8062;
extern M2C_UNK target_020b806e;
extern M2C_UNK target_020b8080;
extern M2C_UNK target_020b808c;
extern M2C_UNK target_020b8092;
extern M2C_UNK target_020b80b0;
extern M2C_UNK target_020b80bc;
extern M2C_UNK target_020b80d0;
extern M2C_UNK target_020c1ff8;
extern M2C_UNK target_021a0ad0;
s32 target_020011ec(u8 *);
s32 target_02009c9c(s32);
s32 target_020b3f68(s32, s32);
u16 target_0202a6a0(M2C_UNK *, s32, s32);
u32 target_02042d84(void *, s32, s32, s32, s32, s32);
void * target_02005b54(void *);
void target_01ff81c4(void *);
void target_01ff87cc(void *, s32, s32);
void target_02008c18(void *);
void target_02009770(void *, u32, s32, u16, u32, u32);
void target_0200c034(void *);
void target_0200d75c(s16, u8, s32, s32, s32, s32);
void target_0200d814(void *);
void target_020175e4(void *, s32, s32, s32, s32, M2C_UNK *);
void target_02095568(s32, void *, u32);
void target_020955c4(u32 *, s32, u32);

void main_02043444_usa_table_arithmetic(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, s32 arg6, u8 arg7) {
    s32 temp_r0;
    s32 temp_r4;

    if ((u32) arg7 > 3U) {
        target_020955c4((u32 *)((arg1 + arg6) - 0x20), arg0 + arg4, 0x20U);
    }
    temp_r4 = arg0 + arg3;
    target_020955c4((u32 *)(arg1 + arg6), temp_r4, 0x20U);
    temp_r0 = arg7 % 8;
    if (temp_r0 <= 0) {
        return;
    }
    target_02095568(0, (void *)(temp_r4 + 0x20), (8 - temp_r0) << 5);
}
