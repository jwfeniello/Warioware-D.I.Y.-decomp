/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/comic_home.h"
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
}
/* prompt_positions.h declares the scene and controls of these calls as
 * u8 pointers. */
#define SCENE(home) ((u8 *)(home))
extern "C" {
extern u8 target_020ca010[];
extern u8 gComicImporting;
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(SceneFade *, int, int, int, int);
}

/* The Import button of an unused panel (COMIC_CB_PRESS_IMPORT, proposed
 * PressImportPanel): fades out with the menu music, then opens the shop to
 * choose the comic to import from (COMIC_CB_OPEN_IMPORT_SHOP); the import
 * runs from here on (gComicImporting). */
extern "C" void ov014_021e0538_usa_UpdateSceneControls(ComicHome *home,
                                                       MenuSprite *button) {
  ActivateButtonAndPlaySound(SCENE(home), SCENE(button), 0, 1, 0);
  ShowControlWithParams(&home->fade, COMIC_FADE_OUT, COMIC_FADE_FRAMES, 1, 1);
  {
    MemberCallbackRecord callback = gComicHomeCallbacks[COMIC_CB_OPEN_IMPORT_SHOP];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&home->fade.done = callback;
  }
  ResetMenuSoundState(target_020ca010, COMIC_MUSIC_FADE_FRAMES);
  gComicImporting = 1;
}
