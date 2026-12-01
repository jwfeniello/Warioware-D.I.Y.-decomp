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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ef7c0;
extern s32 target_021a2c04;
extern s32 target_021a2c60;
extern s32 target_021a2cc4;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 target_021a5d24;
extern u8 target_021a2b68;
s32 target_0202c054();
s32 target_0202da58();
s32 target_02040094();
s32 target_021e9774();
void  target_021e6104_a3(void *, s32, s32);
void target_0200ea20();
void target_0200ee2c();
void target_0200ef78();
void target_0200f274();
void target_02011960();
void target_0202c010();
void target_02037bd4();
void target_02042790();
void target_020463c0();
void target_02046830();
void target_021e23e0();
void target_021e2548();
void target_021e26b0();
void target_021e5c04();
void target_021e647c();
void target_021ec7e4();

void ov002_021e2a44_usa_point_update(void *arg0, void *arg1) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    target_020463c0(arg0 + 0x21C9C, 2, 0x10, -1);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021ef7c0, s32 *, 0x3A0);
        point.y = M2C_FIELD(&target_021ef7c0, s32 *, 0x3A4) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x21D50)) = point;
    }
}
