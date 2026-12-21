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
M2C_UNK target_02026830_a1001();
extern M2C_UNK target_02203ae0;
extern M2C_UNK target_02204e94_a1004;
extern M2C_UNK target_02203b18;
extern M2C_UNK target_02206320_a1005;
extern M2C_UNK target_0220966c_a1006;
extern void *target_021a3890_a1003;
s32 target_02026484_a1000();
s32 target_020266e4();
s32 target_0202684c_a1002();
s32 target_020267d0();



void ov005_021ebacc_eur_family(void *arg0) {
    s32 temp_r5;

    temp_r5 = target_02026484_a1000();
    if (target_0202684c_a1002() != 0) {
        M2C_FIELD(target_021a3890_a1003, s8 *, 0x1041) = 1;
        M2C_FIELD(target_021a3890_a1003, s8 *, 0x1042) = 1;
    } else {
        target_02026830_a1001(temp_r5, &target_02204e94_a1004, &target_0220966c_a1006, &target_0220966c_a1006);
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02206320_a1005, const Copy2 *, 0x448);
}
