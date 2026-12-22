#include "generated/member_callback.h"
#include "wwdiy/comic_home.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern u8 gSound[];
}

/* Leaves the screen (COMIC_CB_LEAVE, proposed LeaveComicHome): fades out,
 * then returns to the screen below (COMIC_CB_CLOSE). The menu music fades
 * too unless gEditLock is COMIC_EDIT_FREE or COMIC_EDIT_4 (probably it goes
 * on in the screen below then). */
extern "C" void ov014_021e1528_usa_StartSceneTransition(ComicHome *home) {
  StartDisplayFade(&home->fade, COMIC_FADE_OUT, COMIC_FADE_FRAMES, 1, 1);
  MemberCallbackRecord action = gComicHomeCallbacks[COMIC_CB_CLOSE];
  action.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&home->fade.done = action;
  if (gEditLock != COMIC_EDIT_FREE && gEditLock != COMIC_EDIT_4)
    StopMusic(gSound, COMIC_MUSIC_FADE_FRAMES);
}
