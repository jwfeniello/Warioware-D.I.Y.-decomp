/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveShelfSprite9534ToTouch main_02040520_usa_narrow_args
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

/* gTouchInput; GetTouchPosition returns the current touch x and y. */
struct TouchInput { u8 padding_0[2068]; unsigned field_814; };
extern "C" TouchInput gTouchInput;
extern "C" u16 *GetTouchPosition(TouchInput *);

/* The sprite class's virtual methods up to slot 10, which moves the
 * sprite to (x, y), probably. */
class SpriteMethods {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void MoveTo(s16 x, s16 y);
};

/* While extraSlotEnabled, moves sprite9534 with the touch: passes the touch
 * position minus the sprite's screen position to its virtual slot 10. */
extern "C" void MoveShelfSprite9534ToTouch(Shelf *shelf) {
    s16 x;
    s16 screenY;

    if (shelf->extraSlotEnabled == 0) {
        return;
    }
    x = shelf->sprite9534.screenX;
    x = *GetTouchPosition(&gTouchInput) - x;
    screenY = shelf->sprite9534.screenY;
    u16 *touch = GetTouchPosition(&gTouchInput);
    int y = touch[1];
    y -= screenY;
    ((SpriteMethods *)&shelf->sprite9534)->MoveTo(x, (s16)y);
}
