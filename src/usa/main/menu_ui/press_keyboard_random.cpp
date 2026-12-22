#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
typedef void (*RandomTextFunction)(void *);
/* RTTI of CSprite and of the control class the handlers get. */
extern "C" u8 gTypeInfoCSprite[], gFont[];
extern "C" void DrawKeyboardText(void *, void *);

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
