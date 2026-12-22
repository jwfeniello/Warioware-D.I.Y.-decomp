#include "wwdiy/record_home.h"
#include "wwdiy/decls/main_display.h"
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
void CopyWholeTilemap(BgLayer *, int, void *),
    SetControlVisibility(void *, int), ApplyRecordEditLock(RecordHome *);
int IsRecordSongBlank(RecordHome *);
const char *GetMessageString(u8 *, int);
}
/* Sets how far in front a tab is drawn (a byte field, written from an int as
 * in the retail code). */
static inline void setTabPriority(RecordHomeTab *tab, int value) {
  tab->sprite.objPriority = (u8)value;
}

/* Shows the page of the chosen tab: draws its tab in front, loads its
 * background into main BG0, shows its lists (the song page's Make or
 * Make/Delete list by IsRecordSongBlank) and its help text, then
 * applies the edit lock (ApplyRecordEditLock). */
extern "C" void SelectPreviewScenePage(RecordHome *home) {
  home->page = home->pageTabGroup.selected;
  for (int tab = 0; tab < RECORD_HOME_PAGES; ++tab) {
    int page = home->page;
    RecordHomeTab *pageTab = home->pageTabs + tab;
    setTabPriority(pageTab, tab != page);
  }
  CopyWholeTilemap(gBgLayers, 0, home->pageBackgrounds[home->page]);
  switch (home->page) {
  case RECORD_HOME_PAGE_SONG:
    SetControlVisibility(&home->barList, 1);
    SetControlVisibility(&home->titleList, 0);
    SetControlVisibility(&home->timeList, 1);
    if (IsRecordSongBlank(home)) {
      SetControlVisibility(&home->makeList, 1);
      SetControlVisibility(&home->editList, 0);
    } else {
      SetControlVisibility(&home->makeList, 0);
      SetControlVisibility(&home->editList, 1);
    }
    SetControlVisibility(&home->nameList, 0);
    RECORD_HOME_HELP(home)->text = GetMessageString(gMessageBank, RECORD_HOME_MSG_SONG_HELP);
    break;
  case RECORD_HOME_PAGE_TITLE:
    SetControlVisibility(&home->barList, 0);
    SetControlVisibility(&home->titleList, 1);
    SetControlVisibility(&home->timeList, 0);
    SetControlVisibility(&home->makeList, 0);
    SetControlVisibility(&home->editList, 0);
    SetControlVisibility(&home->nameList, 1);
    RECORD_HOME_HELP(home)->text = GetMessageString(gMessageBank, RECORD_HOME_MSG_TITLE_HELP);
    break;
  }
  RestartHelpText(home->base.helpText);
  RECORD_HOME_HELP(home)->changed = 1;
  ApplyRecordEditLock(home);
}
