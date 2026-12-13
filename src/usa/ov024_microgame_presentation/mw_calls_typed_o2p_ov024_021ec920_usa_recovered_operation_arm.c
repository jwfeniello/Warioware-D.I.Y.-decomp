/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateResultsTransferRecordState ov024_021ec920_usa_recovered_operation
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define gPlayTempo target_020c0b70
#define SetTrackTempoAndPitch target_021e42ec
#define SetScenePanelVisibility target_021ef674
#define GetSceneActorPositionIndex target_021ef6ec
#define SetPanelSpriteYPositions target_021ef77c
#define SetFourSpriteAnimations target_021ef7e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gScreens;
extern s32 PlaySoundEffect();
extern s32 SetSpriteAnimationIndex();
extern s32 SetControlVisibility();
extern s32 _s32_div_f();
extern s32 gPlayTempo;
extern s32 SetTrackTempoAndPitch();
extern s32 SetScenePanelVisibility();
extern s32 GetSceneActorPositionIndex();
extern s32 SetPanelSpriteYPositions();
extern s32 SetFourSpriteAnimations();

void UpdateResultsTransferRecordState(void *arg0) {
    s32 fixedValue;
    s32 temp_r2;
    s32 var_r8;

    SetSpriteAnimationIndex(arg0 + 0x43280, GetSceneActorPositionIndex((s32) arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 0));
    M2C_FIELD(arg0, s32 *, 0x432B4) = _s32_div_f(gPlayTempo << 0xC, 0x78);
    SetControlVisibility(arg0 + 0x431B8, 1);
    temp_r2 = M2C_FIELD(arg0, s32 *, 0x44748);
    M2C_FIELD(arg0, s32 *, 0x4474C) = temp_r2;
    M2C_FIELD(arg0, s32 *, 0x44750) = (s32) (temp_r2 + 0x154000);
    fixedValue = 0x280000;
    M2C_FIELD(arg0, s32 *, 0x44758) = fixedValue;
    SetPanelSpriteYPositions(arg0, (M2C_FIELD(arg0, s32 *, 0x44758) >> 0xC));
    SetFourSpriteAnimations(arg0, 0x10, 9);
    SetScenePanelVisibility(arg0, 1);
    var_r8 = 0;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (s32) (arg0 + 0x438E8)), 1);
        var_r8 += 1;
    } while (var_r8 < 4);
    M2C_FIELD(&gScreens, s32 *, 0x68) = 1;
    M2C_FIELD(&gScreens, s32 *, 0x6C) = 1;
    M2C_FIELD(&gScreens, s32 *, 0x190) = 1;
    M2C_FIELD(&gScreens, s32 *, 0x194) = 1;
    PlaySoundEffect(arg0 + 0x462FC, 0x247);
    SetTrackTempoAndPitch(arg0, arg0 + 0x462FC);
}
