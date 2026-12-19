/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateKeyInput main_02004e3c_usa_m2c_sweep_sp2p4_natural_s
#define ConstructTouchInput main_02004f60_usa_m2c_sweep_sp2p4_byte_s
#define CopyTouchSample target_02004fdc
#define gEmptyTouchSample target_020b7500
/* NAMES END */
#include "wwdiy/key_input.h"
#include "wwdiy/system.h"

void CopyTouchSample();

extern TouchSample gEmptyTouchSample;    /* the sample of an untouched screen, {0, 0, pen up} */

/* Reads the buttons for the new frame: which are held, which went down or
 * up, and which repeat. A held button repeats `repeatDelay` frames after the
 * press, then every `repeatInterval` frames. */
void UpdateKeyInput(KeyInput *input) {
    int repeatTimer;
    int framesLeft;
    int bit;
    int button;
    unsigned short keys;
    KeyInput *byButton;
    KeyInput *counter;

    keys = ((REG_KEYINPUT | SHARED_KEYS) ^ KEY_MASK) & KEY_MASK;
    input->pressed = (input->held ^ keys) & keys;
    input->released = ~keys & (input->held ^ keys);
    input->held = keys;
    button = 0;
    input->repeated = 0;
    bit = 1;
    do {
        /* The per-button words are reached through input + button * 4; plain
         * indexing compiles differently. */
        if ((input->pressed & bit) || !(input->held & bit)) {
            byButton = (KeyInput *)((unsigned char *)input + button * 4);
            byButton->repeatTimers[0] = 0;
            byButton->repeatCounts[0] = 0;
        }
        counter = (KeyInput *)((unsigned char *)input + button * 4);
        repeatTimer = counter->repeatTimers[0];
        if (repeatTimer != 0) {
            framesLeft = repeatTimer - 1;
            counter->repeatTimers[0] = framesLeft;
            if (framesLeft == 0) {
                counter->repeatTimers[0] = input->repeatInterval;
                counter->repeatCounts[0] = counter->repeatCounts[0] + 1;
                input->repeated = input->repeated | bit;
            }
        } else if (input->held & bit) {
            counter->repeatTimers[0] = input->repeatDelay;
            input->repeated = input->repeated | bit;
        }
        button += 1;
        bit *= 2;
    } while (button < KEY_INPUT_BUTTONS);
}

/* The constructor of the touch history (gTouchInput): no sample yet, every
 * entry untouched and no playback. */
TouchInput *ConstructTouchInput(TouchInput *input) {
    int i;

    input->newest = -1;
    CopyTouchSample(input->pad808, &gEmptyTouchSample);
    i = 0;
    do {
        CopyTouchSample(&input->history[i], &gEmptyTouchSample);
        i += 1;
    } while (i < TOUCH_HISTORY);
    input->pad808[8] = 0;
    input->pad808[9] = 0;
    input->pad808[10] = 0;
    input->pad808[11] = 0;
    input->playing = 0;
    input->untouchedFrames = 0;
    input->playback = 0;
    input->playbackPosition = 0;
    input->playbackLength = 0;
    input->samplesPerFrame = 0;
    return input;
}
