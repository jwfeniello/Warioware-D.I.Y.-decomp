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
M2C_UNK target_020268f8_a1002();
extern M2C_UNK target_02204ec8_a1007;
extern M2C_UNK target_02204ee0_a1008;
extern M2C_UNK target_02204eec_a1009;
extern M2C_UNK target_02206320_a1010;
extern s32 target_021a3880_a1003;
extern s32 target_021a38d0_a1005;
extern s8 *target_021a3890_a1004;
s32 target_02026484_a1000();
s32 target_0202689c_a1001();
void * target_021ee3ac_a1006();



void ov005_021ef3bc_eur_family(void *arg0) {
    s32 temp_r4;
    s32 var_r0;
    void *temp_r0;

    if (target_0202689c_a1001(target_02026484_a1000(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02206320_a1010, const Copy2 *, 0x910);
    temp_r4 = target_02026484_a1000();
    temp_r0 = target_021ee3ac_a1006(arg0, target_021a3880_a1003, target_021a38d0_a1005);
    M2C_FIELD(target_021a3890_a1004, M2C_UNK **, 0x8C0) = &target_02204ec8_a1007;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8C4) = 6;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8C8) = 0;
    M2C_FIELD(target_021a3890_a1004, M2C_UNK **, 0x8D0) = &target_02204eec_a1009;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8D4) = 2;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8D8) = 0;
    target_020268f8_a1002(temp_r4, &target_02204ee0_a1008, M2C_FIELD(temp_r0, s32 *, 4), target_021a3890_a1004 + 0x8C0, 2);
}
