#include "wwdiy/widget.h"
extern "C" {
void *G2_GetBG0ScrPtr();
void *G2_GetBG1ScrPtr();
void *G2_GetBG2ScrPtr();
void *G2_GetBG3ScrPtr();
void *G2S_GetBG0ScrPtr();
void *G2S_GetBG1ScrPtr();
void *G2S_GetBG2ScrPtr();
void *G2S_GetBG3ScrPtr();
}

/* Returns the screen (map) base address of a BG target from the SDK's
 * G2_GetBGnScrPtr / G2S_GetBGnScrPtr; 0 for anything other than a BG. */
extern "C" void *GetBackgroundMapAddress(unsigned target) {
  switch (target & GRAPHICS_ENGINE_MASK) {
  case GRAPHICS_MAIN_ENGINE: {
    if ((target & GRAPHICS_KIND_MASK) == GRAPHICS_BG) {
      switch (target & GRAPHICS_BG_MASK) {
      case 0:
        return G2_GetBG0ScrPtr();
      case 1:
        return G2_GetBG1ScrPtr();
      case 2:
        return G2_GetBG2ScrPtr();
      case 3:
        return G2_GetBG3ScrPtr();
      }
    }
    break;
  }
  case GRAPHICS_SUB_ENGINE: {
    if ((target & GRAPHICS_KIND_MASK) == GRAPHICS_BG) {
      switch (target & GRAPHICS_BG_MASK) {
      case 0:
        return G2S_GetBG0ScrPtr();
      case 1:
        return G2S_GetBG1ScrPtr();
      case 2:
        return G2S_GetBG2ScrPtr();
      case 3:
        return G2S_GetBG3ScrPtr();
      }
    }
    break;
  }
  }
  return 0;
}
