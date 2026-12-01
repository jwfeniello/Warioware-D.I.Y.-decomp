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


M2C_UNK * target_020263b8(void);
M2C_UNK target_0209561c();
M2C_UNK target_020ab428();
M2C_UNK target_0223b89c();
M2C_UNK target_0223b8b4();
M2C_UNK target_022433a8();
M2C_UNK target_02243454();
M2C_UNK target_02245f68();
extern M2C_UNK target_020b7d60;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021cc998;
extern M2C_UNK target_021e17a0;
extern M2C_UNK target_021ef7c0;
extern M2C_UNK target_02202600;
extern M2C_UNK target_02203b08;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_0224ebe2;
extern M2C_UNK target_0224f604;
extern M2C_UNK target_0224f644;
extern M2C_UNK target_0224f664;
extern M2C_UNK target_0224f684;
extern M2C_UNK target_0224f6a0;
extern M2C_UNK target_02252a08;
extern M2C_UNK target_0225574c;
extern M2C_UNK target_0225584c;
extern s32 target_020c0b64;
extern s32 target_021a2760;
extern s32 target_021a2c04;
extern s32 target_021a2c28;
extern s32 target_021a2c60;
extern s32 target_021a2ca0;
extern s32 target_021a2d24;
extern s32 target_021a5d24;
extern s32 target_021b5d24;
extern s32 target_021cc990;
extern s32 target_02203b80;
extern s32 target_0224606c();
extern s32 target_022460c8();
extern s8 target_02256294;
extern u16 *target_022557c0;
extern u32 target_021a2c94;
extern u64 target_020b4174_pair();
extern u8 target_021a2b6e;
extern void *target_021a2b90;
s32 target_02026814(s32, M2C_UNK *, void *, s32, u8 *);
s32 target_0202da58(void *);
s32 target_020310a4(s32, s32, s32);
s32 target_02031458(s32, s32, s32);
s32 target_0204ce94(void **, s32 *, u32 *);
s32 target_0205db20();
s32 target_0205dcb0();
s32 target_02098d78(M2C_UNK *, s32);
s32 target_02098dc0(M2C_UNK *);
s32 target_020a1f60(M2C_UNK *, s32 *, u32);
s32 target_020a2450(void *, void *);
s32 target_020b3f68(s32, s32);
s32 target_020b4174(s32, s32);
s32 target_02218df8();
s32 target_02245634();
s32 target_02245f50();
s32 target_02245f94();
s32 target_02246fc0(void *, s32 *);
s32 target_022471a4(void *, s32, s8 *, s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
s8 * target_022123ec();
u32 target_0200e360(void *);
u32 target_0208f7e8();
u32 target_020a1ee0(M2C_UNK *);
u32 target_020ab40c();
u32 target_021f08d0(s32);
u32 target_022141e4();
u8 target_0204c6d4(void **, u8 *, u32 *);
void * target_02048db8(M2C_UNK *, u32);
void * target_02218530();
void target_02005ba4(void *, s32);
void target_02005bbc(void *, s32);
void target_02005be0(void *, s32);
void target_02005f8c(void *, s32);
void target_0200aa2c(void *, s16);
void target_0200d75c(s16, u8, s32, s32, s32, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_02033140(void *);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_020386ec(void *, void *, s32, s32);
void target_02038880(void *, s16, s16, u16, u16, s16, s16, u16, u16, void *, s32, s32, s32, s32, s32, s32, s16);
void target_020400f8(void *);
void target_0208fdc8(u16, s32, s32);
void target_0208fe30(s32);
void target_02091324(void *, void *, s32, s32, s32, s32);
void target_0209528c(s32);
void target_02098a98(M2C_UNK *);
void target_021defd8(void *);
void target_021e0ae8(void *);
void target_021e296c(void *);
void target_021e2abc(s32);
void target_021e3268(void *, s32);
void target_021e3358(void *, s32);
void target_021e3684(void *, s32);
void target_021e37c4(void *, s32);
void target_021e3dec(void *);
void target_021e4064(void *, u32);
void target_021e4664(s32 *, s32, s32);
void target_021e65f4(void *, s32);
void target_021ea950(void *, M2C_UNK *);
void target_021eab08(void *, M2C_UNK *);
void target_021f51f4(void *);
void target_02236414();
void target_022365b0();
void target_02236a88();
void target_022472a0(s8 *, s8 *);

void ov002_021e4448_usa_point_update(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    target_02005ba4(arg0 + 0x120, 9);
    M2C_FIELD(arg0, u8 *, 0x59) = (u8) ((M2C_FIELD(arg0, u8 *, 0x59) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    target_020400f8(arg0 + 0x18128);
    outgoing_0 = 1;
    target_02012198(arg0 + 0x2208C, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021ef7c0, s32 *, 0x2A8);
        point.y = M2C_FIELD(&target_021ef7c0, s32 *, 0x2AC) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x22140)) = point;
    }
}
