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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK * target_020263b8();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_020ca010;
extern s32 target_020c88a0;
s32 target_0208fd10();
s32 target_02094b58();
s32 target_02094be8();
s32 target_0209c234();
u16 target_021ea1ec();
void  target_020022b0_a2();
void  target_02003e9c_a2();
void  target_020263d8_a5();
void * target_02020b98();
void target_0200283c();
void target_02005a70();
void target_02005ab4();
void target_02005cb4();
void target_02005d5c();
void target_0208fd80();
void target_021e0bbc();

void ov005_02203614_usa_m2c_callsite_size_composed(void *arg0) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[108];
    } frame;
    s32 outgoing_0;

    s32 *temp_r4;

    temp_r4 = target_020263b8();
    target_02005ab4(&target_020c97d8);
    target_02005d5c(&target_020ca010);
    target_02094be8();
    target_0200283c(&target_020c88a0);
    target_02020b98(&frame.sp4);
    target_021e0bbc(&frame.sp4);
    outgoing_0 = 0;
    target_020263d8_a5(temp_r4, (s32) &frame.sp4, 1, 0, outgoing_0);
    target_0208fd10(1);
    target_021ea1ec();
    target_02094b58();
    target_02005a70(&target_020c97d8);
    target_02005cb4(&target_020ca010);
    M2C_FIELD(&target_020c94f4, s32 *, 0xC) = 0x10;
    M2C_FIELD(&target_020c94f4, s32 *, 0x134) = 0x10;
    target_02003e9c_a2((s32) &target_020c94f4, 0x10);
    do {

    } while (target_0209c234(1) == 0);
    target_02094be8();
    target_0208fd80();
    *(s32 *)0x04001000 |= 0x10000;
    target_020022b0_a2(M2C_FIELD(arg0, void **, 0x10), 0x04001000);
}

