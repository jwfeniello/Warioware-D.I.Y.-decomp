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


 target_02094bdc();
 target_02094ec0();
 target_02097058();
 target_02097164();
 target_0209c174_a1002();
 target_0209cd48();
extern M2C_UNK target_021d73ac_a1003;
extern s32 target_0209bd08_a1000();
extern s32 target_0209c5c0();
extern s32 target_0209c66c();
extern s32 target_0209d3a4();
s32 target_020971b0();
s32 target_020971d4();
s32 target_0209bb10();
s32 target_0209c234();
s32 target_0209c254();
void target_0209c720();
void target_0209c164_a1001();



s32 main_0209be34_eur_family(s32 arg0) {
    s32 temp_r0;

    temp_r0 = target_0209bd08_a1000(arg0, target_0209c164_a1001, 0);
    M2C_FIELD(&target_021d73ac_a1003, s32 *, 0x10) = temp_r0;
    if (temp_r0 == 0) {
        target_0209c174_a1002();
    }
    return M2C_FIELD(&target_021d73ac_a1003, s32 *, 0x10);
}
