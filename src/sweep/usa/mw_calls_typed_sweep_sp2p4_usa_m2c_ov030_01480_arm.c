/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnableIrqMask target_0209281c
#define HaltForever target_02094ec0
#define DisableIrqMask target_0209284c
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 EnableIrqMask();
 HaltForever();
 target_022430c8();
extern void *target_022557e0;
extern void *target_022557e4;
s32 DisableIrqMask();
u8 target_0208f824();

void ov030_022428b0_usa_m2c_sweep_sp2p4_natural(void *arg0, void *arg1) {
    s32 temp_r6;
    u8 temp_r0;

    temp_r6 = DisableIrqMask(1);
    temp_r0 = target_0208f824(M2C_FIELD(arg0, u8 *, 3) + 1, M2C_FIELD(arg0, u16 *, 0));
    if (temp_r0 == M2C_FIELD(arg0, u8 *, 2)) {
        HaltForever();
    }
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 3) * 4)), void **, 4) = arg1;
    M2C_FIELD(arg0, u8 *, 3) = temp_r0;
    EnableIrqMask(temp_r6);
}

u8 ov030_022429bc_usa_m2c_sweep_sp2p4_natural(s32 arg0) {
    void *var_r0;

    if (arg0 == 1) {
        var_r0 = target_022557e0;
    } else {
        var_r0 = target_022557e0 + 0xC;
    }
    return M2C_FIELD(var_r0, u8 *, 9);
}

void ov030_0224312c_usa_m2c_sweep_sp2p4_natural(s32 arg0) {
    target_022430c8((void *) ((0x30 * arg0) + (s32) (target_022557e4 + 0x610)));
}

