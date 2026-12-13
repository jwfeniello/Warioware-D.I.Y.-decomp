/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32 target_02095568
#define GetComicPanel target_02032274
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;

void MemFill32();
extern unsigned char gComicWorkPanelStarted;
extern s32 GetComicPanel();
extern s32 gComicWork;

/* Deletes `panel` of the work comic (proposed DeleteComicPanel): clears its
 * pixels and its started flag. Returns 0 for a bad index, else 1. */
s32 ov014_021e2554_usa_cache_types(ComicHome *home, s32 panel) {
    if ((panel < 0) || (panel >= COMIC_HOME_PANELS)) {
        return 0;
    }
    MemFill32(0, GetComicPanel((s32) &gComicWork, panel), (u32) COMIC_PANEL_BYTES);
    *(&gComicWorkPanelStarted + panel) = 0;
    return 1;
}
