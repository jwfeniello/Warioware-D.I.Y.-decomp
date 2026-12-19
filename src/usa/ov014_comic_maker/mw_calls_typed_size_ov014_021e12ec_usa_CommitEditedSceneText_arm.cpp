/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMotionReverse target_0200ee2c
#define GetKeyboardResult target_0203b55c
#define DrawComicTitle target_021e1dd8
#define StartMotionDelay target_0200f274
#define str_Menu_MTH target_021e395c
#define str_MTHName_NSCR target_021e3a14
#define HideComicHomeControls target_021e180c
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define ResetKeyboardResult target_0203b330
#define LoadKeyboard target_0203ac8c
#define ShowKeyboardRandomButton target_0203cd4c
#define PickRandomComicTitle target_0203a648
#define SetKeyboardText target_0203b350
#define SetControlVisibility target_0200ea20
#define JumpObjectMotionToForwardEnd target_0200e4a4
/* NAMES END */
#include "generated/member_callback.h"
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
/* gComicWork as bytes and its title (gComicWorkTitle); "Menu/MTH" and
 * "MTHName.NSCR", the keyboard's background. */
extern u8 gComicWork[], gComicWorkTitle[], str_Menu_MTH[], str_MTHName_NSCR[];
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
void HideComicHomeControls(ComicHome *), SetRomDirectory(u8 *),
    LoadScreenTilemap(BgLayer *, u8 *, int, int), ResetKeyboardResult(Keyboard *),
    LoadKeyboard(Keyboard *, int, int, int, int), ShowKeyboardRandomButton(Keyboard *, int),
    PickRandomComicTitle(unsigned char *), SetKeyboardText(Keyboard *, u8 *),
    SetControlVisibility(Keyboard *, int), JumpObjectMotionToForwardEnd(MenuSprite *),
    SetMotionReverse(MenuSprite *, int), GetKeyboardResult(Keyboard *, u8 *, int),
    DrawComicTitle(ComicHome *), StartMotionDelay(Keyboard *, int);
}

/* The keyboard's OK (COMIC_CB_COMMIT_TITLE, proposed CommitComicTitle):
 * writes the typed text into the work comic's title and redraws it, then
 * closes the keyboard (its animation, then COMIC_CB_TITLE_DONE shows the
 * screen's controls again), stops the cancel and random buttons and
 * switches off the prompt background's widget. */
extern "C" void ov014_021e12ec_usa_CommitEditedSceneText(ComicHome *home) {
  gComicWork[COMIC_HOME_TITLE_END] = 0;
  GetKeyboardResult(&home->keyboard, gComicWorkTitle, 0);
  DrawComicTitle(home);
  StartMotionDelay(&home->keyboard, COMIC_CONTROL_FRAMES);
  MemberCallbackRecord done = gComicHomeCallbacks[COMIC_CB_TITLE_DONE];
  done.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&home->keyboard.list.done = done;
  SetMotionReverse(&home->keyboard.cancelButton, 0);
  SetMotionReverse(&home->keyboard.randomButton, 0);
  *COMIC_WIDGET_ACTIVE_FLAGS(home) &= ~1;
}
