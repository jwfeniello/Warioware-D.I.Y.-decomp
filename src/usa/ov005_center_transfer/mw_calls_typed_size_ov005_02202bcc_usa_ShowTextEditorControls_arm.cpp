/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenCenterKeyboard ov005_02202bcc_usa_ShowTextEditorControls
#define SetControlVisibility target_0200ea20
#define JumpObjectMotionToStart target_0200e47c
#define SetFooterButton target_0220185c
#define ResetKeyboardResult target_0203b330
#define SetKeyboardPage target_0203b2b8
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define SetKeyboardCancelAnimation target_021e3bd0
#define SetKeyboardOkAnimation target_021e3bb0
#define SetKeyboardText target_0203b350
/* NAMES END */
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
