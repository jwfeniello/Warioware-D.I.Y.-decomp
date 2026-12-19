/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRowButtonBackground ov019_021f7f9c_usa_bounded_loops
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define LoadScreenTilemap target_02009380
#define ClearRowButtonTiles target_021f86e0
#define CopyRowButtonTiles target_021f879c
#define SetRomDirectory target_0200136c
#define gMicrogameEditorFolder target_0220f170
#define str_GTCESel5_NSCR target_0220f424
#define str_GTCESel4_NSCR target_0220f434
#define FillTilemapRange target_02008e20
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern int SetRomDirectory();
extern u8 gScreens[];   /* background layer settings */
extern u8 gBgLayers[];   /* probably a main-screen tile layer */
extern u8 target_021a0b0c[];   /* the layer the label canvas is shown on */
extern u8 gMicrogameEditorFolder[];   /* "Menu/GTC" */
extern u8 str_GTCESel5_NSCR[];   /* "GTCESel5.NSCR" */
extern u8 str_GTCESel4_NSCR[];   /* "GTCESel4.NSCR" */
extern void FillTilemapRange();
extern void LoadScreenTilemap();
extern void FillTilemapSequence();
extern void ClearRowButtonTiles();
extern void CopyRowButtonTiles();

/* The labels canvas (28 x 20 tiles, drawn from tile 1 by the
 * DrawMenuLabels functions) is shown at (2, 4) with palette 11. */
#define LABEL_TILES 0xB001u
#define LAYER_SETTING_64 (*(u32 *)(gScreens + 0x64))
#define LAYER_SETTING_70 (*(u32 *)(gScreens + 0x70))

/* Loads the background of the row buttons from Menu/GTC (GTCESel5.NSCR
 * for 4 rows, GTCESel4.NSCR otherwise), shows the labels canvas, sets
 * layer settings 0x64 and 0x70 to 2 and 1, copies the tiles of each row
 * whose flags[row] is set from tilemaps[7] (CopyRowButtonTiles),
 * and covers the unused rows up to 3 (ClearRowButtonTiles). */
void LoadRowButtonBackground(MicrogameEditor *editor, int rows, const u8 *flags)
{
  int i;
  int j;

  SetRomDirectory(gMicrogameEditorFolder);
  if (rows == 4)
    LoadScreenTilemap(gBgLayers, str_GTCESel5_NSCR, 0, 0);
  else
    LoadScreenTilemap(gBgLayers, str_GTCESel4_NSCR, 0, 0);
  FillTilemapRange(target_021a0b0c, 0);
  FillTilemapSequence(target_021a0b0c, 2u, 4, LABEL_TILES, 28u, 20u);
  LAYER_SETTING_64 = 2;
  LAYER_SETTING_70 = 1;
  for (i = 0; i < rows; ++i)
  {
    if (flags[i] != 0)
      CopyRowButtonTiles(editor, i);
  }
  for (j = rows; j < (rows == 4 ? 4 : 3); ++j)
  {
    ClearRowButtonTiles(editor, j);
  }
}
