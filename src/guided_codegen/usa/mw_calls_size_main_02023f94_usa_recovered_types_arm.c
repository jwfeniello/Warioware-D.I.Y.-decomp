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


 target_02020b8c();
 target_020230f0();
 target_02023130();
 target_02023464();
 target_020234d8();
 target_02023524();
 target_0202359c();
 target_02023970();
 target_020239a8();
 target_020239dc();
 target_02023a14();
 target_02025320();
 target_02215b30();
 target_02215d24();
 target_02215d88();
 target_02215dd8();
 target_02216230();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c0b30;
extern M2C_UNK target_020c0b38;
s32 target_0202324c();
s32 target_02025094();
s32 target_020250c4();
s32 target_02215a34();
s32 target_02215ee8();
s32 target_0221605c();
s32 target_022162bc();

void main_02023f94_usa_recovered_types(u8 *arg0) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = target_0202359c(arg0, 1, 1);
    switch (temp_r0) {
    case 2:
        return;
    default: case 3:
    case 1:
        if (target_02025094(arg0) == 0) {
            return;
        }
        if (M2C_FIELD(arg0, u8 *, 0xF66) != 0) {
            if (target_022162bc() == 1) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 != 0) {
                M2C_FIELD(arg0, u8 *, 0xF66) = 0U;
                if (M2C_FIELD(arg0, u8 *, 0xF6C) != 0) {
                    if (M2C_FIELD(arg0, s32 *, 0xF84) != 0) {
                        target_02023970(arg0);
                    }
                    M2C_FIELD(arg0, u8 *, 0xF6C) = 0U;
                    return;
                }
            }
            return;
        }
        target_02023524(arg0, 0);
        M2C_FIELD(arg0, s8 *, 0xF64) = 0;
        M2C_FIELD(arg0, u8 *, 0xF6C) = 0U;
        M2C_FIELD(arg0, s8 *, 0xF6D) = 0;
        target_02023a14(arg0);
        return;
    }
}
