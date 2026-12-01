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


 target_0201856c();
 target_0201ef74();
extern M2C_UNK target_020204d8;
s32 target_0209f8ac();
u32 target_0209e8a8();
u32 target_0209e914();

void main_0201ef1c_usa_m2c(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0x23BC) == 0) {
        return;
    }
    if ((arg1 != 0xB) && (arg1 != M2C_FIELD(arg0, s32 *, 0x237C))) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x23BD) = 1;
    M2C_FIELD(arg0, s8 *, 0x23BE) = 1;
}

s32 main_0201f980_usa_m2c(void *arg0) {
    if (target_0209e914() > (u32) M2C_FIELD(arg0, u32 *, 0x14)) {
        target_0201856c(0x1FB2);
    }
    if (target_0209e8a8() > (u32) M2C_FIELD(arg0, u32 *, 0x1C)) {
        target_0201856c(0x1FB3);
    }
    if ((u32) M2C_FIELD(arg0, u8 *, 0x34) > 0xAU) {
        target_0201856c(0x1FB5);
    }
    if (target_0209f8ac(&target_020204d8, M2C_FIELD(arg0, s32 *, 0x10), (u16) M2C_FIELD(arg0, u32 *, 0x14), M2C_FIELD(arg0, s32 *, 0x18), (s32) (u16) M2C_FIELD(arg0, u32 *, 0x1C), (s32) M2C_FIELD(arg0, u8 *, 0x34)) == 2) {
        return 1;
    }
    target_0201ef74(arg0, 3);
    return 2;
}

