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
extern M2C_UNK target_02202600;
extern s32 target_01ff8ab0();
extern s32 target_020011ec();
extern s32 target_02005ba4();
extern s32 target_02005bbc();
extern s32 target_02005be0();
extern s32 target_02008fe0();
extern s32 target_0200f084();
extern s32 target_02012198();
extern s32 target_02012c1c();
extern s32 target_02016860();
extern s32 target_020168f8();
extern s32 target_0202eed8();
extern s32 target_02030404();
extern s32 target_02031070();
extern s32 target_020310a4();
extern s32 target_0203127c();
extern s32 target_0203135c();
extern s32 target_02031458();
extern s32 target_02037970();
extern s32 target_02037ad4();
extern s32 target_02037c78();
extern s32 target_02037cf8();
extern s32 target_0208a1cc();
extern s32 target_0208b098();
extern s32 target_0208b7c8();
extern s32 target_02091228();
extern s32 target_020ab428();
extern s32 target_020b68d0();
extern s32 target_021a0ae4;
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021cb850;
extern s32 target_021e4ff0();
extern s32 target_021f2aa4();
extern s32 target_021f34a4();
extern s32 target_021f3720();
extern s32 target_021f37f0();
extern s32 target_021f388c();
extern s32 target_021f3944();
extern s32 target_021f39f8();
extern s32 target_021f3ae8();
extern s32 target_021f4238();
extern s32 target_021f4334();
extern s32 target_021f5ec8();
extern u32 target_021a2c94;

void ov017_021ee18c_usa_point_update(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x1BE28), 2, 0x10, 0x10, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02202600, s32 *, 0x3A8);
        point.y = VOL_FIELD(&target_02202600, s32 *, 0x3AC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1BEDC)) = point;
    }
}
