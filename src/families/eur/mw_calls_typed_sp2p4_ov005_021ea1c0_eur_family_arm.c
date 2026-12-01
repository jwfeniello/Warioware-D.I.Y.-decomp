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
M2C_UNK target_021e9674_a1001();
M2C_UNK target_021e9794_a1002();
M2C_UNK target_021fc9ac_a1003();
M2C_UNK target_021fcfb0_a1004();
M2C_UNK target_021fbd50();
M2C_UNK target_0220193c();
M2C_UNK target_02203ae0_a1005();
extern M2C_UNK target_020c08ec_a1000;
extern M2C_UNK target_02206320_a1006;
extern M2C_UNK target_02205248;
extern M2C_UNK target_02205c70;
extern M2C_UNK target_02205c78;
extern M2C_UNK target_02205cc0;
extern M2C_UNK target_02207010_a1007;
extern M2C_UNK target_022063d8;
extern s32 target_021a2b34;
s32 target_0201dc28();
s32 target_021fc1d8();



void ov005_021ea1c0_eur_family(void *arg0) {
    s32 temp_r0;

    target_021fcfb0_a1004(arg0, M2C_FIELD(&target_02207010_a1007, const Copy2 *, 0x0), 0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x25E8);
    switch (temp_r0) {
    case 0:
        target_021e9674_a1001(arg0);
        break;
    case 1:
        target_021e9794_a1002(arg0);
        break;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02206320_a1006, const Copy2 *, 0xce8);
    target_021fc9ac_a1003(arg0);
    target_02203ae0_a1005(arg0, M2C_FIELD(&target_020c08ec_a1000, const Copy2 *, 0x0));
}
