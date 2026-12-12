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
extern s32 target_020c77c0;
extern s32 target_020c77c4;
extern s32 target_020c77cc;
extern s32 target_020c77d4;
extern s32 target_020c77e0;
extern s32 target_020c77e4;
s32 target_02055e04();
s32 target_02055e84();
s32 target_02055f18();
s32 target_020560a0();
void gsifree();

void main_02077458_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r6;

    target_02055e04(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77c4);
    var_r6 = 0;
    if (arg2 > 0) {
        do {
            target_02055f18(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77cc, *(s32 *)((u8 *)arg1 + (var_r6 * 4)));
            var_r6 += 1;
        } while (var_r6 < arg2);
    }
    target_02055e84(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77c4);
}

void main_020774cc_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r6;

    target_02055e04(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77d4);
    var_r6 = 0;
    if (arg2 > 0) {
        do {
            target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77e0, *(s32 *)((u8 *)arg1 + (var_r6 * 4)));
            var_r6 += 1;
        } while (var_r6 < arg2);
    }
    target_02055e84(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77d4);
}

void main_02077540_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r6;

    target_02055e04(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77e4);
    var_r6 = 0;
    if (arg2 > 0) {
        do {
            target_020560a0(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77e0, *(s32 *)((u8 *)arg1 + (var_r6 * 4)));
            var_r6 += 1;
        } while (var_r6 < arg2);
    }
    target_02055e84(M2C_FIELD(arg0, u8 **, 0x18), &target_020c77c0, &target_020c77e4);
}

void main_02077b48_usa_m2c_consensus_access_sweep_sp2p4_calls_s(s32 arg0, s32 arg1, s32 *arg2) {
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

