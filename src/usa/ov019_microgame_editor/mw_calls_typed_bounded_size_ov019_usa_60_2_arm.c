/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleIconSlotsTilemap ov019_021f7dc0_usa_typed_bounded
#define gScreens target_020c94f4
#define ClearOptionButtonTiles target_021f8574
#define CopyOptionButtonTiles target_021f8630
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 gScreens[];   /* background layer settings */
extern u8 gBgLayers[];   /* main-screen tile layer */
extern u8 target_021a0b0c[];   /* second main-screen tile layer */
extern void FillTilemapRange();
extern void LoadTileResourceAt();
extern void FillTilemapSequence();
extern void ClearOptionButtonTiles();
extern void CopyOptionButtonTiles();

/* Draws the six rule-icon slots: loads tilemap buffer 5, clears the second
 * layer and fills a 28 x 20 tile block at (2, 4) with tiles from 1
 * (palette 11), sets the two layer words at 0x64/0x70 of the background
 * settings to 2 and 1, then draws slots 0 to count - 1 whose `used` byte
 * is set with CopyOptionButtonTiles and slots count to 5 with
 * ClearOptionButtonTiles. */
void DrawRuleIconSlotsTilemap(MicrogameEditor *editor, int count, u8 *used)
{
  int slot;

  LoadTileResourceAt(((void *)gBgLayers), 0, editor->tilemaps[5]);
  FillTilemapRange(((void *)target_021a0b0c), 0);
  FillTilemapSequence(((void *)target_021a0b0c), 2u, 4, 0xB001u, 28u, 20u);
  (*(u32 *)(gScreens + 0x64)) = 2;
  (*(u32 *)(gScreens + 0x70)) = 1;
  for ( slot = 0; slot < count; ++slot )
  {
    if ( used[slot] != 0 )
      CopyOptionButtonTiles((int)editor, slot);
  }
  while ( count < 6 )
    ClearOptionButtonTiles((int)editor, count++);
}
