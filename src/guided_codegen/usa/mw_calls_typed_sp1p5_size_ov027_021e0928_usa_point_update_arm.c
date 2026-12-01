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
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e1454;
extern M2C_UNK target_021e145c;
extern M2C_UNK target_021e2180;
extern M2C_UNK target_021e236c;
extern M2C_UNK target_021e24fc;
extern M2C_UNK target_021e255c;
extern M2C_UNK target_021e25cc;
extern s32 target_0200138c();
extern s32 target_0200274c();
extern s32 target_020059b4();
extern s32 target_02005b54();
extern s32 target_02005b70();
extern s32 target_02005ba4();
extern s32 target_020060e8();
extern s32 target_020061c8();
extern s32 target_0200aa2c();
extern s32 target_0200ea20();
extern s32 target_0200efac();
extern s32 target_0200feb4();
extern s32 target_02011758();
extern s32 target_02011960();
extern s32 target_02011f90();
extern s32 target_02012198();
extern s32 target_02012898();
extern s32 target_020263a8();
extern s32 target_020263b8();
extern s32 target_0202645c();
extern s32 target_02034698();
extern s32 target_020346b8();
extern s32 target_020346c0();
extern s32 target_020346e8();
extern s32 target_02035084();
extern s32 target_02035ad4();
extern s32 target_02037bd4();
extern s32 target_0208c368();
extern s32 target_0208c3b0();
extern s32 target_0208c3d0();
extern s32 target_0208c3f0();
extern s32 target_0208e9f8();
extern s32 target_020b3f68();
extern s32 target_020b5f70();
extern s32 target_021e04c4();
extern s32 target_021e0990();
extern s32 target_021e0fd8();
extern s32 target_021e1030();
extern s32 target_021e1204();
extern s32 target_021e1280();
extern u32 target_020ca010;
extern void *target_021cb850;

void ov027_021e0928_usa_point_update(void *arg0, void *arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    target_02037bd4((s32) arg0, arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0xD050), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e2180, s32 *, 0xA0);
        point.y = VOL_FIELD(&target_021e2180, s32 *, 0xA4) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xD104)) = point;
    }
}
