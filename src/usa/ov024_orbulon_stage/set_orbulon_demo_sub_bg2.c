#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

void QueueCanvasToVram(CanvasSurface *, int target, int);
void CopyWholeTilemap(BgLayer *, int, BgLayer *);

/* volatile: the original reads and writes the layers one after the other */
#define SUB_LAYERS (*(volatile unsigned int *)&gScreens[SCREEN_SUB].layers)

/* Shows a picture of the broadcast (enum OrbulonDemoScreen) on sub BG2, or
 * hides the layer for a negative number. */
void SetOrbulonDemoSubBg2(OrbulonStage *stage, int picture)
{
    stage->shownSubBg2 = ORBULON_NO_PICTURE;
    if (picture < 0) {
        SUB_LAYERS = SUB_LAYERS & ~SCREEN_LAYER_BG2;
        return;
    }
    SUB_LAYERS = SUB_LAYERS | SCREEN_LAYER_BG2;
    QueueCanvasToVram(&stage->demoImages[gOrbulonDemoImages[picture]], TARGET_SUB_BG2, 0);
    CopyWholeTilemap(&gSubBg2, 0, &stage->demoScreens[picture]);
}
