#include "wwdiy/widget.h"
#include "wwdiy/decls/main_graphics.h"


/* Clears the cells of all eight BG layers to 0 and marks each `visible`,
 * so its cells are sent to VRAM every frame. `layers` is not used; the
 * loop reads gBgLayers directly. */
void ResetAllBackgroundLayers(BgLayer *layers)
{
  int i;
  BgLayer *layer;

  for (i = 0; i < 8; ++i)
  {
    layer = &gBgLayers[i];
    FillTilemapCells(layer, 0, 0, layer->size);
    layer->visible = 1;
  }
}
