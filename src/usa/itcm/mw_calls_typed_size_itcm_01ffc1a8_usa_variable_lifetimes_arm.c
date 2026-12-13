/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameObjectAnimations itcm_01ffc1a8_usa_variable_lifetimes
#define GetObjectArtRate target_020310a4
#define GetObjectArtFrameCount target_02031458
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define gAnimationFrameTimes target_020b7d3c
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define AnimationFrameTimes gAnimationFrameTimes  /* 20.12 ticks per frame, by rate */
extern int AnimationFrameTimes[];
/* _u32_div_f (0x020b4174) returns the quotient in r0 and the remainder in
 * r1. Called through this name it is declared as returning both as one
 * 64-bit value, the remainder in the high word. */
extern unsigned long long target_020b4174_pair();
#define REMAINDER(pair) ((unsigned int)((unsigned long long)(pair) >> 32))
int GetObjectArtRate(u8 *game, int object, int art);  /* the art's own rate */
int GetObjectArtFrameCount(u8 *game, int object, int art);  /* the art's frame count */
int _s32_div_f(int, int);
int RuntimeU32Div(int, int);

/* The object at the shifted base (see MICROGAME_SHIFTED_OBJECT). */
#define STATE MICROGAME_SHIFTED_OBJECT(base)

/* Advances the animation of every active object by `elapsed` (20.12 ticks).
 * The frame is the time played divided by the time per frame: a looping
 * animation wraps around, a one-shot one stops on its last frame and, if it
 * has two frames or more, reports the end once (animationEnded for this
 * tick, animationFlag from then on). */
void UpdateMicrogameObjectAnimations(MicrogameRuntime *runtime, int elapsed) {
    int object;
    int frameTime;
    int frame;
    int rate;
    int played;
    int frames;
    u8 *base;
    int rateIndex;
    int playback;

    object = 0;
    do {
        base = MICROGAME_SHIFTED_BASE(runtime, object);
        if ((STATE->active != 0) && (STATE->animationEnded = 0, playback = STATE->playback, (playback != PLAYBACK_STOPPED))) {
            /* Kept as an empty branch: the inverted test compiles differently. */
            if ((playback != PLAYBACK_ONCE) && (playback != PLAYBACK_LOOP)) {

            } else {
                frames = GetObjectArtFrameCount(runtime->game, object, STATE->art);
                rateIndex = GetObjectArtRate(runtime->game, object, STATE->art);
                rate = STATE->rate;
                if (rate != ANIMATION_RATE_DEFAULT) {
                    rateIndex = rate;
                }
                frameTime = AnimationFrameTimes[rateIndex];
                played = STATE->elapsed;
                if (STATE->playback == PLAYBACK_ONCE) {
                    frame = _s32_div_f(played, frameTime);
                    STATE->frame = frame;
                    if (frame >= frames) {
                        if ((frames >= 2) && (STATE->animationFlag == 0)) {
                            STATE->animationFlag = 1U;
                            STATE->animationEnded = 1;
                        }
                        STATE->frame = (int) (frames - 1);
                    }
                } else {
                    STATE->frame = REMAINDER(target_020b4174_pair(RuntimeU32Div(played, frameTime), frames));
                }
                STATE->elapsed = (int) (STATE->elapsed + elapsed);
            }
        }
        object += 1;
    } while (object < MICROGAME_OBJECTS);
}
