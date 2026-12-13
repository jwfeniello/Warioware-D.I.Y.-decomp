/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gSaveManagerHigh target_021cad24
#define CopyComicPanelFrom target_021e2498
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
/* Declared volatile: the retail code reloads it where it is read. */
extern volatile int gComicSelectedPanel;
extern u8 gComicImporting, gComicImportSource[], gComicWork[],
    gSaveManagerHigh[], target_020ca010[];
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
void CopyComicPanelFrom(ComicHome *, u8 *, int, int), RestartControlAnimation(SceneList *, int),
    ShowControlWithParams(SceneFade *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}

/* "Import this panel?" answered yes (COMIC_CB_IMPORT, proposed
 * ImportComicPanel): copies the panel picked in the other comic into the
 * chosen panel of the work comic, shows the work comic again and ends the
 * import; then fades out with the menu music, and when the scene's
 * control has run its 32 frames redraws the screen (COMIC_CB_SHOW_IMPORTED). */
extern "C" void ov014_021e0ea8_usa_FinishSceneRecordSwitch(ComicHome *home) {
  CopyComicPanelFrom(home, gComicImportSource, home->importSprites[COMIC_CURSOR].id, gComicSelectedPanel);
  *(u8 *volatile *)(gSaveManagerHigh + SAVE_HIGH_WRITE_RECORD) = gComicWork;
  gComicImporting = 0;
  home->shownPanel = gComicSelectedPanel;
  RestartControlAnimation(&home->base.control, COMIC_CONTROL_FRAMES_LONG);
  MemberCallbackRecord action = gComicHomeCallbacks[COMIC_CB_SHOW_IMPORTED];
  action.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&home->base.control.done = action;
  ShowControlWithParams(&home->fade, COMIC_FADE_OUT, COMIC_FADE_FRAMES, 1, 1);
  ResetMenuSoundState(target_020ca010, COMIC_MUSIC_FADE_FRAMES);
}
