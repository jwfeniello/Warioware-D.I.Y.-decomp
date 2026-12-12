/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdUpdateSceneControls main_0204bf48_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define DynamicCast target_020b6384
#define UpdateSceneControls_021ed10c target_021ed10c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_020c0544;
extern s32 target_020c2828;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void UpdateSceneControls_021ed10c(void *);

s32 ScriptCmdUpdateSceneControls(void *arg0) {
    s32 *var_r0;
    s32 *var_r0_2;

    if (M2C_FIELD(arg0, u8 *, 0xD5) == 0) {
        M2C_FIELD(arg0, u8 *, 0xD5) = 1U;
        var_r0 = M2C_FIELD(arg0, s32 **, 8);
        if (var_r0 != NULL) {
            var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c2828, -1);
        }
        if (var_r0 != NULL) {
            UpdateSceneControls_021ed10c(var_r0);
            return 0;
        }
        goto block_5;
    }
block_5:
    var_r0_2 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0_2 != NULL) {
        var_r0_2 = (s32 *) DynamicCast(var_r0_2, &target_020c0544, &target_020c2828, -1);
    }
    if ((var_r0_2 != NULL) && (((u32) (M2C_FIELD(var_r0_2, u8 *, 0x2DC53) << 0x1D) >> 0x1F) != 0)) {
        M2C_FIELD(arg0, u8 *, 0x21) = (u8) (M2C_FIELD(arg0, u8 *, 0x21) & ~1);
        return 0;
    }
    M2C_FIELD(arg0, u8 *, 0xD5) = 0U;
    return 0;
}

