/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwitchComicHomeTab ov014_021dfd78_usa_call
#define DeleteComicPanelAndRefresh ov014_021e0750_usa_call
#define SelectComicPanel ov014_021e0ab0_usa_call
#define PressComicTitleNothing ov014_021e0ae4_usa_call
#define SelectImportPanel ov014_021e0c90_usa_call
#define ShowComicHomeControls ov014_021e1390_usa_call
#define HideComicHomeControls ov014_021e180c_usa_call
#define CountFreeComicPanels ov014_021e25a4_usa_call
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define ShowComicHomeTab target_021e18a8
#define ChooseComicPanel target_021e1c78
#define DeleteComicPanel target_021e2554
#define DrawComicPanelThumbnails target_021e1f4c
#define LoadComicHomeTabBackground target_021e1994
#define ShowComicTabControls target_021e1a10
#define IsComicPanelLocked target_021e25fc
#define IsComicPanelUsed target_021e2330
/* NAMES END */
#include "wwdiy/comic_home.h"

extern "C" {
extern int gComicHomeTab;
extern int gComicSelectedPanel;
extern unsigned char gComicWork[];
void PlaySoundEffect(unsigned char *, int);
void ShowComicHomeTab(ComicHome *home);
void DeleteComicPanel(ComicHome *home, int panel);
void DrawComicPanelThumbnails(ComicHome *home);
void ChooseComicPanel(ComicHome *home, int panel);
void SetControlVisibility(void *, int);
void LoadComicHomeTabBackground(ComicHome *home);
void ShowComicTabControls(ComicHome *home);
int IsComicPanelLocked(ComicHome *home, int panel);
int IsComicPanelUsed(ComicHome *home, unsigned char *comic, int panel);
}

/* Handler of the tab buttons (panels and title): shows the chosen tab. */
extern "C" void SwitchComicHomeTab(ComicHome *home) {
  PlaySoundEffect(home->base.sounds[0], COMIC_SOUND_SWITCH_TAB);
  gComicHomeTab = home->tabGroup.selected;
  ShowComicHomeTab(home);
}

/* Answer Yes to "Delete this panel?": empties the chosen panel and draws
 * the thumbnails again. */
extern "C" void DeleteComicPanelAndRefresh(ComicHome *home) {
  DeleteComicPanel(home, gComicSelectedPanel);
  ShowComicHomeTab(home);
  DrawComicPanelThumbnails(home);
  PlaySoundEffect(home->base.sounds[0], COMIC_SOUND_PANEL_DELETED);
}

/* Press handler of the four panel thumbnails: chooses another panel. */
extern "C" void SelectComicPanel(ComicHome *home, MenuSprite *thumbnail) {
  int panel = thumbnail->id;
  if (gComicSelectedPanel != panel) {
    ChooseComicPanel(home, panel);
    PlaySoundEffect(home->base.sounds[0], COMIC_SOUND_SELECT_PANEL);
  }
}

/* Handler of the title sprite, which does nothing. */
extern "C" void PressComicTitleNothing(void) {
}

/* Press handler of the thumbnails in the import picker: chooses another
 * panel of the other comic. The cursor holds the panel chosen so far. */
extern "C" void SelectImportPanel(ComicHome *home, MenuSprite *thumbnail) {
  int panel = thumbnail->id;
  if (home->importSprites[COMIC_CURSOR].id != panel) {
    ChooseComicPanel(home, panel);
    PlaySoundEffect(home->base.sounds[0], COMIC_SOUND_SELECT_PANEL);
  }
}

/* Back from the title keyboard: hides it and shows the tab's background
 * and controls again. */
extern "C" void ShowComicHomeControls(ComicHome *home) {
  SetControlVisibility(&home->keyboard, 0);
  LoadComicHomeTabBackground(home);
  ShowComicTabControls(home);
  SetControlVisibility(&home->tabGroup, 1);
  SetControlVisibility(&home->menuList, 1);
}

/* Hides every list of the screen, before the import picker or the title
 * keyboard opens over it. */
extern "C" void HideComicHomeControls(ComicHome *home) {
  SetControlVisibility(&home->tabGroup, 0);
  SetControlVisibility(&home->menuList, 0);
  SetControlVisibility(&home->emptyList, 0);
  SetControlVisibility(&home->panelButtonList, 0);
  SetControlVisibility(&home->copyList, 0);
  SetControlVisibility(&home->panelList, 0);
  SetControlVisibility(&home->titleList, 0);
  SetControlVisibility(&home->importList, 0);
  SetControlVisibility(&home->keyboard, 0);
}

/* How many of the comic's four panels can still be drawn: neither locked
 * nor started. */
extern "C" int CountFreeComicPanels(ComicHome *home) {
  int count = 0;
  for (int panel = 0; panel < COMIC_HOME_PANELS; ++panel) {
    if (IsComicPanelLocked(home, panel) == 0 && !IsComicPanelUsed(home, gComicWork, panel))
      ++count;
  }
  return count;
}
