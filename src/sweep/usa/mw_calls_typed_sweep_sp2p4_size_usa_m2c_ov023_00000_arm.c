/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySceneLayerStepAndVisibility ov023_021ea234_usa_m2c_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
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
 SetControlVisibility();
 ApplySceneLayerStep_021ed7c4();
extern M2C_UNK target_020c94f4;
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
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~2);
}

