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


 target_0202b44c();
 target_021ff5e0();
 target_021ff694();
extern M2C_UNK target_021c5d28;
extern s32 target_021a2d24;
extern s32 target_0220247c();

void ov005_022024a8_usa_context(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    if (arg2 != 0) {
        if (arg4 != 0) {
            target_0202b44c((s32) &target_021a2d24, target_0220247c(arg1));
        }
        target_021ff5e0(arg0, 0, &target_021c5d28, 0x5B00);
    }
    if (arg3 == 0) {
        return;
    }
    target_021ff694(arg0, 0, (arg1 * 0x5B00) + M2C_FIELD(arg0, s32 *, 0x39FA4), 0x5B00);
}

