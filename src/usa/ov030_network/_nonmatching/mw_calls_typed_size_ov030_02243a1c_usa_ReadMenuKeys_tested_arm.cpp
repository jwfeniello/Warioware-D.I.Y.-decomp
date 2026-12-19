/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define input_readKey ov030_02243a1c_usa_ReadMenuKeys
#define gDwcUtilInput target_022557ec
#define gDwcUtilKeyRepeats target_022557f4
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Reads the keys of this frame: held, newly pressed, released, and repeated
 * (40 frames after the press, then every 7). */
extern "C" void input_readKey()
{
#define INPUT (*(UtilInput *volatile *)&gDwcUtilInput.input)
    u16 keys = ((REG_KEYINPUT | SHARED_KEYS) ^ UTIL_KEY_MASK) & UTIL_KEY_MASK;
    UtilInput *input = gDwcUtilInput.input;
    input->pressed = (input->held ^ keys) & keys;
    INPUT->released = (input->held ^ keys) & input->held;
    INPUT->held = keys;
    input = INPUT;
    input->repeated = input->pressed;
    u8 *frames = gDwcUtilKeyRepeats;
    for (int i = 0; i < UTIL_KEY_COUNT; i++, frames++) {
        u16 mask = 1 << i;
        if (!(keys & mask))
            *frames = 0;
        else if (++*frames == UTIL_REPEAT_START) {
            UtilInput *repeating = INPUT;
            repeating->repeated |= mask;
        } else if (*frames == UTIL_REPEAT_NEXT) {
            UtilInput *repeating = INPUT;
            repeating->repeated |= mask;
            *frames = UTIL_REPEAT_START;
        }
    }
}
