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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ecd00;
extern M2C_UNK target_021ef1d0;
extern s32 target_01ff81c4();
extern s32 target_01ff81fc();
extern s32 target_01ff82f0();
extern s32 target_01ff8398();
extern s32 target_01ff8724();
extern s32 target_0200136c();
extern s32 target_02005ba4();
extern s32 target_02005f8c();
extern s32 target_02008e20();
extern s32 target_02008fe0();
extern s32 target_02009380();
extern s32 target_0200aa84();
extern s32 target_0200c3cc();
extern s32 target_0200e4a4();
extern s32 target_0200ea20();
extern s32 target_0200ee2c();
extern s32 target_0200ee5c();
extern s32 target_0200ef78();
extern s32 target_0200f084();
extern s32 target_0200f144();
extern s32 target_0200f274();
extern s32 target_02011960();
extern s32 target_02012198();
extern s32 target_020176c4();
extern s32 target_0202efe4();
extern s32 target_0202f1a8();
extern s32 target_02030328();
extern s32 target_02031018();
extern s32 target_02031188();
extern s32 target_02031200();
extern s32 target_0203135c();
extern s32 target_02031458();
extern s32 target_020376c4();
extern s32 target_02037970();
extern s32 target_02037ad4();
extern s32 target_02037bd4();
extern s32 target_02038ca0();
extern s32 target_021a0ae4;
extern s32 target_021a2c98;
extern s32 target_021a2ca8;
extern s32 target_021cb850;
extern s32 target_021e7318();
extern s32 target_021e74ec();
extern s32 target_021e75e4();
extern s32 target_021e8460();
extern s32 target_021e87d4();
extern s32 target_021e896c();
extern s32 target_021e94fc();
extern s32 target_021e95a0();
extern s32 target_021ef33c;
extern u8 target_021a2b66;

void ov012_021e4314_usa_point_update(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    outgoing_0 = 0;
    target_02037bd4((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    target_02011960(arg0 + 0x1800C, 0, VOL_FIELD(arg0, s32 *, 0x1E824));
    target_0200ee2c(arg0 + 0x18AF4, 0);
    VOL_FIELD(arg0, u8 *, 0xCB0) = (u8) (VOL_FIELD(arg0, u8 *, 0xCB0) & ~1);
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    target_0200f274(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0x3B8);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0x3BC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
}
