/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFactoryKeyboard ov006_021e1070_usa_ActivateSceneTextEditor
#define SetControlVisibility target_0200ea20
#define SetKeyboardPage target_0203b2b8
#define ResetKeyboardResult target_0203b330
/* NAMES END */
#include "wwdiy/factory_settings.h"
extern "C" {
void SetControlVisibility(void *, int), SetKeyboardPage(Keyboard *, int),
    ResetKeyboardResult(Keyboard *);
}

/* Shows the keyboard for the name or brand screen: page 0, with this
 * screen's callbacks for OK (FACTORY_STEP_CONFIRM_TEXT), cancel
 * (FACTORY_STEP_CANCEL_TEXT) and a change of the text
 * (FACTORY_STEP_PREVIEW_BRAND). */
extern "C" void ShowFactoryKeyboard(FactoryScene *scene) {
  SetKeyboardPage(&scene->keyboard, 0);
  SceneCallback confirm = gFactorySteps[FACTORY_STEP_CONFIRM_TEXT];
  confirm.adjust -= SCENE_CALLBACK_ADJUST;
  scene->keyboard.onConfirm = confirm;
  SceneCallback cancel = gFactorySteps[FACTORY_STEP_CANCEL_TEXT];
  cancel.adjust -= SCENE_CALLBACK_ADJUST;
  scene->keyboard.onCancel = cancel;
  SceneCallback change = gFactorySteps[FACTORY_STEP_PREVIEW_BRAND];
  change.adjust -= SCENE_CALLBACK_ADJUST;
  scene->keyboard.onChange = change;
  SetControlVisibility(&scene->keyboard, 1);
  ResetKeyboardResult(&scene->keyboard);
}
