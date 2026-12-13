/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define HideComicHomeControls target_021e180c
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define ResetKeyboardResult target_0203b330
#define LoadKeyboard target_0203ac8c
#define ShowKeyboardRandomButton target_0203cd4c
#define PickRandomComicTitle target_0203a648
#define SetKeyboardText target_0203b350
#define SetControlVisibility target_0200ea20
#define GetKeyboardResult target_0203b55c
#define DrawComicTitle target_021e1dd8
#define RestartControlAnimation target_0200f274
#define gBgLayers target_021a0ad0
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

/* After the title Edit button's animation (COMIC_CB_EDIT_TITLE, proposed
 * OpenComicTitleKeyboard): hides the screen's controls, unlocks the
 * scene's control, loads the keyboard's background into main BG0 and
 * opens the keyboard on the work comic's title, with the random button
 * (random titles from message bank 31, MesgMName.bmg). OK commits the
 * title (COMIC_CB_COMMIT_TITLE), cancel closes it (COMIC_CB_CANCEL_TITLE). */
extern "C" void ov014_021e1110_usa_OpenSceneTextEditor(ComicHome *home) {
  HideComicHomeControls(home);
  home->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  LoadTwoResources(target_021e395c);
  LoadScreenTilemap(gBgLayers, target_021e3a14, 0, 0);
  ResetKeyboardResult(&home->keyboard);
  LoadKeyboard(&home->keyboard, COMIC_KEYBOARD_ARGS);
  ShowKeyboardRandomButton(&home->keyboard, 1);
  home->keyboard.randomText = PickRandomComicTitle;
  gComicWork[COMIC_HOME_TITLE_END] = 0;
  SetKeyboardText(&home->keyboard, gComicWorkTitle);
  SetControlVisibility(&home->keyboard, 1);
  MemberCallbackRecord onConfirm = gComicHomeCallbacks[COMIC_CB_COMMIT_TITLE];
  onConfirm.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&home->keyboard.onConfirm = onConfirm;
  MemberCallbackRecord onCancel = gComicHomeCallbacks[COMIC_CB_CANCEL_TITLE];
  onCancel.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&home->keyboard.onCancel = onCancel;
  CloseControlIfOpen(&home->keyboard.okButton);
  CloseControlIfOpen(&home->keyboard.cancelButton);
  CloseControlIfOpen(&home->keyboard.randomButton);
  SetAnimationActive(&home->keyboard.okButton, 1);
  SetAnimationActive(&home->keyboard.cancelButton, 1);
  SetAnimationActive(&home->keyboard.randomButton, 1);
}
