/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_G2dInitImageProxy main_020896ec_usa_call
/* NAMES END */
#include "wwdiy/nitro_libs.h"

#define G2D_VRAM_TYPES 3           /* 3D, main screen, sub screen */
#define G2D_VRAM_NOT_LOADED (-1)

/* Marks an image (or palette) as not in VRAM yet. */
void NNS_G2dInitImageProxy(s32 *vramAddresses) {
    int type;

    for (type = 0; type < G2D_VRAM_TYPES; type++) {
        vramAddresses[type] = G2D_VRAM_NOT_LOADED;
    }
}
