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
extern u32 target_021cc99c;
u8 target_0204c6d4(void **, u8 *, u32 *);
void target_0200ea20(void *, s32);
void target_02044c94(void *);
void target_02044d28(void *, s32, s32, s32);

u8 main_020476d8_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    u8 sp0;

    if (M2C_FIELD(arg0, void **, 0x11C) != NULL) {
        sp0 = 0;
        target_0204c6d4((void **) arg0, &sp0, &target_021cc99c);
        switch (sp0) {
        default:
            break;
        case 0:
            target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 0);
            target_02044c94(M2C_FIELD(arg0, void **, 0x11C));
            break;
        case 1:
            target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            break;
        case 2:
            target_02044d28(M2C_FIELD(arg0, void **, 0x11C), 1, 1, 1);
            target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            break;
        case 3:
            target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            target_02044d28(M2C_FIELD(arg0, void **, 0x11C), 0, 1, 1);
            break;
        case 4:
            target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            target_02044d28(M2C_FIELD(arg0, void **, 0x11C), 1, 1, 0);
            break;
        case 5:
            target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            target_02044d28(M2C_FIELD(arg0, void **, 0x11C), 0, 1, 0);
            break;
        case 6:
            target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            target_02044d28(M2C_FIELD(arg0, void **, 0x11C), 1, 0, 1);
            break;
        case 7:
            target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            target_02044d28(M2C_FIELD(arg0, void **, 0x11C), 0, 0, 1);
            break;
        }
    }
    return 1U;
}

