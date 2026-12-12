/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
/* NAMES END */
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
void gsifree(void *);

void main_02077b48_usa_m2c_consensus_abi_sweep_sp2p4_natural_s(s32 arg0, s32 arg1, s32 *arg2) {
    s32 var_r5;
    s32 var_r6;
    void *temp_r0;
    void *temp_r1;
    void *temp_r1_2;

    if (arg2 == NULL) {
        return;
    }
    var_r5 = 0;
    if (arg1 > 0) {
        do {
            var_r6 = 0;
            if (arg0 > 0) {
                do {
                    temp_r1 = arg2[var_r5] + (var_r6 * 0x10);
                    if (M2C_FIELD(temp_r1, s32 *, 4) == 8) {
                        temp_r0 = M2C_FIELD(temp_r1, void **, 8);
                        if (temp_r0 != NULL) {
                            gsifree(temp_r0);
                        }
                    }
                    temp_r1_2 = arg2[var_r5] + (var_r6 * 0x10);
                    if (M2C_FIELD(temp_r1_2, s32 *, 4) == 5) {
                        gsifree(M2C_FIELD(temp_r1_2, void **, 8));
                    }
                    var_r6 += 1;
                } while (var_r6 < arg0);
            }
            gsifree((void *) arg2[var_r5]);
            var_r5 += 1;
        } while (var_r5 < arg1);
    }
    gsifree(arg2);
}

