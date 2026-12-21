#include "wwdiy/event_script.h"

void SetControlVisibility(MenuSprite *control, int visible);
unsigned char ReadScriptBoolean(EventProc *proc, unsigned char *value, const EventScriptOperand *operand);
extern EventScriptOperand gScriptOperands[EVENT_SCRIPT_OPERANDS];

/* SCRIPT_OP_SHOW_MASK: shows or hides `control`, for which the interpreter
 * passes the spotlight mask (EventProc.mask); nothing without one. Operand:
 * [visible], on by default. No script in the game uses it. */
int ScriptCmdShowMask(EventProc *proc, MenuSprite *control)
{
  unsigned char show;

  if (control != 0) {
    show = 1;
    ReadScriptBoolean(proc, &show, gScriptOperands);
    SetControlVisibility(control, show);
  }
  return 1;
}

/* Gives an object of the tutorial stage its sprites (null for those it does
 * not have) and gives them its number. */
void SetEventObjectSprites(EventObject *object, char number, MenuSprite *shade, MenuSprite *picture,
                           MenuSprite *effect)
{
  int i;

  object->sprites[EVENT_SPRITE_SHADE] = shade;
  object->sprites[EVENT_SPRITE_PICTURE] = picture;
  object->sprites[EVENT_SPRITE_EFFECT] = effect;
  for (i = 0; i < EVENT_OBJECT_SPRITES; ++i) {
    if (object->sprites[i] != 0)
      object->sprites[i]->id = number;
  }
}
