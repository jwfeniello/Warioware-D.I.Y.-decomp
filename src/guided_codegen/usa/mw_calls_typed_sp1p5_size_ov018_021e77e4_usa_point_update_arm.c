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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02207820;
extern s32 target_02005ba4();
extern s32 target_02005be0();
extern s32 target_0200aa2c();
extern s32 target_0200aa6c();
extern s32 target_0200ea20();
extern s32 target_0200f610();
extern s32 target_02012198();
extern s32 target_02037c78();
extern s32 target_02037cf8();
extern s32 target_0208c240();
extern s32 target_020b3f68();
extern s32 target_020b6384();
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2bac;
extern s32 target_021a2c48;
extern s32 target_021a2c50;
extern s32 target_021de4e0();
extern s32 target_021dee6c();
extern s32 target_021def24();
extern s32 target_021e01e4();
extern s32 target_021e8754();
extern s32 target_021e977c();
extern s32 target_021e97b8();
extern s32 target_021e97f8();
extern s32 target_021e9834();
extern s32 target_021e98dc();
extern s32 target_021e9c48();
extern s32 target_021e9dac();
extern s32 target_021ea1b8();
extern s32 target_021ea40c();
extern s32 target_021ea7ec();
extern s32 target_021eaa44();
extern s32 target_021eac94();
extern s32 target_021eae58();
extern s32 target_021eaeac();
extern s32 target_021eaf00();
extern s32 target_021eaf3c();
extern s32 target_021eb160();
extern s32 target_021eb3a4();
extern s32 target_021eb4fc();
extern s32 target_021eb550();
extern s32 target_021ebd6c();
extern s32 target_021ec084();

void ov018_021e77e4_usa_point_update(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r1;
    s32 var_r5;

    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x22B34), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02207820, s32 *, 0x208);
        point.y = VOL_FIELD(&target_02207820, s32 *, 0x20C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22BE8)) = point;
    }
    var_r5 = 0;
    do {
        target_0208c240(var_r5 + 0xB, 0x10);
        var_r5 += 1;
    } while (var_r5 < 4);
    target_0208c240(0xF, 0x10);
}
