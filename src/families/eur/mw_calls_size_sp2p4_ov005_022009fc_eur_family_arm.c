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


s32 target_021e9898_a1000();



s32 ov005_022009fc_eur_family(void *arg0) {
    if (target_021e9898_a1000(M2C_FIELD(arg0, s32 *, 0x299fc)) == 0) {
        M2C_FIELD(arg0, s8 *, 0x29a0c) = 1;
        return 0;
    }
    return 1;
}
