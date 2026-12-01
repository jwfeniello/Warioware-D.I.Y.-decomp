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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_022428b0();
 target_02242908();
 target_02244208();
extern s32 target_022438b4();
extern void *target_0225580c;
extern void *target_02255810;

void ov030_022441c0_usa_m2c_sweep_sp2p4_byte(void) {
    void *temp_r0;

    temp_r0 = target_022438b4(0x10, 4);
    M2C_FIELD(temp_r0, s32 *, 0) = 0;
    M2C_FIELD(temp_r0, void **, 4) = (void *) (((void *)temp_r0) + 8);
    M2C_FIELD(temp_r0, void **, 8) = temp_r0;
    M2C_FIELD(temp_r0, s32 *, 0xC) = 0;
}

void ov030_022443a0_usa_m2c_sweep_sp2p4_natural(s32 arg0) {
    target_02242908(M2C_FIELD((target_0225580c + (arg0 * 4)), s32 *, 0x800));
}

void ov030_0224465c_usa_m2c_sweep_sp2p4_natural(u32 arg0) {
    s32 var_r4;

    var_r4 = 0;
    target_02244208();
    if (arg0 >= (u32) (target_02255810 + 0x1A0)) {
        var_r4 = 1;
    }
    target_022428b0(M2C_FIELD(((var_r4 * 0x1A0) + (s32) target_02255810), s32 *, 0x19C), arg0);
}

