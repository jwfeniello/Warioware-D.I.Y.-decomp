#include "wwdiy/jimmy_t_stage.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

void ReleaseTilemapCells();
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
