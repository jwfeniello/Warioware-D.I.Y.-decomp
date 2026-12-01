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


 target_0200a90c();
 target_0200f6b4();
 target_0200ffe0();
 target_02011960();
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c0588;
extern s32 target_020b6384();

void main_0200fa60_usa_recovered_types(void *arg0, s32 arg1) {
    s32 var_r0;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    var_r0 = arg1;
    if (arg1 != 0) {
        var_r0 = target_020b6384((s32 *) var_r0, (s32) &target_020c0544, (s32) &target_020c0588, -1);
    }
    if (var_r0 == 0) {
        return;
    }
    target_02011960((void *) var_r0, (s32) M2C_FIELD(arg1, u8 *, 0xBC), 0);
}
