/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gEditLock target_021a2c24
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern int gEditLock;
extern u8 target_020ca010[];
void ResetMenuSoundState(u8 *, int), ShowControlWithParams(SceneFade *, int, int, int, int);
}

/* Leaves the screen (COMIC_CB_LEAVE, proposed LeaveComicHome): fades out,
 * then returns to the screen below (COMIC_CB_CLOSE). The menu music fades
 * too unless gEditLock is COMIC_EDIT_FREE or COMIC_EDIT_4 (probably it goes
 * on in the screen below then). */
extern "C" void ov014_021e1528_usa_StartSceneTransition(ComicHome *home) {
  ShowControlWithParams(&home->fade, COMIC_FADE_OUT, COMIC_FADE_FRAMES, 1, 1);
  MemberCallbackRecord action = gComicHomeCallbacks[COMIC_CB_CLOSE];
  action.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&home->fade.done = action;
  if (gEditLock != COMIC_EDIT_FREE && gEditLock != COMIC_EDIT_4)
    ResetMenuSoundState(target_020ca010, COMIC_MUSIC_FADE_FRAMES);
}
