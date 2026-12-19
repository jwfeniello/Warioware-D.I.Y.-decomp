/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnPause ov024_021eed50_usa_m2c
#define OrbulonStage_ShowScore ov024_021ec2bc_usa_m2c
#define OrbulonStage_OnScoreScreen ov024_021ee564_usa_m2c
#define OrbulonStage_OnTimeUp ov024_021ec6d0_usa_m2c
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define UpdateResultsSpriteAnimation target_021eef68
#define GetSceneVariantSoundFlag target_021e42cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 PlaySoundIfEnabled();
 PlaySoundEffectAlt();
 UpdateResultsSpriteAnimation();
s32 GetSceneVariantSoundFlag();

void OrbulonStage_OnPause(s32 arg0) {
    PlaySoundEffectAlt(arg0 + 0x462FC, 0);
}

void OrbulonStage_ShowScore(void *arg0) {
    s32 var_r1;

    var_r1 = M2C_FIELD(arg0, s32 *, 0x411F8);
    if (var_r1 > 0x3E7) {
        var_r1 = 0x3E7;
    }
    UpdateResultsSpriteAnimation(arg0, var_r1);
}

void OrbulonStage_OnScoreScreen(s32 arg0) {
    PlaySoundIfEnabled(arg0 + 0x411C8, 0x1FF);
}

void OrbulonStage_OnTimeUp(s32 arg0) {
    s32 var_r1;

    if (GetSceneVariantSoundFlag() != 0) {
        var_r1 = 0x1FC;
    } else {
        var_r1 = 0x1FD;
    }
    PlaySoundIfEnabled(arg0 + 0x411C8, var_r1);
}

