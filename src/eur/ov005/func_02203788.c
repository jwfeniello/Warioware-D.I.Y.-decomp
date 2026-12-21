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


 target_0202bec0_a1000();
 target_022008c4_a1003();
 target_02200978_a1004();
extern M2C_UNK target_021c6a28_a1002;
extern s32 target_021a3a24_a1001;
extern s32 target_0220375c_a1005();



void ov005_02203788_eur_family(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    if (arg2 != 0) {
        if (arg4 != 0) {
            target_0202bec0_a1000((s32) &target_021a3a24_a1001, target_0220375c_a1005(arg1));
        }
        target_022008c4_a1003(arg0, 0, &target_021c6a28_a1002, 0x5B00);
    }
    if (arg3 == 0) {
        return;
    }
    target_02200978_a1004(arg0, 0, (arg1 * 0x5B00) + M2C_FIELD(arg0, s32 *, 0x3ab24), 0x5B00);
}
