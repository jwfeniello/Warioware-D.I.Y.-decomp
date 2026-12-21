#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;

extern s32 gComicWork;
s32 GetComicPanel(s32, s32);
s32 IsComicPanelUsed(void *, s32 *, s32);
s32 StartComicPanel(void *, s32);
void MIi_CpuCopyFast(u32 *, s32, u32);

/* Copies panel `from` of the work comic to panel `to`: only when both
 * are valid, `from` is used and `to` is not; `to` is started first. Returns
 * 1 when it copied. */
s32 CopyComicPanel(ComicHome *home, s32 from, s32 to)
{
  s32 destination;
  s32 *comic;
  if ((from < 0) || (from >= COMIC_HOME_PANELS))
  {
    return 0;
  }
  if ((to < 0) || (to >= COMIC_HOME_PANELS))
  {
    return 0;
  }
  comic = &gComicWork;
  if (IsComicPanelUsed(home, comic, from) == 0)
  {
    return 0;
  }
  if (IsComicPanelUsed(home, comic, to) != 0)
  {
    return 0;
  }
  StartComicPanel(home, to);
  destination = GetComicPanel(comic, to);
  MIi_CpuCopyFast((u32 *) GetComicPanel(comic, from), destination, COMIC_PANEL_BYTES);
  return 1;
}
