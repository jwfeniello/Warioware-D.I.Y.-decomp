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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_01ff87cc();
 target_02005ba4();
 target_020302c0();
 target_020304f0();
 target_02030688();
 target_0203075c();
 target_020307c4();
 target_021e2acc();
 target_021e7014();
 target_021e7150();
 target_021e74ec();
 target_021e787c();
 target_021e7c8c();
 target_021e8370();
 target_021e8460();
 target_021e8c5c();
 target_021e914c();
extern M2C_UNK *target_021cb850;
extern M2C_UNK target_021cad24;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
s32 target_0200aa84();

void ov012_021e5c40_usa_m2c_sweep_dsi12_byte(void *arg0) {
    s16 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r1) {
    case 0:
        if (target_021a2ca8 == 0) {
            target_020302c0(M2C_FIELD(&target_021cad24, s32 *, 0xB2C));
            target_021e7014(arg0);
            target_021e8460(arg0);
            target_021e8370(arg0, 0);
        }
        break;
    case 1:
        target_021e2acc(arg0, 0);
        target_020304f0(M2C_FIELD(&target_021cad24, s32 *, 0xB2C));
        target_021e8c5c(arg0);
        target_021e914c(arg0);
        break;
    case 2:
        if (target_021a2ca4 == 0) {
            target_02030688(target_021cb850);
            target_0203075c(target_021cb850);
            target_021e7014(arg0);
            target_01ff87cc(((void *)arg0) + 0x2618, 0x18, target_0200aa84(((void *)arg0) + 0x17A3C) << 7);
            target_021e7150(arg0);
            target_021e8460(arg0);
        } else {
            target_020307c4(M2C_FIELD(&target_021cad24, s32 *, 0xB2C));
            target_021e74ec(arg0);
        }
        break;
    }
    target_021e787c(arg0);
    target_021e7c8c(arg0);
    target_02005ba4(((void *)arg0) + 0x285C, 0x24);
}

