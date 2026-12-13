/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRowButtonTiles ov019_021f879c_usa_CopyRuleIconTiles
#define gBgLayers target_021a0ad0
#define CopyTilemapRectangle target_0200906c
#define GetTilemapCell target_0200967c
#define FillTileRect_02008ec0 target_02008ec0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
/* The fields of the rowButtons layout table (EditorButtonLayout at
 * data_0220c2f0, 0x40 bytes an entry), declared one symbol per field as
 * in the retail relocations: +2 x, +4 y, +6 halfWidth, +7 halfHeight.
 * Indexing an EditorButtonLayout array compiles to one base register. */
extern u8 target_0220c2f6[], target_0220c2f7[];
extern short target_0220c2f2[], target_0220c2f4[];
extern u8 gBgLayers[];  /* probably a main-screen tile layer */
int GetTilemapCell(u8 *, int, int);
void FillTileRect_02008ec0(u8 *, int, int, int, int, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int);
}

/* Copies the tiles under row button i (its layout rectangle, in whole
 * tiles) from tilemaps[7] to the same place on the tile layer. */
extern "C" void CopyRowButtonTiles(MicrogameEditor *editor, int i) {
  int o = i * sizeof(EditorButtonLayout);
  u8 hw = target_0220c2f6[o];
  short x = *(short *)((u8 *)target_0220c2f2 + o);
  u8 hh = target_0220c2f7[o];
  short y = *(short *)((u8 *)target_0220c2f4 + o);
  u8 *d = editor->tilemaps[7];
  int l0 = x - hw;
  int r0 = x + hw;
  int t0 = y - hh;
  int b0 = y + hh;
  int left = l0 / 8;
  int top = t0 / 8;
  CopyTilemapRectangle(gBgLayers, left, top, (r0 + 7) / 8 - left,
                  (b0 + 7) / 8 - top, d, left, top);
}
