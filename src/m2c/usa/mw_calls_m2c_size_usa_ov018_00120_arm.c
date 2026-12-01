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


 target_02008f1c();
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0af8;
extern s32 target_021a2c48;

void ov018_021ea350_usa_m2c(void *arg0) {
    if (target_021a2c48 != 4) {
        target_02008f1c(&target_021a0ad0, 0, M2C_FIELD(arg0, s32 *, 0x2528), 0, (s32) M2C_FIELD(arg0, u16 *, 0x252C));
        target_02008f1c(&target_021a0af8, 0, M2C_FIELD(arg0, s32 *, 0x2564), 0, (s32) M2C_FIELD(arg0, u16 *, 0x2568));
        return;
    }
    target_02008f1c(&target_021a0ad0, 0, M2C_FIELD(arg0, s32 *, 0x253C), 0, (s32) M2C_FIELD(arg0, u16 *, 0x2540));
    target_02008f1c(&target_021a0af8, 0, M2C_FIELD(arg0, s32 *, 0x2578), 0, (s32) M2C_FIELD(arg0, u16 *, 0x257C));
}

