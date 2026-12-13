/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define IsValidArchiveHeader target_0202da58
#define ShowControlWithParams target_02012198
#define OpenImportPanelPicker target_021e0ae8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
/* Declared volatile: the retail code reloads it where it is read. */
extern volatile int gComicSelectedPanel;
extern u8 gComicImporting, gComicImportSource[], gComicWork[], gSaveManagerHigh[];
extern MemberCallbackRecord gNoCallback;
int IsValidArchiveHeader(u8 *);
void ShowControlWithParams(SceneFade *, int, int, int, int),
    target_021defd8(ComicHome *), OpenImportPanelPicker(ComicHome *, int);
}

/* The shown comic (SaveManager.writeRecord), stored through a volatile
 * pointer as the retail code does. */
#define WRITE_RECORD (*(u8 *volatile *)(gSaveManagerHigh + SAVE_HIGH_WRITE_RECORD))

/* Virtual slot 13 of the scene, probably run when the screen comes back
 * from a scene above it (proposed ResumeComicHome). Back from the shop
 * during an import: if a comic was chosen (a valid header in the import
 * buffer) and the tab group is on the panels tab, the screen is set up on
 * that comic and the import picker opens; with no comic chosen the import
 * ends and the screen shows the work comic again. Otherwise the screen is
 * just set up again (func_ov014_021defd8, SetUpComicHome). Then it fades
 * in. */
extern "C" void ov014_021dee1c_usa_RestoreSceneRecordOnEntry(ComicHome *home) {
  if (gComicImporting) {
    u8 *source = gComicImportSource;
    if (IsValidArchiveHeader(source)) {
      if (!home->tabGroup.selected) {
        WRITE_RECORD = source;
        target_021defd8(home);
        OpenImportPanelPicker(home, 0);
      }
    } else {
      WRITE_RECORD = gComicWork;
      gComicImporting = 0;
      home->shownPanel = gComicSelectedPanel;
      target_021defd8(home);
    }
  } else
    target_021defd8(home);
  ShowControlWithParams(&home->fade, COMIC_FADE_IN, COMIC_FADE_FRAMES, 1, 1);
  *(MemberCallbackRecord *)&home->fade.done = gNoCallback;
}
