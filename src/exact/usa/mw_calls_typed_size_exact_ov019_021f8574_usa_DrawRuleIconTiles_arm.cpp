/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearOptionButtonTiles ov019_021f8574_usa_DrawRuleIconTiles
#define gBgLayers target_021a0ad0
#define GetTilemapCell target_0200967c
#define FillTileRect_02008ec0 target_02008ec0
#define CopyTilemapRectangle target_0200906c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
/* The fields of the optionButtons layout table (EditorButtonLayout at
 * data_0220d0f0, 0x40 bytes an entry), declared one symbol per field as
 * in the retail relocations: +2 x, +4 y, +6 halfWidth, +7 halfHeight.
 * Indexing an EditorButtonLayout array compiles to one base register. */
extern u8 target_0220d0f6[], target_0220d0f7[];
extern short target_0220d0f2[], target_0220d0f4[];
extern u8 gBgLayers[];  /* probably a main-screen tile layer */
int GetTilemapCell(u8 *, int, int);
void FillTileRect_02008ec0(u8 *, int, int, int, int, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int);
}

/* Covers the tiles under option button i (its layout rectangle, in whole
 * tiles) on the tile layer with the tile at (8, 8) of tilemaps[4]. */
extern "C" void ClearOptionButtonTiles(MicrogameEditor *editor, int i) {
  int left, top, hh, y, hw, o, x;
  o = i * sizeof(EditorButtonLayout);
  hw = target_0220d0f6[o];
  x = *(short *)((u8 *)target_0220d0f2 + o);
  hh = target_0220d0f7[o];
  y = *(short *)((u8 *)target_0220d0f4 + o);
  left = (x - hw) / 8;
  top = (y - hh) / 8;
  int tile = GetTilemapCell(editor->tilemaps[4], 8, 8);
  FillTileRect_02008ec0(gBgLayers, left, top, (x + hw + 7) / 8 - left,
                  (y + hh + 7) / 8 - top, tile);
}
