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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e215c;
extern M2C_UNK target_021e2164;
extern M2C_UNK target_021e216c;
extern M2C_UNK target_021e3440;
extern M2C_UNK target_021e3460;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c24;
extern s32 target_021e21ac;
extern s32 target_021e222c;
extern s32 target_021e23ac;
extern s32 target_021e25ac;
extern s32 target_021e35e4;
extern s32 target_021e3624;
extern s32 target_021e3664;
extern s32 target_021e36e4;
extern s32 target_021e3a64;
extern s32 target_021e3b64;
extern s32 target_021e4224;
extern s32 target_021e4230;
extern s32 target_021e423c;
extern s32 target_021e4248;
extern s32 target_021e4254;
extern s32 target_021e4260;
extern s32 target_021e426c;
extern s32 target_021e4278;
extern s32 target_021e4284;
extern s32 target_021e4290;
extern s32 target_021e429c;
extern s32 target_021e42b0;
extern s32 target_021e42c4;
extern u8 target_021a2b5e;
extern void *target_021cb850;
s32  target_0202e728_a3(s32, s32, s32);
s32  target_021e2044_a1(s32);
s32 target_01ff8540(void *, M2C_UNK *, s32, s32);
s32 target_0200604c(void *, s32);
s32 target_02007eb0(s32);
s32 target_02039a64(void *, void *, s32, s32);
s32 target_02039dbc(void);
s32 target_02046d6c(void *);
s32 target_0208e9f8(s32, s32, s32, s32, s32, s32);
s32 target_020b3f68(s32, s32);
s32 target_021dff98(void *, s32);
s32 target_021e20ac(void);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32 * target_0200b288(void *, M2C_UNK *, s32);
u32 * target_0200b360(void *, M2C_UNK *, s32);
void  target_0200136c_a2(M2C_UNK *, s32);
void  target_02003e9c_a3(s32, s32, s32);
void  target_02008e20_a4(void *, u16, s32, s32);
void  target_0200aa2c_a3(void *, s16, s32);
void  target_0200ea20_a3(void *, s32, s32);
void  target_0200ea20_a4(void *, s32, s32, s32);
void  target_0200ee2c_a6(void *, s32, s32, s32, s32, s32);
void  target_0200f3b4_a6(void *, s32, u16, void *, s32, s32);
void  target_020346e8_a3(void *, s32, s32);
void  target_020386ec_a2(void *, void *);
void  target_0203b55c_a4(void *, u8 *, s32, s32);
void  target_0208c368_a3(void **, s8, s32);
void  target_021e1684_a3(void *, s32, s32);
void  target_021e1984_a3(s32, s32, s32);
void target_01ff8364(void *);
void target_0200136c(M2C_UNK *);
void target_0200274c(void);
void target_02003b50(void *);
void target_02005ba4(void *, s32);
void target_02005f30(void *, s32);
void target_02005f8c(void *, s32);
void target_02007a58(s32, M2C_UNK *, s32);
void target_020085c0(s32, s32);
void target_020088e0(s32, M2C_UNK *, s32, s32);
void target_02008ddc(void *, s16, s32);
void target_02008dec(void *);
void target_02008e20(void *, u16);
void target_02008fac(void *, s32, void *);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_02009b20(M2C_UNK *);
void target_0200aa2c(void *, s16);
void target_0200aff0(s32, M2C_UNK *, s32, s32);
void target_0200c2e0(M2C_UNK *, s32);
void target_0200c390(M2C_UNK *, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_0200f274(void *, u16);
void target_02010eb0(void *, void *);
void target_020114b0(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
void target_020118bc(void *, s32, s32, s32);
void target_02011960(void *, s32, s32);
void target_02011cc8(void *, s16);
void target_02011dbc(void *, void *, s32, s32);
void target_02011ddc(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_02017330(void *);
void target_0202e688(void *);
void target_020346e8(void *, s32);
void target_02035678(void *);
void target_02035ad4(void);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_020388fc(void *, void *, s32, s32, u8, s16, s16, s32);
void target_02038de4(void *, s32);
void target_02039d9c(void *);
void target_0203a2dc(void *, u32);
void target_0203b2e8(void *);
void target_0203b55c(void *, u8 *, s32);
void target_02045e50(void *);
void target_02046ca8(void *, s32, s32, s16, s32);
void target_0208c3d0(void **, s32, s8);
void target_0208c3f0(void **, u16);
void target_021dffd4(void *);
void target_021e1684(void *);
void target_021e1d4c(void *);
void target_021e1df0(void *);
void target_021e1e60(void *);
void target_021e1f64(void *);

void ov013_021e13d8_usa_point_update(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r0;
    s32 temp_r2;
    s32 var_r0;
    void *temp_r1;

    outgoing_0 = 1;
    target_02012198(arg0 + 0xC690, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021e3440, s32 *, 0x40);
        point.y = M2C_FIELD(&target_021e3440, s32 *, 0x44) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xC744)) = point;
    }
    temp_r1 = VOL_FIELD(arg0, void **, 0x10);
    temp_r0 = VOL_FIELD(temp_r1, s32 *, 0x6C) - 1;
    if (temp_r0 >= 0) {
        var_r0 = VOL_FIELD((temp_r1 + (temp_r0 * 4)), s32 *, 0x4C);
    } else {
        var_r0 = -1;
    }
    if (var_r0 != 3) {
        target_02005f8c(&target_020ca010, 0x10);
    }
    VOL_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}
