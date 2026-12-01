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


 target_021e61b4();
 target_021e8818();
 target_021e8938();

void ov005_021e8480_usa_context(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x25DE) = 1;
    target_021e61b4(arg0);
}

void ov005_021e8714_usa_context(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x25E8);
    switch (temp_r1) {
    case 0:
        target_021e8818(arg0);
        return;
    case 1:
        target_021e8938(arg0);
        return;
    }
}

