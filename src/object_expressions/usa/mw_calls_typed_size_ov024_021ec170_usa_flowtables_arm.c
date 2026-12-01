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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


extern M2C_UNK target_021efb10;
extern M2C_UNK target_021efb14;
extern M2C_UNK target_021efb18;
extern M2C_UNK target_021efb1c;
extern M2C_UNK target_021efb20;
s16  target_021ef6ec_a3(s32, s32, s32);
s32 target_0200c4b8(s32, s32, s32, s32, s32);
void  target_0200aa6c_a3(void *, s32, s32);
void target_021ef100(void *, s32);
void target_021ef180(void *, s32);
void target_021ef200(void *, s32);
void target_021ef2e0(void *, s32);
void target_021ef5f8(void *, s32);

void ov024_021ec170_usa_flowtables(void *arg0, s32 arg1) {
    s32 outgoing_0;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 < 0x3D) {
        outgoing_0 = M2C_FIELD(arg0, s32 *, 0x44750);
        M2C_FIELD(arg0, s32 *, 0x44748) = target_0200c4b8(temp_r4, 0, 0x3C, M2C_FIELD(arg0, s32 *, 0x4474C), outgoing_0);
    }
    if (temp_r4 >= 0x5B) {
        target_0200aa6c_a3(arg0 + 0x43280, (s32) target_021ef6ec_a3((s32) arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 6), (s32) (arg0 + 0x3280));
    } else if (temp_r4 >= 0x3D) {
        target_0200aa6c_a3(arg0 + 0x43280, (s32) target_021ef6ec_a3((s32) arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 4), (s32) (arg0 + 0x3280));
    }
    for (var_r3 = 0; var_r3 < 0xE; var_r3 += 1) {
    temp_r5 = var_r3 * 0x14;
    if (temp_r4 <= (s32) *(u32 *)((u8 *)&target_021efb10 + (temp_r5))) {
        target_021ef100(arg0, *(u32 *)((u8 *)&target_021efb14 + (temp_r5)));
        temp_r4_2 = *(u32 *)((u8 *)&target_021efb18 + (temp_r5));
        target_021ef200(arg0, temp_r4_2);
        target_021ef180(arg0, *(u32 *)((u8 *)&target_021efb1c + (temp_r5)));
        target_021ef2e0(arg0, *(u32 *)((u8 *)&target_021efb20 + (temp_r5)));
        if (temp_r4_2 != 0) {
            target_021ef5f8(arg0, 0);
            return;
        }
        target_021ef5f8(arg0, 1);
        return;
    }
    }
    return;
}

