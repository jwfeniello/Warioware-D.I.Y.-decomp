/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRoundIndicators ov022_021e9e08_usa_m2c_sweep_sp2p4_natural_s
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gPlayMaxLives target_021a2c44
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetSpriteAnimationIndex();
 SetControlVisibility();
extern s32 gPlayMaxLives;

void UpdateRoundIndicators(void *arg0) {
    s32 var_r1;
    s32 var_r4;

    var_r4 = 0;
    do {
        if (var_r4 < (s32) gPlayMaxLives) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((void *) ((var_r4 * 0x170) + (arg0 + 0x43184)), var_r1);
        var_r4 += 1;
    } while (var_r4 < 4);
    SetSpriteAnimationIndex((M2C_FIELD(arg0, s32 *, 0x411F4) * 0x170) + (s32) (arg0 + 0x43184) + 0xC8, 0xD);
}

