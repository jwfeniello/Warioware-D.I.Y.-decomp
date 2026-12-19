/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonBoosterY ov024_021ef77c_usa_refined
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

/* Places the two small rockets left and right of the big one: the top
 * screen's halves at `y`, the bottom screen's one screen higher. */
void SetOrbulonBoosterY(OrbulonStage *stage, unsigned short y) {
    short topY;
    short bottomY;

    stage->boosters[0].x = 48;
    topY = y;
    stage->boosters[0].y = topY;
    stage->boosters[1].x = 208;
    stage->boosters[1].y = topY;
    stage->boosters[2].x = 48;
    bottomY = y - ORBULON_SCREEN_STEP;
    stage->boosters[2].y = bottomY;
    stage->boosters[3].x = 208;
    stage->boosters[3].y = bottomY;
}
