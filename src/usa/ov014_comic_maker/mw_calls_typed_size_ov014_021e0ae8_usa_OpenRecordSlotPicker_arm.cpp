/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define HideComicHomeControls target_021e180c
#define str_Menu_MTH target_021e395c
#define str_MTH2_NSCR target_021e3a08
#define PlaceDisplayObjectAt target_0200ef78
#define DrawPromptTextLayer target_02038ca0
#define DrawComicPanelThumbnails target_021e1f4c
#define ChooseComicPanel target_021e1c78
#define SetEntryAnimation target_02011960
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define SetHelpText target_020176c4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
/* The overlay's file names: "Menu/MTH" and "MTH2.NSCR", the import
 * picker's background. */
extern u8 gMessageBank[], str_Menu_MTH[], str_MTH2_NSCR[];
u8 *GetMessageString(u8 *, int);
void HideComicHomeControls(ComicHome *, int), SetControlVisibility(void *, int),
    PlaceDisplayObjectAt(MenuSprite *, MenuSprite *), DrawPromptTextLayer(ComicHome *, CanvasSurface *, u8 *),
    DrawComicPanelThumbnails(ComicHome *), ChooseComicPanel(ComicHome *, int),
    SetEntryAnimation(MenuSprite *, int, int), SetRomDirectory(u8 *),
    LoadScreenTilemap(void *, u8 *, int, int), SetHelpText(void *, u8 *);
}

/* Opens the import picker on the comic chosen in the shop
 * (COMIC_CB_OPEN_IMPORT_PICKER, proposed OpenImportPanelPicker; also after
 * "Import this panel?" is answered no). Hides the screen's other controls
 * and two header sprites, puts the cursor on the first panel that can be
 * imported (a thumbnail without SCENE_CONTROL_LOCKED; func_ov014_021e1f4c
 * probably locks the empty ones) and shows it large, with the OK button;
 * when there is none, the marks and OK are hidden. Shows "Import which
 * panel?", the picker's background on main BG0 and its help text. The
 * second argument is passed on but not used (HideComicHomeControls
 * takes only the scene). */
extern "C" void ov014_021e0ae8_usa_OpenRecordSlotPicker(ComicHome *home, int mode) {
  HideComicHomeControls(home, mode);
  SetControlVisibility(&home->importList, 1);
  SetControlVisibility(&home->headerSprites[COMIC_HEADER_SLOT], 0);
  SetControlVisibility(&home->headerSprites[COMIC_HEADER_LOCK], 0);
  SetControlVisibility(&home->importSprites[COMIC_CURSOR], 0);
  for (int i = 0; i < COMIC_HOME_PANELS; i++) {
    MenuSprite *thumbnail = &home->importSprites[i];
    if (!MENU_CONTROL_BITS(thumbnail)->locked) {
      SetControlVisibility(&home->importSprites[COMIC_CURSOR], 1);
      home->importSprites[COMIC_CURSOR].id = i;
      PlaceDisplayObjectAt(&home->importSprites[COMIC_CURSOR], thumbnail);
      home->shownPanel = i;
      break;
    }
  }
  DrawPromptTextLayer(home, &home->windowImage, GetMessageString(gMessageBank, COMIC_MSG_WHICH_PANEL));
  if (MENU_CONTROL_BITS(&home->importSprites[COMIC_CURSOR])->visible) {
    SetControlVisibility(&home->importSprites[COMIC_IMPORT_OK], 1);
    DrawComicPanelThumbnails(home);
    ChooseComicPanel(home, home->shownPanel);
  } else {
    for (int i = 0; i < COMIC_HOME_PANELS; i++)
      SetEntryAnimation(&home->importSprites[COMIC_MARK + i], 0, 0);
    SetControlVisibility(&home->importSprites[COMIC_IMPORT_OK], 0);
  }
  SetRomDirectory(str_Menu_MTH);
  LoadScreenTilemap(gBgLayers, str_MTH2_NSCR, 0, 0);
  SetHelpText(home->base.helpText, GetMessageString(gMessageBank, COMIC_MSG_HELP_IMPORT));
}
