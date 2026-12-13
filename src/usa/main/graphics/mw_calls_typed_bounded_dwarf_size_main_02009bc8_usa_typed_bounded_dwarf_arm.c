/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAllBackgroundLayers main_02009bc8_usa_typed_bounded_dwarf
#define FillTilemapCells target_02008e38
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/widget.h"

extern void FillTilemapCells();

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
