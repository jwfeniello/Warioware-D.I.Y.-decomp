/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateResultsTempoAnimation ov021_021e9a68_usa_m2c_sweep_sp2p4_natural_s
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetTrackTempoAndPitch target_021e42ec
#define gPlayTempo target_020c0b70
#define gPlayMaxLives target_021a2c44
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 PlaySoundEffect();
 SetSpriteAnimationIndex();
 SetControlVisibility();
 SetTrackTempoAndPitch();
extern s32 gPlayTempo;
extern s32 gPlayMaxLives;
s32 _s32_div_f();

void UpdateResultsTempoAnimation(void *arg0) {
    s32 var_r1;
    s32 var_r4;
    s32 var_r8;

    var_r8 = 0;
    do {
        SetControlVisibility((var_r8 * 0x170) + (arg0 + 0x43138), 1);
        var_r8 += 1;
    } while (var_r8 < 3);
    var_r4 = 0;
    do {
        if (var_r4 < (s32) gPlayMaxLives) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((var_r4 * 0x170) + (arg0 + 0x43588), var_r1);
        var_r4 += 1;
    } while (var_r4 < 4);
    SetSpriteAnimationIndex(arg0 + 0x44BE0, 7);
    SetControlVisibility(arg0 + 0x44B18, 1);
    M2C_FIELD(arg0, u16 *, 0x44C7C) = (u16) (M2C_FIELD(arg0, u16 *, 0x44C7C) & ~0xC00);
    M2C_FIELD(arg0, s32 *, 0x44C14) = _s32_div_f(gPlayTempo << 0xC, 0x78);
    PlaySoundEffect(arg0 + 0x42890, 0x24A);
    SetTrackTempoAndPitch(arg0, arg0 + 0x42890);
}

