/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressKeyboardCancel main_0203c024_usa_callback_state
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
/* RTTI of CSprite and of the control class the handlers get. */
extern "C" u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
extern "C" u8 *__dynamic_cast(void *, void *, void *, int);
extern "C" void SetSpriteAnimationIndex(void *, short), PlaySoundEffect(void *, int);

/* The cancel button's press handler: shows the button pressed, sets
 * `cancelled`, locks the keyboard, calls onCancel and plays
 * KEYBOARD_SOUND_CANCEL. */
extern "C" void PressKeyboardCancel(Keyboard *keyboard, u8 *source) {
  if (source)
    source = __dynamic_cast(source, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  SetSpriteAnimationIndex(((MenuSprite *)source)->image,
                          (short)(keyboard->cancelAnimation + 1));
  keyboard->cancelled = 1;
  keyboard->list.flags |= SCENE_CONTROL_LOCKED;
  {
    Receiver *receiver = (Receiver *)keyboard->list.receiver;
    if (receiver && (*(Callback *)&keyboard->onCancel))
      (receiver->*(*(Callback *)&keyboard->onCancel))(keyboard);
  }
  PlaySoundEffect(keyboard->sound, KEYBOARD_SOUND_CANCEL);
}
