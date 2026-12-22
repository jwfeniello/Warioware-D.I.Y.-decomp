#include "generated/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov012_game_maker.h"
extern "C" {
extern u8 gMakerCallbacks[];
}
/* Callback table entry run when the keyboard has closed (byte offset 0x1A8). */
#define CALLBACK_KEYBOARD_CLOSED (53 * 8)

/* Keyboard cancel callback: closes the keyboard (callback 53 when it is
 * gone), stops the OK and random buttons, clears bit 0 of the base's first
 * widget and, on the assembly tab, redraws the command text. */
extern "C" void CancelMakerTextEdit(MicrogameMaker *scene) {
  StartMotionDelay((u8 *)&scene->textEditor, MAKER_ANIMATION_CLOSE);
  MemberCallbackRecord cb = *(MemberCallbackRecord *)(gMakerCallbacks + CALLBACK_KEYBOARD_CLOSED);
  cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->textEditor.list.done = cb;
  SetMotionReverse((u8 *)&scene->textEditor.okButton, 0);
  SetMotionReverse((u8 *)&scene->textEditor.randomButton, 0);
  MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
  if (scene->tabGroup.selected == MAKER_TAB_ASSEMBLY)
    DrawCommandText((u8 *)scene);
}
