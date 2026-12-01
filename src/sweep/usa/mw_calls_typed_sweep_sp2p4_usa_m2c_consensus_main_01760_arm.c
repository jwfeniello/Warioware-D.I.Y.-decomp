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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 target_0203cc40(void *);
s32 target_0203cd60(void *);
void target_02005ba4(void *, s32);
void target_0200ee2c(void *, s32);
void target_0203b2b8(void *, s32);

void main_0203ba58_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0, void *arg1) {
    u8 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (M2C_FIELD(arg0, s32 *, 0xB4D4) == temp_r1) {
        return;
    }
    target_0203b2b8(arg0, (s32) temp_r1);
    target_02005ba4(((void *)arg0) + 0x6D8, 0x15);
}

void main_0203c970_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r2;
    s32 var_r1;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0xB4D0);
    switch (temp_r2) {
    case 0:
        if ((M2C_FIELD(arg0, u8 *, 0xB626) != 0) || (target_0203cd60(arg0) == 0) || (M2C_FIELD(arg0, u8 *, 0xB54C) != 0) || (((u32) (M2C_FIELD(arg0, u8 *, 0xAF30) << 0x1C) >> 0x1F) != 0)) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        target_0200ee2c(((void *)arg0) + 0xAC30, var_r1);
        return;
    case 1:
        target_0200ee2c(((void *)arg0) + 0xAC30, target_0203cc40(arg0));
        return;
    }
}

