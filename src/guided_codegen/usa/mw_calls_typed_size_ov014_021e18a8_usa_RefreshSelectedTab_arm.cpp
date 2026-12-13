/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ResetScrollState target_02017330
#define LoadComicHomeTabBackground target_021e1994
#define ShowComicTabControls target_021e1a10
#define UpdateComicGuidePose target_021e1ad0
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
extern int gComicHomeTab;
extern u8 gMessageBank[];
u8 *GetMessageString(u8 *, int);
void ResetScrollState(void *), LoadComicHomeTabBackground(ComicHome *), ShowComicTabControls(ComicHome *),
    UpdateComicGuidePose(ComicHome *);
}

/* Shows the tab gComicHomeTab (proposed ShowComicHomeTab): the other tab
 * gets OBJ priority 1 (drawn behind), the help text becomes the tab's, and
 * the background, controls and guide follow. */
extern "C" void ov014_021e18a8_usa_RefreshSelectedTab(ComicHome *home) {
  for (int i = 0; i < COMIC_HOME_TABS; i++) {
    MenuSprite *tab = &home->tabs[i].sprite;
    int priority = i != gComicHomeTab;
    ((ComicSpriteAttributes *)&tab->attributes)->priority = (u8)priority;
  }
  switch (gComicHomeTab) {
  case COMIC_TAB_PANELS:
    COMIC_HELP(home)->text = (const char *)GetMessageString(gMessageBank, COMIC_MSG_HELP_PANELS);
    break;
  case COMIC_TAB_TITLE:
    COMIC_HELP(home)->text = (const char *)GetMessageString(gMessageBank, COMIC_MSG_HELP_TITLE);
    break;
  }
  ResetScrollState(home->base.helpText);
  COMIC_HELP(home)->changed = 1;
  LoadComicHomeTabBackground(home);
  ShowComicTabControls(home);
  UpdateComicGuidePose(home);
}
