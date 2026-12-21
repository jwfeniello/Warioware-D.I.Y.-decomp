#include "wwdiy/center_exchange.h"
extern "C" {
void ResetKeyboardResult(Keyboard *), SetKeyboardPage(Keyboard *, int),
    SetControlVisibility(void *, int), JumpObjectMotionToStart(MenuSprite *), JumpObjectMotionToForwardEnd(MenuSprite *),
    SetFooterButton(CenterScene *, int button, int shown, int atOnce), SetMotionReverse(MenuSprite *, int),
    SetKeyboardCancelAnimation(Keyboard *, int),   /* cancelAnimation */
    SetKeyboardOkAnimation(Keyboard *, int),               /* okAnimation */
    SetKeyboardText(Keyboard *, unsigned char *);
}
#define ANIM_BLANK 170

/* Opens the keyboard on the board with a starting text. `okShown` and
 * `okHidden` say whether the footer's OK is there already; the keyboard's own
 * OK and Cancel start blank (UseKeyboardButtons shows them later). */
extern "C" void OpenCenterKeyboard(
    CenterScene *scene, unsigned char *text, SceneCallback onOk, SceneCallback onCancel,
    unsigned char okShown, unsigned char okHidden) {
  ResetKeyboardResult(scene->keyboard);
  SetKeyboardPage(scene->keyboard, 0);
  SetControlVisibility(scene->keyboard, 1);
  scene->keyboard->onConfirm = onOk;
  scene->keyboard->onCancel = onCancel;
  if (okShown) {
    JumpObjectMotionToStart(&scene->keyboard->okButton);
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 1);
  }
  if (okHidden) {
    JumpObjectMotionToForwardEnd(&scene->keyboard->okButton);
    SetFooterButton(scene, CENTER_BUTTON_OK, 0, 1);
  }
  JumpObjectMotionToStart(&scene->keyboard->cancelButton);
  SetMotionReverse(&scene->keyboard->cancelButton, 1);
  SetKeyboardCancelAnimation(scene->keyboard, ANIM_BLANK);
  SetKeyboardOkAnimation(scene->keyboard, ANIM_BLANK);
  SetKeyboardText(scene->keyboard, text);
  SetControlVisibility(&scene->boardList, 1);
}
