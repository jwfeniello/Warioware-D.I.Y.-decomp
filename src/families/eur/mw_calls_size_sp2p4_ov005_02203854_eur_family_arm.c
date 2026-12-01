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


 target_0200eafc_a1000();



void ov005_02203854_eur_family(s32 arg0) {
    s32 var_r7;

    var_r7 = 0;
    do {
        target_0200eafc_a1000((var_r7 * 0x170) + (arg0 + 0x28a40), 0);
        var_r7 += 1;
    } while (var_r7 < 4);
}
