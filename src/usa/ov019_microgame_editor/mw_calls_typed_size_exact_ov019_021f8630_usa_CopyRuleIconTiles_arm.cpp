/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyOptionButtonTiles ov019_021f8630_usa_CopyRuleIconTiles
#define gOptionButtonLayout target_0220d0f0
#define gBgLayers target_021a0ad0
#define CopyTilemapRectangle target_0200906c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern EditorButtonLayout gOptionButtonLayout[];  /* layout of optionButtons */
extern u8 gBgLayers[];  /* probably a main-screen tile layer */
/* Probably (destination, x, y, width, height, source, source x, source y),
 * in tiles. */
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int);
}

/* Copies the tiles under option button i (its layout rectangle, in whole
 * tiles) from tilemaps[6] to the same place on the tile layer. */
extern "C" void CopyOptionButtonTiles(MicrogameEditor *editor, int i) {
  int left = (gOptionButtonLayout[i].x - gOptionButtonLayout[i].halfWidth) / 8;
  int top = (gOptionButtonLayout[i].y - gOptionButtonLayout[i].halfHeight) / 8;
  CopyTilemapRectangle(gBgLayers, left, top, (gOptionButtonLayout[i].x + gOptionButtonLayout[i].halfWidth + 7) / 8 - left,
                  (gOptionButtonLayout[i].y + gOptionButtonLayout[i].halfHeight + 7) / 8 - top, editor->tilemaps[6], left, top);
}
