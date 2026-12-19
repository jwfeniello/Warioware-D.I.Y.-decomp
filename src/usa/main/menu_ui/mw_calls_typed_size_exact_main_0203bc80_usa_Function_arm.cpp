/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressKeyboardOk main_0203bc80_usa_Function
#define PlaySoundEffect target_02005ba4
#define IsBlankChar target_0203ce5c
#define __dynamic_cast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define IsKeyboardTextBlank target_0203cd60
#define IsKeyboardOriginalBlank target_0203cdd0
#define DrawKeyboardText target_0203c5c4
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef short s16;

class Receiver;
typedef void (Receiver::*Callback)(Keyboard *);
#define KEYBOARD_CALLBACK(field) (*(Callback *)&(field))
#define KEYBOARD_RECEIVER(keyboard) ((Receiver *)(keyboard)->list.receiver)

extern "C" u8 *__dynamic_cast(u8 *, void *, void *, int);
extern "C" void SetSpriteAnimationIndex(u8 *, int);
extern "C" int IsKeyboardTextBlank(Keyboard *);
extern "C" int IsKeyboardOriginalBlank(Keyboard *);
extern "C" void DrawKeyboardText(Keyboard *, u8 *);
extern "C" void PlaySoundEffect(u8 *, int);
extern "C" int IsBlankChar(Keyboard *, u8 *);
/* RTTI of CSprite and of the control class the handlers get. */
extern "C" u8 gTypeInfoCDisplayObject[];
extern "C" u8 gTypeInfoCSprite[];
extern "C" u8 gFont[];

/* The OK button's press handler. Shows the button pressed, then fills the
 * empty cells inside the length with spaces. A blank text is refused
 * unless allowBlank: the text becomes a random one (when the starting text
 * was blank too and the random button is shown) or the starting text
 * again, is redrawn, and onChange is called. Otherwise the text is
 * accepted: copied to `result`, `confirmed` set and the keyboard locked;
 * in KEYBOARD_LAYOUT_FULL leading blank cells are removed (unless all are
 * blank) and trailing ones cleared; then onConfirm is called. Plays
 * KEYBOARD_SOUND_OK either way. */
extern "C" void PressKeyboardOk(Keyboard *keyboard, u8 *source) {
  if (source != 0)
    source = __dynamic_cast(source, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  SetSpriteAnimationIndex(((MenuSprite *)source)->image, (s16)(keyboard->okAnimation + 1));

  for (int i = 0; i < keyboard->length; i++) {
    if (keyboard->text[i][0] == 0) {
      keyboard->text[i][0] = ' ';
      keyboard->text[i][1] = 0;
      keyboard->text[i][2] = 0;
    }
  }

  if (keyboard->allowBlank == 0 && IsKeyboardTextBlank(keyboard)) {
    if (IsKeyboardOriginalBlank(keyboard) &&
        MENU_CONTROL_BITS(&keyboard->randomButton)->visible && keyboard->randomText != 0) {
      keyboard->randomText(keyboard->text[0]);
    } else {
      for (int i = 0; i < KEYBOARD_CELLS; i++)
        for (int j = 0; j < KEYBOARD_CELL_BYTES; j++)
          keyboard->text[i][j] = keyboard->original[i][j];
    }
    DrawKeyboardText(keyboard, gFont);
    PlaySoundEffect(keyboard->sound, KEYBOARD_SOUND_OK);
    if (KEYBOARD_RECEIVER(keyboard) != 0 && KEYBOARD_CALLBACK(keyboard->onChange) != 0)
      (KEYBOARD_RECEIVER(keyboard)->*KEYBOARD_CALLBACK(keyboard->onChange))(keyboard);
    return;
  }

  for (int i = 0; i < KEYBOARD_CELLS; i++)
    for (int j = 0; j < KEYBOARD_CELL_BYTES; j++)
      keyboard->result[i][j] = keyboard->text[i][j];
  keyboard->confirmed = 1;
  keyboard->list.flags |= SCENE_CONTROL_LOCKED;
  PlaySoundEffect(keyboard->sound, KEYBOARD_SOUND_OK);

  int first;
  for (first = 0; first < keyboard->length; first++) {
    if (!IsBlankChar(keyboard, keyboard->result[first]))
      break;
  }
  if (keyboard->layout == KEYBOARD_LAYOUT_FULL && first != keyboard->length) {
    if (first != 0) {
      for (int i = 0; i < keyboard->length - first; i++)
        for (int j = 0; j < KEYBOARD_CELL_BYTES; j++)
          keyboard->result[i][j] = keyboard->result[i + first][j];
      for (int i = keyboard->length - first; i < keyboard->length; i++)
        for (int j = 0; j < KEYBOARD_CELL_BYTES; j++)
          keyboard->result[i][j] = 0;
    }
    for (int i = keyboard->length - 1; i >= 0; i--) {
      if (!IsBlankChar(keyboard, keyboard->result[i]))
        break;
      for (int j = 0; j < KEYBOARD_CELL_BYTES; j++)
        keyboard->result[i][j] = 0;
    }
  }
  if (KEYBOARD_RECEIVER(keyboard) != 0 && KEYBOARD_CALLBACK(keyboard->onConfirm) != 0)
    (KEYBOARD_RECEIVER(keyboard)->*KEYBOARD_CALLBACK(keyboard->onConfirm))(keyboard);
}
