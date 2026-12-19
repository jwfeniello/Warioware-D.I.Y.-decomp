/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEntryAnimation target_02011960
#define MoveDisplayObjectToObject target_0200f144
#define DrawComicPanelPreview target_021e1e3c
#define RefreshComicPanelButtons target_021e1b2c
#define UpdateComicGuidePose target_021e1ad0
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
extern u8 gComicImporting;
extern int gComicSelectedPanel;
void SetEntryAnimation(MenuSprite *, int, int), MoveDisplayObjectToObject(MenuSprite *, MenuSprite *, int, int),
    DrawComicPanelPreview(ComicHome *), RefreshComicPanelButtons(ComicHome *), UpdateComicGuidePose(ComicHome *);
}

/* Chooses `panel` (proposed ChooseComicPanel): it is shown large; its mark
 * lights up and the cursor moves to it. Outside an import it becomes
 * gComicSelectedPanel and, unless a panel is being copied, the buttons
 * and the guide follow. In the import picker it is the panel to import
 * (the cursor's id). */
extern "C" void ov014_021e1c78_usa_SelectRecordTabItem(ComicHome *home, int panel) {
  home->shownPanel = panel;
  if (!gComicImporting) {
    for (int i = 0; i < COMIC_HOME_PANELS; i++)
      SetEntryAnimation(&home->panelSprites[COMIC_MARK + i], 0, 0);
    gComicSelectedPanel = panel;
    MoveDisplayObjectToObject(&home->panelSprites[COMIC_CURSOR], &home->panelSprites[panel], 8, 4);
    SetEntryAnimation(&home->panelSprites[COMIC_MARK + panel], 1, 0);
    if (home->copySource == -1) {
      DrawComicPanelPreview(home);
      RefreshComicPanelButtons(home);
      UpdateComicGuidePose(home);
    }
  } else {
    for (int i = 0; i < COMIC_HOME_PANELS; i++)
      SetEntryAnimation(&home->importSprites[COMIC_MARK + i], 0, 0);
    home->importSprites[COMIC_CURSOR].id = panel;
    MoveDisplayObjectToObject(&home->importSprites[COMIC_CURSOR], &home->importSprites[panel], 8, 4);
    SetEntryAnimation(&home->importSprites[COMIC_MARK + panel], 1, 0);
    DrawComicPanelPreview(home);
  }
}
