/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAnimationActive target_0200ee2c
#define GetKeyboardResult target_0203b55c
#define DrawComicTitle target_021e1dd8
#define RestartControlAnimation target_0200f274
#define HideComicHomeControls target_021e180c
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define ResetKeyboardResult target_0203b330
#define LoadKeyboard target_0203ac8c
#define ShowKeyboardRandomButton target_0203cd4c
#define PickRandomComicTitle target_0203a648
#define SetKeyboardText target_0203b350
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
extern "C" {
/* gComicWork as bytes and its title (gComicWorkTitle); "Menu/MTH" and
 * "MTHName.NSCR", the keyboard's background. */
extern u8 gComicWork[], gComicWorkTitle[], target_021e395c[], target_021e3a14[];
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
void HideComicHomeControls(ComicHome *), LoadTwoResources(u8 *),
    LoadScreenTilemap(BgLayer *, u8 *, int, int), ResetKeyboardResult(Keyboard *),
    LoadKeyboard(Keyboard *, int, int, int, int), ShowKeyboardRandomButton(Keyboard *, int),
    PickRandomComicTitle(unsigned char *), SetKeyboardText(Keyboard *, u8 *),
    SetControlVisibility(Keyboard *, int), CloseControlIfOpen(MenuSprite *),
    SetAnimationActive(MenuSprite *, int), GetKeyboardResult(Keyboard *, u8 *, int),
    DrawComicTitle(ComicHome *), RestartControlAnimation(Keyboard *, int);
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
  RestartControlAnimation(&home->keyboard, COMIC_CONTROL_FRAMES);
  MemberCallbackRecord done = gComicHomeCallbacks[COMIC_CB_TITLE_DONE];
  done.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&home->keyboard.list.done = done;
  SetAnimationActive(&home->keyboard.cancelButton, 0);
  SetAnimationActive(&home->keyboard.randomButton, 0);
  *COMIC_WIDGET_ACTIVE_FLAGS(home) &= ~1;
}
