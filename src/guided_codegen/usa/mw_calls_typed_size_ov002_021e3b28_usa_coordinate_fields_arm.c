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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK target_02005ba4();
M2C_UNK target_0200ea20();
M2C_UNK target_0200ef78();
M2C_UNK target_0200f274();
M2C_UNK target_020116a4();
M2C_UNK target_02011960();
M2C_UNK target_0202a478();
M2C_UNK target_0202c010();
M2C_UNK target_0202c25c();
M2C_UNK target_0202d760();
M2C_UNK target_02037bd4();
M2C_UNK target_0203812c();
M2C_UNK target_02038290();
M2C_UNK target_02038880();
M2C_UNK target_020388fc();
M2C_UNK target_020401b0();
M2C_UNK target_020402d4();
M2C_UNK target_02042790();
M2C_UNK target_020463c0();
M2C_UNK target_02046830();
M2C_UNK target_021e23e0();
M2C_UNK target_021e2548();
M2C_UNK target_021e59cc();
M2C_UNK target_021e5c04();
M2C_UNK target_021e5ce4();
M2C_UNK target_021e6104();
M2C_UNK target_021e63c8();
M2C_UNK target_021e647c();
M2C_UNK target_021e69a8();
M2C_UNK target_021e72a0();
M2C_UNK target_021e74ac();
M2C_UNK target_021e9b38();
M2C_UNK target_021eb1ec();
M2C_UNK target_021eb2c8();
M2C_UNK target_021ec7e4();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c0588;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5a97;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ef7c0;
extern s32 target_021a2b94;
extern s32 target_021a2bdc;
extern s32 target_021a2be0;
extern s32 target_021a2c04;
extern s32 target_021a2c7c;
extern s32 target_021a2cc0;
extern s32 target_021a2cc4;
extern s32 target_021a5850;
extern s32 target_021e26b0();
extern s8 target_020c0b56;
extern u32 target_021a2c60;
extern u8 target_021a2b68;
s32 target_0200c3cc();
s32 target_0202a48c();
s32 target_0202c054();
s32 target_0202da58();
s32 target_02040038();
s32 target_02040060();
s32 target_02040094();
s32 target_021de4e0();
s32 target_021e9774();
s32 target_021e97a4();
s32 target_021ec65c();
s32 target_021ec6a8();
s32 target_021ec6dc();
u32 target_0200ee2c();
void * target_020b6384();
void * target_021eb42c();
void target_021e4448();

void ov002_021e3b28_usa_coordinate_fields(void *arg0, M2C_UNK arg1) {
    Copy2 local_4_2;



    if (((s32) target_021a2cc4 >= 0) && ((s32) target_021a2cc4 < 0x16)) {
        target_02037bd4(arg0, arg1, 0, 1, 0);
        local_4_2 = M2C_FIELD(&target_021ef7c0, const Copy2 *, 0x2E8);
        local_4_2.word[1] -= 0x70;
        target_021e63c8(arg0, local_4_2, 0);
    }
}
