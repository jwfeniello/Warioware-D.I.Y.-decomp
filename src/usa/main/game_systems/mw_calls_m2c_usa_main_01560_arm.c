/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMicrogameDisplay main_02033590_usa_m2c
#define QueueMicrogameBackground main_020343f4_usa_m2c
#define QueueTileLayerUpload target_020168f8
#define StopMicrogameDisplayEffects target_0203378c
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void QueueTileLayerUpload();       /* queues a tile layer's pixels for VRAM */
void StopMicrogameDisplayEffects();

/* Display slot 3: puts a display back in its start state, which means ending
 * the flash, the shake, the confetti and the freeze. The display passes
 * through in its register. */
void ResetMicrogameDisplay(void) {
    StopMicrogameDisplayEffects();
}

/* Sends the display's background to VRAM with the next VBlank. */
void QueueMicrogameBackground(MicrogameDisplay *display) {
    QueueTileLayerUpload(display->backgroundLayer);
}
