/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBackgroundLayerIndex main_02009c9c_usa_GetBackgroundLayerIndex
/* NAMES END */
#include "wwdiy/widget.h"

/* Returns the index in gBgLayers of a BG target: main BG0-BG3 are 0-3,
 * sub BG0-BG3 are 4-7. Anything else gives 0. */
extern "C" int GetBackgroundLayerIndex(unsigned target) {
  switch (target & GRAPHICS_ENGINE_MASK) {
  case GRAPHICS_MAIN_ENGINE: {
    if ((target & GRAPHICS_KIND_MASK) == GRAPHICS_BG) {
      switch (target & GRAPHICS_BG_MASK) {
      case 0:
        return 0;
      case 1:
        return 1;
      case 2:
        return 2;
      case 3:
        return 3;
      }
    }
    break;
  }
  case GRAPHICS_SUB_ENGINE: {
    if ((target & GRAPHICS_KIND_MASK) == GRAPHICS_BG) {
      switch (target & GRAPHICS_BG_MASK) {
      case 0:
        return 4;
      case 1:
        return 5;
      case 2:
        return 6;
      case 3:
        return 7;
      }
    }
    break;
  }
  }
  return 0;
}
