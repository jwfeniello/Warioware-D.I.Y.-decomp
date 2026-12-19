/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_WalkToTemple ov021_021ed0b4_usa_m2c_records_members_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
#define MonaStage_SetBrightness target_021ed250
/* NAMES END */
#include "wwdiy/mona_stage.h"

void SetControlVisibility(StageSprite *, int);
void MonaStage_SetBrightness(MonaStage *, int);

#define GATE_Y 77                  /* the gate of the temple */
#define FADE_START 101             /* ticks after the walk started */

/* One tick of the walk to the temple: moves the explorers (the film's
 * sprite or the session intro's) 2 pixels up until they are at the gate,
 * hides them 8 ticks after that, and fades to black from tick 101 on. */
void MonaStage_WalkToTemple(MonaStage *stage, StageSprite *explorers, int tick) {
    short y;
    int filmTick;
    unsigned int gateTick;
    unsigned int left;

    y = explorers->y - 2;
    if (y <= GATE_Y) {
        y = GATE_Y;
        if (stage->gateTick == 0) {
            stage->gateTick = tick;
        }
    }
    gateTick = stage->gateTick;
    if (gateTick == 0) {
        SetControlVisibility(explorers, 1);
    } else if ((int)(tick - gateTick) >= 8) {
        SetControlVisibility(explorers, 0);
    }
    filmTick = tick + MONA_FILM_WALK_START;
    explorers->y = y;
    if (filmTick < MONA_FILM_WALK_START + FADE_START) {
        return;
    }
    left = MONA_FILM_WALK_START + FADE_START + 32 - filmTick;
    /* (int)left / 2, written out as the compiler does it. */
    MonaStage_SetBrightness(stage, ((int)(left + (left >> 31)) >> 1) + STAGE_BLACK);
}
