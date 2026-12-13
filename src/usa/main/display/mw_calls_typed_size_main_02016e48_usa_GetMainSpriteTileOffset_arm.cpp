/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTileLayerMainVramOffset main_02016e48_usa_GetMainSpriteTileOffset
/* NAMES END */
#include "wwdiy/canvas.h"

/* DISPCNT of the main and sub engine. */
#define REG_DISPCNT_MAIN (*(volatile int *)0x04000000)
#define REG_DISPCNT_SUB (*(volatile int *)0x04001000)
/* DISPCNT bit 4 (OBJ characters mapped 1D) and bits 20-21 (the 1D
 * boundary: 32, 64, 128 or 256 bytes per character number). */
#define DISPCNT_OBJ_MAPPING_MASK 0x300010
#define DISPCNT_OBJ_1D_32 0x10
#define DISPCNT_OBJ_1D_64 0x100010
#define DISPCNT_OBJ_1D_128 0x200010
#define DISPCNT_OBJ_1D_256 0x300010

/* GetSpriteTileOffset for the main engine whatever the layer's engine
 * bits: used for layers shown on both screens. */
extern "C" int GetTileLayerMainVramOffset(const CanvasTileLayer *layer) {
  if (layer->target & GRAPHICS_OBJ) {
    switch (REG_DISPCNT_MAIN & DISPCNT_OBJ_MAPPING_MASK) {
    case DISPCNT_OBJ_1D_32:
      return layer->tile << 5;
    case DISPCNT_OBJ_1D_64:
      return layer->tile << 6;
    case DISPCNT_OBJ_1D_128:
      return layer->tile << 7;
    case DISPCNT_OBJ_1D_256:
      return layer->tile << 8;
    }
  } else
    return layer->surface->format == CANVAS_4BPP ? layer->tile << 5 : layer->tile << 6;
  /* 2D mapping: not handled. */
  return 0;
}
