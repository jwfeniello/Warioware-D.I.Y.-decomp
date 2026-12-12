/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReloadBackgroundPalettes main_02009b8c_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define gBgLayers target_021a0ad0
#define FillBackgroundLayerDma target_02008e38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gBgLayers;
void FillBackgroundLayerDma(void *, s32, u16, u16);

void ReloadBackgroundPalettes(s32 *arg0) {
    s32 temp_r0;
    s32 var_r7;

    var_r7 = 0;
    do {
        temp_r0 = (var_r7 * 0x14) + (s32) &gBgLayers;
        FillBackgroundLayerDma((void *) temp_r0, 0, 0U, M2C_FIELD(temp_r0, u16 *, 8));
        var_r7 += 1;
    } while (var_r7 < 8);
}

