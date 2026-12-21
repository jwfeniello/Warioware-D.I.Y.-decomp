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
 target_02005c24_a1000();
 target_0200aacc_a1001();
 target_0200ab0c_a1002();
 target_0200d838_a1003();
 target_0200d8f0_a1004();
 target_0200eafc_a1005();
s16 target_021f03ec_a1006();



void ov040_021ee770_eur_family(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x45BC4) = 0;
    M2C_FIELD(arg0, s8 *, 0x45BC8) = 0;
    target_0200ab0c_a1002(arg0 + 0x43280, target_021f03ec_a1006(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 5));
    M2C_FIELD(arg0, s16 *, 0x445EC) = 0;
    M2C_FIELD(arg0, s16 *, 0x445EE) = 0;
    target_0200d8f0_a1004(arg0 + 0x445FC);
    target_0200d838_a1003(arg0 + 0x445FC, 0, 0x12, 0x138, 0x92, 0);
    target_0200d838_a1003(arg0 + 0x445FC, 0x2E, 0x12, 0x138, 0x92, 1);
    target_0200d838_a1003(arg0 + 0x445FC, 0x3C, 0x12, 0xBC, 0x92, 1);
    M2C_FIELD(arg0, u8 *, 0x44604) = (u8) (M2C_FIELD(arg0, u8 *, 0x44604) & ~2);
    target_0200eafc_a1005(arg0 + 0x445D8, 1);
    target_0200aacc_a1001(arg0 + 0x45E04, 2);
    target_0200aacc_a1001(arg0 + 0x460E4, 7);
    target_0200aacc_a1001(arg0 + 0x46254, 9);
    target_02005c24_a1000(arg0 + 0x411C8, 0x202);
}
