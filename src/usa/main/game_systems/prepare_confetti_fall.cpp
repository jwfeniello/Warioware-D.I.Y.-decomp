#include "wwdiy/microgame_engine.h"
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

extern "C" {
/* RTTI of the list's element type and of the particles (CSprite). */
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
extern RandomState gRandom;
void StopMicrogameDisplayEffects(MicrogameDisplay *), SetControlVisibility(void *, int visible),
    TickSpriteImage(u8 *image, int ticks), ClearMotion(u8 *motion),
    PushMotionKeyframe(u8 *motion, u16 time, short animation, short x, short y, u8 curve, u8 flags);
int CountMicrogameObjectOams(MicrogameDisplay *);
unsigned NextMicrogameRandomValue(RandomState *);
DisplayObject *GetDisplayChild(DisplayContainer *, int);
DisplaySpriteControl *__dynamic_cast(DisplayObject *, void *from, void *to, int);
}

#define PARTICLES(display) ((DisplayContainer *)(display)->particles)
#define SCREEN_BOTTOM 192
#define FALL_TICKS 120     /* a particle falls for two seconds at tempo 120 */
#define MIN_START_DELAY 2  /* ticks between two particles, at least */
/* DisplayObject.flags as a byte: single bits are written with masks here. */
#define FLAGS_BYTE(object) (*(u8 *)&(object).flags)

/* Prepares the confetti of the stage effect (EFFECT_CONFETTI;
 * StartMicrogameSceneEffect lets it fall): stops the running effects and
 * gives each particle a random place along the top of the screen, a random
 * animation phase, a random drift of up to 128 pixels to either side and a
 * looping two-second fall, the particles starting one after another. With
 * the game flipped vertically they rise instead. Only as many particles
 * are used as the objects leave OAM entries for. */
extern "C" void PrepareConfettiFall(MicrogameDisplay *display) {
    u16 startTime;
    short startY;
    int count;
    long i;
    StopMicrogameDisplayEffects(display);
    if (!PARTICLES(display))
        return;
    int budget = DISPLAY_OAM_BUDGET - CountMicrogameObjectOams(display);
    startTime = 1;
    startY = display->flipY == 0 ? 0 : SCREEN_BOTTOM;
    short endY = SCREEN_BOTTOM - startY;
    count = *(int *)&PARTICLES(display)->children.size;
    if (count > budget)
        count = budget;
    u16 delay = FALL_TICKS / count;
    if (delay <= MIN_START_DELAY)
        delay = MIN_START_DELAY;
    for (i = 0; i < count; i++) {
        DisplayObject *child = GetDisplayChild(PARTICLES(display), i);
        DisplaySpriteControl *particle = (DisplaySpriteControl *)child;
        if (child)
            particle = __dynamic_cast(child, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
        if (particle) {
            unsigned random = NextMicrogameRandomValue(&gRandom);
            SetControlVisibility(particle, 1);
            particle->object.x = random & 255;
            particle->object.y = 0;
            TickSpriteImage(particle->image, ((random >> 16) & 31) << MICROGAME_FIXED_SHIFT);
            ClearMotion(particle->object.motion);
            PushMotionKeyframe(particle->object.motion, 0, -1, 0, startY, MOTION_CURVE_LINEAR, 0);
            PushMotionKeyframe(particle->object.motion, startTime, -1, 0, startY,
                               MOTION_CURVE_LINEAR, MOTION_KEY_SHOWN);
            PushMotionKeyframe(particle->object.motion, (u16)(startTime + FALL_TICKS), -1,
                               (short)(((random >> 8) & 255) - 128), endY, MOTION_CURVE_LINEAR,
                               MOTION_KEY_SHOWN);
            *(u8 *)&WIDGET_MOTION(&particle->object)->control |= MOTION_LOOP;
            FLAGS_BYTE(particle->object) |= DISPLAY_LOCKED;
            FLAGS_BYTE(particle->object) &= ~DISPLAY_RUNNING;
        }
        startTime += delay;
    }
}
