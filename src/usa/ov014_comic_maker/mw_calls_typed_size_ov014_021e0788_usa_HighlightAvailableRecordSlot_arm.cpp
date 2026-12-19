/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsComicPanelUsed target_021e2330
#define SetControlVisibility target_0200ea20
#define ChooseComicPanel target_021e1c78
#define MoveDisplayObjectToObject target_0200f144
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
extern u8 gComicWork[];
extern int gComicSelectedPanel;
int IsComicPanelUsed(ComicHome *, u8 *, int);
void ChooseComicPanel(ComicHome *, int), MoveDisplayObjectToObject(MenuSprite *, MenuSprite *, int, int),
    SetControlVisibility(SceneList *, int);
}
#define ATTRIBUTES(sprite) ((ComicSpriteAttributes *)&(sprite)->attributes)

/* Starts copying, after the Copy button's animation (COMIC_CB_START_COPY,
 * proposed StartComicPanelCopy): unlocks the scene's control, marks the
 * used panels (palette COMIC_PALETTE_USED, locked so they can't be chosen)
 * and the one copied (COMIC_PALETTE_SOURCE), chooses the first unused
 * panel, locks the tabs and shows the copy buttons instead of the panel
 * buttons. */
extern "C" void ov014_021e0788_usa_HighlightAvailableRecordSlot(ComicHome *home) {
  int i;
  home->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  u8 *comic = gComicWork;
  for (i = 0; i < COMIC_HOME_PANELS; i++) {
    if (IsComicPanelUsed(home, comic, i)) {
      MenuSprite *thumbnail = &home->panelSprites[i];
      ATTRIBUTES(thumbnail)->palette = COMIC_PALETTE_USED;
      thumbnail->flags |= SCENE_CONTROL_LOCKED;
    }
  }
  MenuSprite *source = &home->panelSprites[home->copySource];
  ATTRIBUTES(source)->palette = COMIC_PALETTE_SOURCE;
  for (int i = 0; i < COMIC_HOME_PANELS; i++) {
    if (!IsComicPanelUsed(home, comic, i)) {
      gComicSelectedPanel = i;
      ChooseComicPanel(home, i);
      break;
    }
  }
  MoveDisplayObjectToObject(&home->panelSprites[COMIC_CURSOR], &home->panelSprites[gComicSelectedPanel], 8, 4);
  home->tabGroup.flags |= SCENE_CONTROL_LOCKED;
  SetControlVisibility(&home->panelButtonList, 0);
  SetControlVisibility(&home->copyList, 1);
}
