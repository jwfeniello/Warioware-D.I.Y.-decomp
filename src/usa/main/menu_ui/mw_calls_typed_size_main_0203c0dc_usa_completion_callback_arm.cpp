/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressKeyboardRandom main_0203c0dc_usa_completion_callback
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define gFont target_021a0a38
#define __dynamic_cast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawKeyboardText target_0203c5c4
#define UpdateKeyboardOkButton target_0203c970
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
typedef void (*RandomTextFunction)(void *);
/* RTTI of CSprite and of the control class the handlers get. */
extern "C" u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[], gFont[];
extern "C" u8 *__dynamic_cast(void *, void *, void *, int);
extern "C" void SetSpriteAnimationIndex(void *, short), DrawKeyboardText(void *, void *),
    UpdateKeyboardOkButton(void *), PlaySoundEffect(void *, int);

/* The random button's press handler: shows the button pressed; if the
 * keyboard has a randomText function, fills the text from it, redraws the
 * text and updates OK. Plays KEYBOARD_SOUND_OK and calls onChange. */
extern "C" void PressKeyboardRandom(Keyboard *keyboard, u8 *source) {
  if (source)
    source = __dynamic_cast(source, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  SetSpriteAnimationIndex(((MenuSprite *)source)->image, KEYBOARD_ANIM_RANDOM + 1);
  RandomTextFunction randomText = (RandomTextFunction)keyboard->randomText;
  if (randomText) {
    randomText(keyboard->text);
    DrawKeyboardText(keyboard, gFont);
    UpdateKeyboardOkButton(keyboard);
  }
  PlaySoundEffect(keyboard->sound, KEYBOARD_SOUND_OK);
  Receiver *receiver = (Receiver *)keyboard->list.receiver;
  if (receiver && (*(Callback *)&keyboard->onChange))
    (receiver->*(*(Callback *)&keyboard->onChange))(keyboard);
}
