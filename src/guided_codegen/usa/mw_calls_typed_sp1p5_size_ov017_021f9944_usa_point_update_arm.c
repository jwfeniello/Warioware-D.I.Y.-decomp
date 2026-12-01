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
extern M2C_UNK target_020c975c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02205524;
extern s32 target_02005ba4();
extern s32 target_02005bbc();
extern s32 target_02005be0();
extern s32 target_0200aa2c();
extern s32 target_0200c3cc();
extern s32 target_0200e360();
extern s32 target_0200e460();
extern s32 target_0200e47c();
extern s32 target_0200e4a4();
extern s32 target_0200ea20();
extern s32 target_0200ee2c();
extern s32 target_0200ee5c();
extern s32 target_0200f084();
extern s32 target_0200f144();
extern s32 target_0200f274();
extern s32 target_02011960();
extern s32 target_02012198();
extern s32 target_020176c4();
extern s32 target_0202f5e8();
extern s32 target_0203039c();
extern s32 target_02030964();
extern s32 target_02030fec();
extern s32 target_02031018();
extern s32 target_02031200();
extern s32 target_0203127c();
extern s32 target_0203135c();
extern s32 target_02031408();
extern s32 target_02031458();
extern s32 target_02037bd4();
extern s32 target_0203b2b8();
extern s32 target_0203b330();
extern s32 target_0203b350();
extern s32 target_020b4174();
extern s32 target_020b6384();
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2ba0;
extern s32 target_021a2ba4;
extern s32 target_021a2c64;
extern s32 target_021cb850;
extern s32 target_021fa038();
extern s32 target_021fa688();
extern s32 target_021faa54();
extern s32 target_021fb984();
extern s32 target_021fd548();
extern s32 target_021fd698();
extern s32 target_021fdac4();
extern s32 target_021fdb10();
extern s32 target_021fdb5c();
extern s32 target_021fdba8();
extern s32 target_021fdd2c();
extern s32 target_021fde64();
extern s32 target_021fdf0c();
extern s32 target_021fe008();
extern s32 target_021fe09c();
extern s32 target_021fe128();
extern s32 target_021fe188();
extern s32 target_021fe200();
extern s32 target_021fe324();
extern s32 target_021fe5a8();
extern s32 target_021fe8a8();
extern s32 target_021fe98c();
extern s32 target_021fe9f0();
extern s32 target_021feef0();
extern s32 target_021fefa4();
extern s32 target_021ff044();
extern s32 target_021ff0c4();
extern s32 target_021ff414();
extern s32 target_021ff4e0();
extern u64 target_020b4174_pair();

void ov017_021f9944_usa_point_update(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    target_021a2ba0 = VOL_FIELD(arg0, s32 *, 0xFBD0);
    outgoing_0 = 0;
    target_02037bd4((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    VOL_FIELD(arg0, u8 *, 0x277C) = (u8) (VOL_FIELD(arg0, u8 *, 0x277C) & ~1);
    VOL_FIELD(arg0, u8 *, 0x28EC) = (u8) (VOL_FIELD(arg0, u8 *, 0x28EC) & ~1);
    VOL_FIELD(arg0, u8 *, 0x2BCC) = (u8) (VOL_FIELD(arg0, u8 *, 0x2BCC) & ~1);
    VOL_FIELD(arg0, u8 *, 0x2D3C) = (u8) (VOL_FIELD(arg0, u8 *, 0x2D3C) & ~1);
    VOL_FIELD(arg0, u8 *, 0x318C) = (u8) ((VOL_FIELD(arg0, u8 *, 0x318C) & ~1) | 1);
    VOL_FIELD(arg0, u8 *, 0x32FC) = (u8) ((VOL_FIELD(arg0, u8 *, 0x32FC) & ~1) | 1);
    VOL_FIELD(arg0, u8 *, 0x346C) = (u8) (VOL_FIELD(arg0, u8 *, 0x346C) & ~1);
    outgoing_0 = 4;
    target_0200f084(arg0 + 0xA918, 0x48, 0, 8U, (u8) outgoing_0);
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    target_0200f274(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02205524, s32 *, 0x238);
        point.y = VOL_FIELD(&target_02205524, s32 *, 0x23C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
}
