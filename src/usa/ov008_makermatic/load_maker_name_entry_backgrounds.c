#include "wwdiy/makermatic.h"

extern char str_Menu_Studio[];   /* "Menu/Studio" */
/* Per kind, the name entry's backgrounds: main BG0 and sub BG2. */
extern char *LoadMakerNameEntryBackgrounds_data_021e56e8[];
extern char *target_021e56f4[];
extern void SetRomDirectory();
extern void FillTilemapRange();
extern void LoadScreenTilemap();

/* Loads the name entry's backgrounds for the kind: main BG0 and sub BG2
 * from the kind's tables, sub BG0 cleared. */
void LoadMakerNameEntryBackgrounds(void)
{
  SetRomDirectory(str_Menu_Studio);
  LoadScreenTilemap(gBgLayers, LoadMakerNameEntryBackgrounds_data_021e56e8[gMakerMaticKind], 0, 0);
  FillTilemapRange(&gSubBg0, 0);
  LoadScreenTilemap(&gSubBg2, target_021e56f4[gMakerMaticKind], 0, 0);
  return;
}
