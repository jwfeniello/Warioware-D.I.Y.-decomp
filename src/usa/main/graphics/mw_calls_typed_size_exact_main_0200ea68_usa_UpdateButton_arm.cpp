/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateButton main_0200ea68_usa_UpdateButton
#define GetTouchXOnDisplayObject target_0200e268
#define GetTouchYOnDisplayObject target_0200e290
/* NAMES END */
#include "wwdiy/display.h"
typedef unsigned char u8;
typedef signed short s16;

class Listener {
public:
    virtual void Dummy();
};

typedef void (Listener::*Handler)(DisplayObject *);

extern "C" {
s16 GetTouchXOnDisplayObject(DisplayObject *object);
s16 GetTouchYOnDisplayObject(DisplayObject *object);
}

/* Calls callback `slot` on the receiver, with the object. */
#define CALL(slot) ((((Listener *)o->receiver)->*(*(Handler *)&o->slot))(o))
#define IS_SET(slot) (*(Handler *)&o->slot != 0)

/* The touch state machine of a display object, for one touch sample.
 * `down`: the pen is down; `inside`: it is on the object (and not blocked);
 * `pressed` / `released`: it went down / up in this sample; `moved`: it
 * moved; `handled`: an object above already took the touch. Callbacks:
 *   press (0x6C)       the pen goes down on the object; the touch then
 *                      counts as handled unless flags.passTouch is set
 *   callback9C (0x9C)  repeats while it stays down on it: repeatDelay
 *                      frames after the press, then every repeatInterval
 *   callback84 (0x84)  the pen slides onto the object
 *   leave (0x7C)       the pen slides off it
 *   hold8C (0x8C)      the pen moves while on it (or just left it)
 *   hold94 (0x94)      the pen moves elsewhere
 *   callback64 (0x64)  the pen goes up on it after a press on it (a tap)
 *   release (0x74)     the pen goes up anywhere
 * When the pen goes down it keeps the screen position and the touch
 * position in pressScreenX..pressTouchY. Returns whether the touch is
 * handled. An object without flags21.bit1 does nothing for a touch already
 * handled (flags21.touchPending stays set). */
extern "C" int UpdateButton(DisplayObject *o, int down, u8 inside, int pressed,
                            u8 released, u8 moved, int handled)
{
    o->flags21.touchPending = 1;
    if (handled != 0 && o->flags21.bit1 == 0)
        return 1;
    o->flags21.touchPending = 0;

    if (down != 0) {
        if (inside != 0 && pressed == 0 && o->flags21.inside == 0 && o->flags21.touching && IS_SET(callback84))
            CALL(callback84);

        if (o->flags21.touching) {
            if (moved != 0) {
                if (o->flags21.inside != 0 || inside != 0) {
                    if (IS_SET(hold8C))
                        CALL(hold8C);
                } else {
                    if (IS_SET(hold94))
                        CALL(hold94);
                }
            }
        } else {
            o->pressScreenX = o->screenX;
            o->pressScreenY = o->screenY;
            o->pressTouchX = GetTouchXOnDisplayObject(o);
            o->pressTouchY = GetTouchYOnDisplayObject(o);
        }

        if (inside != 0) {
            if (pressed != 0) {
                o->flags21.held = 1;
                if (IS_SET(press)) {
                    o->repeatTimer = o->repeatDelay;
                    CALL(press);
                    handled = (handled | (o->flags.passTouch == 0)) != 0;
                }
            } else if (o->repeatTimer != 0) {
                o->repeatTimer--;
                if (o->repeatTimer == 0) {
                    if (IS_SET(callback9C))
                        CALL(callback9C);
                    o->repeatTimer = o->repeatInterval;
                }
            }
        } else {
            o->repeatTimer = 0;
            if (o->flags21.inside && IS_SET(leave))
                CALL(leave);
        }
        o->flags21.inside = inside;
        o->flags21.touching = 1;
    } else {
        o->repeatTimer = 0;
        if (o->flags21.inside && o->flags21.held && IS_SET(callback64) && released != 0)
            CALL(callback64);
        if (IS_SET(release) && released != 0)
            CALL(release);
        o->flags21.inside = 0;
        o->flags21.held = 0;
        o->flags21.touching = 0;
    }
    return handled;
}
