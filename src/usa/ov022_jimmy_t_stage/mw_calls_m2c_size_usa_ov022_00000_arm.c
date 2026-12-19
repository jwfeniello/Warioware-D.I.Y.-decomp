/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_ReleaseIntroPictures ov022_021eb314_usa_m2c
#define JimmyTStage_OnWon ov022_021e9dbc_usa_m2c
#define JimmyTStage_OnBoss ov022_021ea678_usa_m2c
#define JimmyTStage_OnSpeedUp ov022_021ea5a0_usa_m2c
#define SetControlVisibility target_0200ea20
#define JimmyTStage_SlideBanner target_021eb36c
#define ReleaseImageBuffer target_01ff8364
#define PlaySoundIfEnabled target_02005b84
#define ReleaseTilemapCells target_02008dec
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

void ReleaseImageBuffer();
void PlaySoundIfEnabled();
void ReleaseTilemapCells();
void SetControlVisibility();
void JimmyTStage_SlideBanner();

/* Frees the intro's pictures and tilemaps (PrepareSession: the session
 * does not show them again). */
void JimmyTStage_ReleaseIntroPictures(JimmyTStage *stage) {
    int i;
    int j;

    j = 0;
    do {
        ReleaseImageBuffer(&stage->introImages[j]);
        j += 1;
    } while (j < JIMMY_INTRO_PICTURES);
    i = 0;
    do {
        ReleaseTilemapCells(&stage->introTilemaps[i]);
        i += 1;
    } while (i < JIMMY_INTRO_PICTURES);
}

/* Hook onWon: shows the notes again (all of them while lives remain;
 * ShowTopFrame moves them with the picture). */
void JimmyTStage_OnWon(JimmyTStage *stage) {
    int visible;
    int i;

    i = 0;
    do {
        if (i < gPlayMaxLives) {
            visible = 1;
        } else {
            visible = 0;
        }
        SetControlVisibility(&stage->lifeNotes[i], visible);
        i += 1;
    } while (i < JIMMY_NOTES);
}

/* Hook onBoss: slides "Boss Stage" across the bottom screen. */
void JimmyTStage_OnBoss(JimmyTStage *stage) {
    int i;

    JimmyTStage_SlideBanner(stage, JIMMY_SEQUENCE_BOSS);
    i = 0;
    do {
        SetControlVisibility(&stage->sparkles[i], 0);
        i += 1;
    } while (i < JIMMY_SPARKLES);
}

/* Hook onSpeedUp: slides "Speed Up" across the bottom screen. */
void JimmyTStage_OnSpeedUp(JimmyTStage *stage) {
    int i;

    JimmyTStage_SlideBanner(stage, JIMMY_SEQUENCE_SPEED_UP);
    i = 0;
    do {
        SetControlVisibility(&stage->sparkles[i], 0);
        i += 1;
    } while (i < JIMMY_SPARKLES);
    PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_SPEED_UP);
}
