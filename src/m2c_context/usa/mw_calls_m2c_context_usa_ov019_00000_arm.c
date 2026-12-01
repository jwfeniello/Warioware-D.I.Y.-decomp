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


 target_02030054();
 target_0203013c();
extern M2C_UNK target_021b5d24;
extern s32 target_021c5d24;

void ov019_021e0270_usa_context(s32 arg0, s32 arg1, s32 arg2) {
    target_02030054((s32) &target_021b5d24, (void *) target_021c5d24, arg1, arg1, arg2);
}

void ov019_021e02bc_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    target_0203013c((s32) &target_021b5d24, (void *) target_021c5d24, arg1, arg1, arg2, arg3);
}

