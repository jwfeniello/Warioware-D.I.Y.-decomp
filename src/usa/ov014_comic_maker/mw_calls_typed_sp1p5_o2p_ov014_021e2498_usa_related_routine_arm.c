/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetComicPanel target_02032274
#define IsComicPanelUsed target_021e2330
#define StartComicPanel target_021e2378
#define MemCopy32 target_020955c4
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

extern s32 gComicWork;
s32 GetComicPanel(s32, s32);
s32 IsComicPanelUsed(void *, M2C_UNK *, s32);
s32 StartComicPanel(void *, s32);
void MemCopy32(u32 *, s32, u32);

/* Copies panel `from` of the comic `source` to panel `to` of the work
 * comic (proposed CopyComicPanelFrom; the import): only when both are
 * valid, `from` is used and `to` is not; `to` is started first. Returns 1
 * when it copied. */
s32 ov014_021e2498_usa_related_routine(ComicHome *home, s32 *source, s32 from, s32 to)
{
  s32 destination;
  s32 *comic;
  if (source == NULL) return 0;
  if ((from < 0) || (from >= COMIC_HOME_PANELS))
  {
    return 0;
  }
  if ((to < 0) || (to >= COMIC_HOME_PANELS))
  {
    return 0;
  }

  if (IsComicPanelUsed(home, source, from) == 0)
  {
    return 0;
  }
  comic = &gComicWork;
  if (IsComicPanelUsed(home, comic, to) != 0)
  {
    return 0;
  }
  StartComicPanel(home, to);
  destination = GetComicPanel((s32) comic, to);
  MemCopy32((u32 *) GetComicPanel((s32) source, from), destination, COMIC_PANEL_BYTES);
  return 1;
}
