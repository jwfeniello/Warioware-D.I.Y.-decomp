/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK target_0224f2ac;
extern M2C_UNK target_02252744;
extern s32 MemFill32_0209561c();
extern s32 target_0209efa0();
extern s32 target_020a6238();
extern s32 target_02211974();
extern void *target_02252734;
u32 target_0220f58c();

s32 ov030_0220f598_usa_m2c_verified_sweep_sp2p4_natural(void *arg0, void *arg1, u16 arg2, s32 arg3) {
    s32 var_r0;

    if (arg1 == NULL) {
        return -1;
    }
    target_02252734 = arg0;
    MemFill32_0209561c((u32) target_02252734, 0, target_0220f58c());
    M2C_FIELD(target_02252734, s32 *, 0x1A90) = 0;
    M2C_FIELD(target_02252734, s16 *, 0x1A94) = 0;
    target_020a6238(target_02252734 + 0x1A96, 0xA001U);
    var_r0 = target_0209efa0(target_02252734, arg1, arg2, arg3);
    if (var_r0 == 2) {
        var_r0 = 0;
    }
    return var_r0;
}

s32 ov030_0220ffec_usa_m2c_verified_sweep_sp2p4_natural(void) {
    M2C_UNK (*temp_r4)(M2C_UNK *, void *, M2C_UNK);
    u8 *temp_r0;

    if (M2C_FIELD(&target_02252744, void **, 8) == NULL) {
        return (s32) M2C_FIELD(&target_02252744, void **, 8);
    }
    temp_r0 = M2C_FIELD(M2C_FIELD(&target_02252744, void **, 8), u8 **, 0x1314);
    temp_r4 = M2C_FIELD(M2C_FIELD(&target_02252744, void **, 8), M2C_UNK (**)(M2C_UNK *, void *, M2C_UNK), 0x1210);
    if (temp_r0 != NULL) {
        target_02211974(temp_r0);
    }
    temp_r4(&target_0224f2ac, M2C_FIELD(&target_02252744, void **, 8), 0);
    M2C_FIELD(&target_02252744, void **, 8) = NULL;
    return (s32) &target_02252744;
}

