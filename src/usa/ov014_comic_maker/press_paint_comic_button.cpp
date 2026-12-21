#include "generated/member_callback.h"
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
/* SceneBase.widgets[0] byte COMIC_WIDGET_ACTIVE_BYTE as a bit field. */
struct Flags {
  u8 enabled : 1, other : 7;
};
extern "C" {
extern int gComicHomeTab, gComicSelectedPanel;
extern u8 gSound[], gMessageBank[];
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
int IsComicPanelLocked(ComicHome *, int), IsComicTitleLocked(ComicHome *);
void ShowButtonStateAndPlaySound(ComicHome *, MenuSprite *, int, int, int),
    StartDisplayFade(SceneFade *, int, int, int, int), StopMusic(u8 *, int),
    StartMotionDelay(SceneList *, int), SetControlVisibility(SceneWidget *, int),
    DrawPromptTextLayer(ComicHome *, CanvasSurface *, u8 *);
u8 *GetMessageString(u8 *, int);
}

/* The press style ShowButtonStateAndPlaySound gets: 3 when the panel or
 * title is locked, 1 otherwise (probably a different sound). */
#define PRESS_NORMAL 1
#define PRESS_LOCKED 3

/* The Draw and Edit buttons (COMIC_CB_PRESS_DRAW, COMIC_CB_PRESS_EDIT;
 * proposed PressPaintComicButton). Panels tab: fades out with the menu
 * music and opens the paint screen on the chosen panel
 * (COMIC_CB_PAINT_PANEL). Title tab: locks the scene's control, shows
 * "Name the comic." on the prompt background and opens the keyboard when
 * the control's animation ends (COMIC_CB_EDIT_TITLE). */
extern "C" void ov014_021e03d4_usa_ActivateSelectedRecordTab(ComicHome *home,
                                                             MenuSprite *button) {
  switch (gComicHomeTab) {
  case COMIC_TAB_PANELS:
    ShowButtonStateAndPlaySound(home, button, 0, !IsComicPanelLocked(home, gComicSelectedPanel) ? PRESS_NORMAL : PRESS_LOCKED,
                    0);
    StartDisplayFade(&home->fade, COMIC_FADE_OUT, COMIC_FADE_FRAMES, 1, 1);
    {
      MemberCallbackRecord action = gComicHomeCallbacks[COMIC_CB_PAINT_PANEL];
      action.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      *(MemberCallbackRecord *)&home->fade.done = action;
    }
    StopMusic(gSound, COMIC_MUSIC_FADE_FRAMES);
    break;
  case COMIC_TAB_TITLE:
    ShowButtonStateAndPlaySound(home, button, 0, !IsComicTitleLocked(home) ? PRESS_NORMAL : PRESS_LOCKED, 0);
    StartMotionDelay(&home->base.control, COMIC_CONTROL_FRAMES);
    {
      MemberCallbackRecord action = gComicHomeCallbacks[COMIC_CB_EDIT_TITLE];
      action.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      *(MemberCallbackRecord *)&home->base.control.done = action;
    }
    home->base.control.flags |= SCENE_CONTROL_LOCKED;
    SetControlVisibility(&home->base.widgets[0], 1);
    ((Flags *)COMIC_WIDGET_ACTIVE_FLAGS(home))->enabled = 1;
    DrawPromptTextLayer(home, &home->windowImage, GetMessageString(gMessageBank, COMIC_MSG_NAME_COMIC));
    break;
  }
}
