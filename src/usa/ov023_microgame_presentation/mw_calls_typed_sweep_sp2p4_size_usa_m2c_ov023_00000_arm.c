/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySceneLayerStepAndVisibility ov023_021ea234_usa_m2c_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetControlVisibility();
 ApplySceneLayerStep_021ed7c4();
extern M2C_UNK gScreens;
extern M2C_UNK target_021ee558;

void ApplySceneLayerStepAndVisibility(void *arg0) {
    s32 var_r8;
    s32 var_r8_2;

    var_r8 = 0;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (((void *)arg0) + 0x43344)), 0);
        var_r8 += 1;
    } while (var_r8 < 3);
    var_r8_2 = 0;
    do {
        SetControlVisibility((void *) ((var_r8_2 * 0x170) + (((void *)arg0) + 0x43794)), 0);
        var_r8_2 += 1;
    } while (var_r8_2 < 4);
    SetControlVisibility(((void *)arg0) + 0x44E94, 0);
    ApplySceneLayerStep_021ed7c4(arg0, 0, &target_021ee558, 7);
    M2C_FIELD(&gScreens, s32 *, 0x10) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x10) & ~2);
}

