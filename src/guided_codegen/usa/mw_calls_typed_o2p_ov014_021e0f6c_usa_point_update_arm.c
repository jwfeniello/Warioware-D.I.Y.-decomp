/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20_a2
#define ShowControlWithParams target_02012198_a5
#define ShowComicHomeTab target_021e18a8_a1
#define ChooseComicPanel target_021e1c78_a2
#define DrawComicTitle target_021e1dd8_a1
#define DrawComicPanelThumbnails target_021e1f4c_a1
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef unsigned char u8;

/* A callback as two words: the function and the adjustment. */
typedef struct Callback { s32 function, adjust; } Callback;
extern s32 gComicSelectedPanel;
extern Callback gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern void SetControlVisibility(void *, s32);
extern void ShowControlWithParams(SceneFade *, s32, s32, s32, u8);
extern void ShowComicHomeTab(ComicHome *);
extern void ChooseComicPanel(ComicHome *, s32);
extern void DrawComicTitle(ComicHome *);
/* func_ov014_021e1f4c (not matched): draws the panels' thumbnails. */
extern void DrawComicPanelThumbnails(void *);

/* After an import (COMIC_CB_SHOW_IMPORTED, proposed ShowImportedComicPanel):
 * redraws the tab, the title and the thumbnails for the work comic,
 * chooses the panel imported into, shows the tabs, the menu and the two
 * header sprites the picker hid, and fades in; then "You imported a
 * panel!" (COMIC_CB_SAY_IMPORTED). */
void ov014_021e0f6c_usa_point_update(ComicHome *home)
{
  ShowComicHomeTab(home);
  DrawComicTitle(home);
  DrawComicPanelThumbnails(home);
  ChooseComicPanel(home, gComicSelectedPanel);
  SetControlVisibility(&home->tabGroup, 1);
  SetControlVisibility(&home->menuList, 1);
  SetControlVisibility(&home->headerSprites[COMIC_HEADER_SLOT], 1);
  SetControlVisibility(&home->headerSprites[COMIC_HEADER_LOCK], 1);
  {
      Callback onFaded;
      onFaded.function = gComicHomeCallbacks[COMIC_CB_SAY_IMPORTED].function;
      onFaded.adjust = gComicHomeCallbacks[COMIC_CB_SAY_IMPORTED].adjust - SCENE_CALLBACK_ADJUST;
      *(Callback *)&home->fade.done = onFaded;
  }
  ShowControlWithParams(&home->fade, COMIC_FADE_IN, COMIC_FADE_FRAMES, 1, 1);
}
