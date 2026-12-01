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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02202600;
extern s32 target_01ff8bc4();
extern s32 target_02005ba4();
extern s32 target_0200c3cc();
extern s32 target_0200d78c();
extern s32 target_0200d814();
extern s32 target_0200ea20();
extern s32 target_0200ee2c();
extern s32 target_0200ef78();
extern s32 target_0200f084();
extern s32 target_0200f144();
extern s32 target_0200f274();
extern s32 target_02011960();
extern s32 target_02012198();
extern s32 target_02012c1c();
extern s32 target_02013a84();
extern s32 target_02016860();
extern s32 target_02030fec();
extern s32 target_02031458();
extern s32 target_02031498();
extern s32 target_02037bd4();
extern s32 target_02037cf8();
extern s32 target_02038290();
extern s32 target_020388fc();
extern s32 target_02038ca0();
extern s32 target_02039814();
extern s32 target_0204f2b4();
extern s32 target_02088374();
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
extern s32 target_021cb850;
extern s32 target_021e98b0();
extern s32 target_021eb2c0();
extern s32 target_021eb38c();
extern s32 target_021eca38();
extern s32 target_021eca68();
extern s32 target_021eeca0();
extern s32 target_021efc38();
extern s32 target_021f0180();
extern s32 target_021f0d50();
extern s32 target_021f180c();
extern s32 target_021f1a80();
extern s32 target_021f1d0c();
extern s32 target_021f1dd4();
extern s32 target_021f29d0();
extern s32 target_021f2b74();
extern s32 target_021f2d0c();
extern s32 target_021f311c();
extern s32 target_021f3434();
extern s32 target_021f3518();
extern s32 target_021f35e0();
extern s32 target_021f3650();
extern s32 target_021f36b8();
extern s32 target_021f388c();
extern s32 target_021f3ae8();
extern s32 target_021f4250();
extern s32 target_021f429c();
extern s32 target_021f42e8();
extern s32 target_021f489c();
extern s32 target_021f4ea4();
extern s32 target_021f5de8();

void ov017_021ec3d4_usa_point_update(void *arg0, void *arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    target_02037bd4((s32) arg0, arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x1BE28), 2, 0x10, 0x10, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02202600, s32 *, 0x110);
        point.y = VOL_FIELD(&target_02202600, s32 *, 0x114) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1BEDC)) = point;
    }
}
