/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMakerNameEntryBackgrounds ov008_021e2ea0_usa_ghidra
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/makermatic.h"

extern char target_021e63a4[];   /* "Menu/Studio" */
/* Per kind, the name entry's backgrounds: main BG0 and sub BG2. */
extern char *target_021e56e8[];
extern char *target_021e56f4[];
extern void LoadTwoResources();
extern void FillTilemapRange();
extern void LoadScreenTilemap();

/* Loads the name entry's backgrounds for the kind: main BG0 and sub BG2
 * from the kind's tables, sub BG0 cleared. */
void LoadMakerNameEntryBackgrounds(void)
{
  LoadTwoResources(target_021e63a4);
  LoadScreenTilemap(gBgLayers, target_021e56e8[gMakerMaticKind], 0, 0);
  FillTilemapRange(&gSubBg0, 0);
  LoadScreenTilemap(&gSubBg2, target_021e56f4[gMakerMaticKind], 0, 0);
  return;
}
