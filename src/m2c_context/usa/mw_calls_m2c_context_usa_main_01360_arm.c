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


extern s32 target_0200811c();
extern s32 target_020288c4();

u8 main_0202ccb8_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 & 1) {
        return (u8) ((s32) *(u8 *) target_0200811c(arg0, arg1, arg2, arg3) >> 4);
    }
    return *(u8 *) target_0200811c(arg0, arg1, arg2, arg3) & 0xF;
}

s32 main_0202c4b0_usa_context(void *arg0, s32 arg1) {
    s32 temp_r0;

    M2C_FIELD(arg0, s32 *, 0x28B20) = arg1;
    temp_r0 = target_020288c4((s32) arg0, arg1);
    M2C_FIELD(arg0, s32 *, 0x28B24) = temp_r0;
    if (temp_r0 != -1) {
        return 1;
    }
    return 0;
}

