#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;

void MIi_CpuClearFast();
extern unsigned char gComicWorkPanelStarted;
extern s32 GetComicPanel();
extern s32 gComicWork;

/* Deletes `panel` of the work comic (proposed DeleteComicPanel): clears its
 * pixels and its started flag. Returns 0 for a bad index, else 1. */
s32 ov014_021e2554_usa_cache_types(ComicHome *home, s32 panel) {
    if ((panel < 0) || (panel >= COMIC_HOME_PANELS)) {
        return 0;
    }
    MIi_CpuClearFast(0, GetComicPanel((s32) &gComicWork, panel), (u32) COMIC_PANEL_BYTES);
    *(&gComicWorkPanelStarted + panel) = 0;
    return 1;
}
