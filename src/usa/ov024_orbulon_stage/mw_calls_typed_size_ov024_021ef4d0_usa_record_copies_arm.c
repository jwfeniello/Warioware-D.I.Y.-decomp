/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonDemoMainBg2 ov024_021ef4d0_usa_record_copies
#define QueueCanvasToVram target_01ff87cc_a3
#define LoadTileResourceAt target_02008fac_a3
#define gScreens target_020c94f4
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

void QueueCanvasToVram(CanvasSurface *, int target, int);
void LoadTileResourceAt(BgLayer *, int, BgLayer *);

/* volatile: the original reads and writes the layers one after the other */
#define MAIN_LAYERS (*(volatile unsigned int *)&gScreens[SCREEN_MAIN].layers)

/* Shows a picture of the broadcast (enum OrbulonDemoScreen) on main BG2, or
 * hides the layer for a negative number. */
void SetOrbulonDemoMainBg2(OrbulonStage *stage, int picture)
{
    stage->shownMainBg2 = ORBULON_NO_PICTURE;
    if (picture < 0) {
        MAIN_LAYERS = MAIN_LAYERS & ~SCREEN_LAYER_BG2;
        return;
    }
    MAIN_LAYERS = MAIN_LAYERS | SCREEN_LAYER_BG2;
    QueueCanvasToVram(&stage->demoImages[gOrbulonDemoImages[picture]], TARGET_MAIN_BG2, 0);
    LoadTileResourceAt(&gMainBg2, 0, &stage->demoScreens[picture]);
}
