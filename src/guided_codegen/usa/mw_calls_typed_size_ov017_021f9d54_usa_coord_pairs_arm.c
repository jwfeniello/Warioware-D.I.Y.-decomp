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
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02205524;
extern s32 target_021a2ba0;
extern s32 target_021a2ba4;
extern s32 target_021a2c64;
extern s32 target_021cb850;
s32 target_0202f5e8(s32, s32, s32, s32, s32, u8, s32, s32);
s32 target_0203039c(M2C_UNK *, s32, s32);
s32 target_02031408(s32, s32);
s32 target_02031458(s32, s32, s32);
u16 target_0203127c(s32, s32);
u8 target_02030fec(s32, s32);
void target_02005ba4(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200ee5c(void *, s32, s32, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_0200f144(void *, void *, u16, s32);
void target_0200f274(void *, u16);
void target_02012198(void *, s32, s32, s32, u8);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_021fdd2c(void *, s32, s32, s32);
void target_021fe09c(void *);
void target_021fe5a8(void *);
void target_021fe9f0(void *);
void target_021feef0(void *);
void target_021ff4e0(void *, s32);

void ov017_021f9d54_usa_coord_pairs(void *arg0, void *arg1) {
    extern void target_0200ee5c_a2268080218(void *, s32, Copy2);
    Copy2 local_0_2;


    u8 temp_r3;

    temp_r3 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (target_021a2ba4 != temp_r3) {
        target_021a2ba4 = (s32) temp_r3;
        target_021fe09c(arg0);
        target_021fe9f0(arg0);
        target_0200f144(arg0 + 0x7DD0, arg1, 8U, 4);
        local_0_2 = M2C_FIELD(&target_02205524, const Copy2 *, 0x220);
        local_0_2.word[1] = local_0_2.word[1] - 0x70;
        target_0200ee5c_a2268080218(arg0 + 0x9B10, 0, local_0_2);
        target_02005ba4(arg0 + 0x2668, 0xE);
    }
}
