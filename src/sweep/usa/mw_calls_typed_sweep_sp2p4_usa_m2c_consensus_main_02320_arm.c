/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 target_02056f1c(void *, M2C_UNK *, s32);
s32 target_0205701c(void *, M2C_UNK *, u32);
s32 target_02057324(void *);
s32 target_020577b4(void *, s32, s32);
void target_02057304(void *);

s32 main_02057848_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0, s8 *arg1, u32 arg2) {
    s32 var_r3;

    var_r3 = 0;
    if ((M2C_FIELD(arg0, s32 *, 0x194) != 0) && (M2C_FIELD(arg0, s32 *, 0x19C) == 1)) {
        if (target_0205701c(((void *)arg0) + 0x54, (s32 *) arg1, arg2) == 0) {
            return 0;
        }
        if (target_02057324(arg0) == 0) {
            return 0;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x64) < (s32) M2C_FIELD(arg0, s32 *, 0x60)) {
            return 2;
        }
        target_02057304(((void *)arg0) + 0x54);
        return 1;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x64) >= (s32) M2C_FIELD(arg0, s32 *, 0x60)) {
        var_r3 = target_020577b4(arg0, (s32) arg1, (s32) arg2);
        if (var_r3 == -1) {
            return 0;
        }
        if (var_r3 == arg2) {
            return 1;
        }
        goto block_14;
    }
block_14:
    if (target_02056f1c(((void *)arg0) + 0x54, (s32 *) &arg1[var_r3], arg2 - var_r3) == 0) {
        return 0;
    }
    return 2;
}

