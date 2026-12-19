/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateBoss ov025_021ed8c4_usa_m2c
#define NineVoltStage_OnTimeUp ov025_021eb13c_usa_m2c
#define NineVoltStage_OnPause ov025_021ef520_usa_m2c
#define LoadTileResourceAt target_02008fac
#define PlaySoundIfEnabled target_02005b84
#define StopSoundEffect target_02005bb0
#define UpdateSpriteImageMatrix target_0200a90c
#define SetControlVisibility target_0200ea20
#define IsPlayedGameWon target_021e42cc
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern int PlaySoundIfEnabled();
extern int StopSoundEffect();
extern int LoadTileResourceAt();
extern int UpdateSpriteImageMatrix();
extern int SetControlVisibility();
int IsPlayedGameWon();

/* updateBoss (slot 67): the sky turns red at tick 6; "BOSS STAGE" is shown
 * from tick 21. */
void NineVoltStage_UpdateBoss(NineVoltStage *stage, int time) {
    int tick;

    tick = time >> 12;
    if (tick >= 6) {
        LoadTileResourceAt(&gMainBg2, 0, &stage->bossSkyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->bossSkySub);
    } else {
        LoadTileResourceAt(&gMainBg2, 0, &stage->skyMain);
        LoadTileResourceAt(&gSubBg2, 0, &stage->skySub);
    }
    if (tick < 21) {
        return;
    }
    SetControlVisibility(&stage->message, 1);
    UpdateSpriteImageMatrix(stage->message.image);
}

/* onTimeUp (slot 54): the jingle of the result, won or lost. */
void NineVoltStage_OnTimeUp(NineVoltStage *stage) {
    int sound;

    if (IsPlayedGameWon() != 0) {
        sound = NINE_VOLT_MUSIC_OK;
    } else {
        sound = NINE_VOLT_MUSIC_NG;
    }
    PlaySoundIfEnabled(stage->play.music, sound);
}

/* onPause (slot 76): stops the sound effect that is playing. */
void NineVoltStage_OnPause(NineVoltStage *stage) {
    StopSoundEffect(stage->sound, 0);
}
