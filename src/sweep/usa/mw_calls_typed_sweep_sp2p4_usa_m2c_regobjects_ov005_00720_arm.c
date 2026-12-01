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
M2C_UNK target_02005bb0();
M2C_UNK target_020387d4();
M2C_UNK target_021fc004();
extern M2C_UNK target_020bfc00;
extern u8 *target_021a2b90;
s32 target_020263b8();
s32 target_020264ac();
s32 target_020264d8();
s32 target_02026714();
s32 target_020267f0();
s32 target_02202b54();
s32 target_02202b90();

s32 ov005_022004ac_usa_m2c_regobjects_sweep_sp2p4_registers_open(void *arg0, s32 arg1, s32 arg2) {
    extern M2C_UNK target_021fc004_a3846334523();
    s32 temp_r5;
    s32 var_r6;

    if (target_02202b90() != 0) {
        return 0;
    }
    temp_r5 = target_020263b8();
    var_r6 = target_020264d8();
    if ((var_r6 == 0) && (target_020264ac(temp_r5) == 0)) {
        if ((arg1 != 0) && (target_020267f0(temp_r5) != 0)) {
            var_r6 = 1;
        }
        if ((arg2 != 0) && (target_02026714(temp_r5) != 0)) {
            var_r6 = 1;
        }
        if (*target_021a2b90 != 0) {
            var_r6 = 1;
        }
    }
    if (var_r6 != 0) {
        if ((target_02202b54(arg0) != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x2534) >= 0x3C)) {
            target_020387d4(arg0);
            target_021fc004_a3846334523(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
            target_02005bb0(arg0 + 0x4BB80, 0xF);
        }
        return 1;
    }
    return 0;
}

