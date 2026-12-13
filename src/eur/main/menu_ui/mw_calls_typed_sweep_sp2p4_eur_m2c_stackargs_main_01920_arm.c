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
M2C_UNK ** target_02011c5c(M2C_UNK **);
M2C_UNK ** target_020129e4(M2C_UNK **);
extern s32 target_020c2e74;
s32 target_02012974(void *);
void * target_01ff81fc(void *);
void * target_0200c0fc(void *);
void target_02045154(void *);
void target_020b6c44(void *, s32, s32, void *);

s32 ** main_02044b30_eur_m2c_stackargs_sweep_sp2p4_byte(s32 **arg0) {
    *arg0 = &target_020c2e74;
    target_02045154(arg0);
    target_0200c0fc(((void *)arg0) + 0x1390);
    target_020b6c44(((void *)arg0) + 0xF18, 3, 0x170, target_02012974);
    target_020129e4(((void *)arg0) + 0xE40);
    target_020b6c44(((void *)arg0) + 0xB60, 2, 0x170, target_02012974);
    target_020129e4(((void *)arg0) + 0xA88);
    target_02012974(((void *)arg0) + 0x918);
    target_02012974(((void *)arg0) + 0x7A8);
    target_02012974(((void *)arg0) + 0x638);
    target_020129e4(((void *)arg0) + 0x560);
    target_02012974(((void *)arg0) + 0x3F0);
    target_02012974(((void *)arg0) + 0x280);
    target_020129e4(((void *)arg0) + 0x1A8);
    target_01ff81fc(((void *)arg0) + 0x150);
    target_01ff81fc(((void *)arg0) + 0x128);
    target_01ff81fc(((void *)arg0) + 0x100);
    target_01ff81fc(((void *)arg0) + 0xD8);
    target_02011c5c(arg0);
    return arg0;
}

