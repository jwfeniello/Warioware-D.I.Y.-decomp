/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateWonLifeOutro ov025_021ed17c_usa_m2c_records_members_sweep_sp2p4_natural
#define NineVoltStage_UpdateSpeedUp ov025_021ed61c_usa_m2c_records_members_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define LoadTileResourceAt target_02008fac
#define UpdateSpriteImageMatrix target_0200a90c
#define SetControlVisibility target_0200ea20
#define SetTrackTempoAndPitch target_021e42ec
#define SetAnimationIfChanged target_0200aa6c
#define PushNineVoltBlock target_021efc74
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

void PlaySoundEffect(unsigned char *handle, int sound);
void LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);
void UpdateSpriteImageMatrix(SpriteImage *image);
void SetAnimationIfChanged(SpriteImage *image, int animation);
void SetControlVisibility(StageSprite *sprite, int visible);
void SetTrackTempoAndPitch(NineVoltStage *stage, unsigned char *handle);
void PushNineVoltBlock(NineVoltStage *stage);

/* updateWonLifeOutro (slot 63): "1UP" is shown from tick 6, when the red sky
 * of the boss also turns blue again; at tick 76, after the peach, the number
 * of lives blinks one up, with the sound of a life. */
void NineVoltStage_UpdateWonLifeOutro(NineVoltStage *stage, int time) {
    int tick;

    tick = time >> 12;
    PushNineVoltBlock(stage);
    if (tick >= 6) {
        SetControlVisibility(&stage->message, 1);
        UpdateSpriteImageMatrix(stage->message.image);
    }
    if ((stage->bossSky != 0) && (tick >= 6)) {
        LoadTileResourceAt(&gMainBg2, 0, &stage->skyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->skySub);
        stage->bossSky = 0;
    }
    if (tick < 76) {
        return;
    }
    SetAnimationIfChanged(stage->livesLabel.image, (int)(short)(stage->play.lives + NINE_VOLT_SUB_LIFE_WON));
    if (stage->itemSoundPlayed != 0) {
        return;
    }
    PlaySoundEffect(stage->sound, NINE_VOLT_SOUND_ONE_UP);
    SetTrackTempoAndPitch(stage, stage->sound);
    stage->itemSoundPlayed = 1;
}

/* updateSpeedUp (slot 65): "SPEED UP" is shown from tick 21; at tick 110,
 * when 9-Volt has eaten the power-up, its sound. */
void NineVoltStage_UpdateSpeedUp(NineVoltStage *stage, int time) {
    int tick;

    tick = time >> 12;
    if ((stage->itemSoundPlayed == 0) && (tick >= 110)) {
        PlaySoundEffect(stage->sound, NINE_VOLT_SOUND_POWER_UP);
        SetTrackTempoAndPitch(stage, stage->sound);
        stage->itemSoundPlayed = 1;
    }
    if (tick < 21) {
        return;
    }
    SetControlVisibility(&stage->message, 1);
    UpdateSpriteImageMatrix(stage->message.image);
}
