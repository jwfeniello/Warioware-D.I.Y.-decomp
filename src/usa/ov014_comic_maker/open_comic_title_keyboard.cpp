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

/* After the title Edit button's animation (COMIC_CB_EDIT_TITLE, proposed
 * OpenComicTitleKeyboard): hides the screen's controls, unlocks the
 * scene's control, loads the keyboard's background into main BG0 and
 * opens the keyboard on the work comic's title, with the random button
 * (random titles from message bank 31, MesgMName.bmg). OK commits the
 * title (COMIC_CB_COMMIT_TITLE), cancel closes it (COMIC_CB_CANCEL_TITLE). */
extern "C" void ov014_021e1110_usa_OpenSceneTextEditor(ComicHome *home) {
  HideComicHomeControls(home);
  home->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  SetRomDirectory(str_Menu_MTH);
  LoadScreenTilemap(gBgLayers, str_MTHName_NSCR, 0, 0);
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
  JumpObjectMotionToForwardEnd(&home->keyboard.okButton);
  JumpObjectMotionToForwardEnd(&home->keyboard.cancelButton);
  JumpObjectMotionToForwardEnd(&home->keyboard.randomButton);
  SetMotionReverse(&home->keyboard.okButton, 1);
  SetMotionReverse(&home->keyboard.cancelButton, 1);
  SetMotionReverse(&home->keyboard.randomButton, 1);
}
