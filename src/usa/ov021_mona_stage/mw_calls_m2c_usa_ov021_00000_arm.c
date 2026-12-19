/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnPause ov021_021ebb10_usa_m2c
#define MonaStage_StartIntro ov021_021e90cc_usa_m2c
#define MonaStage_OnTimeUp ov021_021e989c_usa_m2c
#define MonaStage_IsIntroDone ov021_021e90d8_usa_m2c
#define MonaStage_OnScoreScreen ov021_021eb814_usa_m2c
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define InitializeAffineSceneIntro target_021ebbb4
#define UpdatePhaseMeterDisplay target_021ec054
#define GetSceneVariantSoundFlag target_021e42cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 PlaySoundIfEnabled();
 PlaySoundEffectAlt();
 InitializeAffineSceneIntro();
 UpdatePhaseMeterDisplay();
s32 GetSceneVariantSoundFlag();

void MonaStage_OnPause(s32 arg0) {
    PlaySoundEffectAlt(arg0 + 0x42890, 0);
}

void MonaStage_StartIntro(void) {
    InitializeAffineSceneIntro();
}

void MonaStage_OnTimeUp(s32 arg0) {
    s32 var_r1;

    if (GetSceneVariantSoundFlag() != 0) {
        var_r1 = 0x1BF;
    } else {
        var_r1 = 0x1C0;
    }
    PlaySoundIfEnabled(arg0 + 0x411C8, var_r1);
}

void MonaStage_IsIntroDone(void) {
    UpdatePhaseMeterDisplay();
}

void MonaStage_OnScoreScreen(s32 arg0) {
    PlaySoundIfEnabled(arg0 + 0x411C8, 0x1C2);
}

