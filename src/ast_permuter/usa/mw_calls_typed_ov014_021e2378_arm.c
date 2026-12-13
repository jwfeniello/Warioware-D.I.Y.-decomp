/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearRecordSlotIfUnused ov014_021e2378_usa_ast
#define GetRecordSlotData target_02032274
#define IsRecordSlotUsed target_021e2330
#define MemFill32 target_02095568
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 GetRecordSlotData();
extern s32 IsRecordSlotUsed();
extern u8 gComicWork[];
extern u8 gComicWorkPanelStarted[];
extern void MemFill32();

/* Starts `panel` of the work comic before it is painted (proposed
 * StartComicPanel): an unused panel is cleared and marked started. Returns
 * 1 when it did that, 0 for a used panel or a bad index. The comic's
 * address goes through u32 casts: passed plainly it compiles differently. */
int ClearRecordSlotIfUnused(ComicHome *home, int panel)
{
  int result;
  if (panel < 0 || panel >= COMIC_HOME_PANELS)
  {
    return 0;
  }
  result = IsRecordSlotUsed(home, (u8 *) ((u32) gComicWork), panel);
  if (result == 0)
  {
    result = GetRecordSlotData((u32) gComicWork, panel);
    MemFill32(0, result, COMIC_PANEL_BYTES);
    gComicWorkPanelStarted[panel] = 1;
    return 1;
  }
  return 0;
}
