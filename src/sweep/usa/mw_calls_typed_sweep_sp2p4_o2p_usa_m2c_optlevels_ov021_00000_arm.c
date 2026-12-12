/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneSpriteVisibility ov021_021eb490_usa_m2c_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define ApplySpriteIfEnabled target_02005b84
#define SetupAffineSceneControls target_021ecd9c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK ApplySpriteIfEnabled();
M2C_UNK SetControlVisibility();
extern M2C_UNK target_020c94f4;
void SetupAffineSceneControls();

void UpdateSceneSpriteVisibility(void *arg0) {
    s32 var_r8;

    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(arg0, u16 *, 0x44C7C) = (u16) ((M2C_FIELD(arg0, u16 *, 0x44C7C) & ~0xC00) | 0x400);
    SetupAffineSceneControls(arg0, 4);
    ApplySpriteIfEnabled(arg0 + 0x411C8, 0x1C1);
    var_r8 = 0;
    M2C_FIELD(arg0, s8 *, 0x4619D) = 0;
    do {
        SetControlVisibility((var_r8 * 0x170) + (s32) (arg0 + 0x43138), 0);
        var_r8 += 1;
    } while (var_r8 < 3);
    SetControlVisibility((s32) (arg0 + 0x44B18), 0);
    SetControlVisibility((s32) (arg0 + 0x2704), 1);
}

