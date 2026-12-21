#include "wwdiy/mona_stage.h"

void CopyWholeTilemap();

/* Opens the circle of light on the bottom screen: from a small one at tick
 * 0 to the size it has in play, one picture every 4 ticks. */
void MonaStage_OpenLight(MonaStage *stage, int tick) {
    int step;

    step = (int)(tick + ((unsigned int)(tick >> 1) >> 30)) >> 2; /* tick / 4, as the compiler does it */
    if (step > 3) {
        step = 3;
    }
    CopyWholeTilemap(&gMainBg1, 0, &stage->lightBottom[4 - step]);
    gBgLayers[1].visible = 1;
}
