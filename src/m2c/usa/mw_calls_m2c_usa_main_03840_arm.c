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


 target_02092634();
 target_020928a8();
 target_020928dc();
 target_02092fe8();
 target_02093e80();
 target_02093ee8();
 target_02093fec();
 target_0209420c();
 target_02094220();
 target_02094324();
 target_0209432c();
 target_02094334();
 target_02094b10();
 target_02094c04();
 target_02094d34();
 target_02095e8c();
 target_02097058();
 target_0209b6b0();
 target_0209db14();
 target_020a5c94();
M2C_UNK * target_02094080();
extern s32 target_0209393c();
extern s32 target_021d48d8;
s32 target_02094164();

void main_02093ea0_usa_m2c(void) {
    target_02093ee8();
    target_02097058();
    target_020928dc();
    target_02093fec();
    target_02092634();
    target_020928a8();
    target_02094334();
    target_02095e8c();
    target_02094b10();
    target_02094d34();
    target_02092fe8();
    target_02094c04();
    target_020a5c94();
    target_0209db14();
    target_0209b6b0();
    target_02093e80();
}

void main_02093fec_usa_m2c(void) {
    target_0209420c(2, target_02094080(2U));
    target_02094220(2, target_02094164(2U));
    if ((M2C_FIELD(&target_021d48d8, s32 *, 4) != 0) && (((s32) target_0209393c() & 3) != 1)) {
        return;
    }
    target_02094324(0x0200002B);
    target_0209432c(0x023E0021);
}

