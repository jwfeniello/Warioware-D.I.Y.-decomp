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


 target_02005f8c();
 target_021effe0();
 target_021f2db0();
 target_021f5310();
 target_021f5a68();
 target_021fbcd8();
 target_021fc004();
 target_0220185c();
 target_0220193c();
 target_0220276c();
 target_02202800();
 target_022034c8();
 target_02203508();
M2C_UNK * target_020263b8();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205760;
extern M2C_UNK target_02205da0;
extern M2C_UNK target_02205db0;
extern M2C_UNK target_02205db8;
extern M2C_UNK target_02205df0;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206298;
extern M2C_UNK target_02206338;
extern s32 *target_021a2b90;
extern s32 target_021f60fc();
s32 target_020266e4();
s32 target_021f5b68();
s32 target_021f5cd0();
s32 target_022013c0();
s32 target_02202904();

s32 ov005_021f5d6c_usa_recovered_types(void) {
    s32 temp_r1;
    s32 *temp_r0;
    s32 temp_r0_2;

    temp_r0 = (void *)((u8 *)target_021a2b90 + 0xf64);
    temp_r1 = M2C_FIELD(temp_r0, s32 *, 0xc);
    temp_r0_2 = M2C_FIELD(temp_r0, s32 *, 0x8);
    if (temp_r0_2 == temp_r1) {
        return 0;
    }
    if (temp_r0_2 < temp_r1) {
        return 2;
    }
    return 1;
}
