/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareConfettiFall main_0203359c_usa_AnimateSceneChildSprites
#define PushMotionKeyframe target_0200d78c
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define gRandom target_01ffe200
#define StopMicrogameDisplayEffects target_0203378c
#define SetControlVisibility target_0200ea20
#define UpdateSpriteIfActive target_02009ecc
#define ClearMotion target_0200d814
#define CountMicrogameObjectOams target_020345d4
#define NextMicrogameRandomValue target_01ff8024
#define GetDisplayChild target_0201168c
#define DynamicCast target_020b6384
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

extern "C" {
/* RTTI of the list's element type and of the particles (CSprite). */
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
extern RandomState gRandom;
void StopMicrogameDisplayEffects(MicrogameDisplay *), SetControlVisibility(void *, int visible),
    UpdateSpriteIfActive(u8 *image, int ticks), ClearMotion(u8 *motion),
    PushMotionKeyframe(u8 *motion, int time, int animation, int x, int y, int curve, int flags);
int CountMicrogameObjectOams(MicrogameDisplay *);
unsigned NextMicrogameRandomValue(RandomState *);
DisplayObject *GetDisplayChild(DisplayContainer *, int);
DisplaySpriteControl *DynamicCast(DisplayObject *, void *from, void *to, int);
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
    StopMicrogameDisplayEffects(display);
    if (!PARTICLES(display))
        return;
    int i = 0;
    int budget = DISPLAY_OAM_BUDGET - CountMicrogameObjectOams(display);
    startTime = 1;
    short startY = display->flipY == 0 ? 0 : SCREEN_BOTTOM;
    short endY = SCREEN_BOTTOM - startY;
    int count = *(int *)&PARTICLES(display)->children.size;
    if (count > budget)
        count = budget;
    u16 delay = FALL_TICKS / count;
    if (delay <= MIN_START_DELAY)
        delay = MIN_START_DELAY;
    for (i = 0; i < count; i++) {
        DisplayObject *child = GetDisplayChild(PARTICLES(display), i);
        DisplaySpriteControl *particle = (DisplaySpriteControl *)child;
        if (child)
            particle = DynamicCast(child, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
        if (particle) {
            unsigned random = NextMicrogameRandomValue(&gRandom);
            SetControlVisibility(particle, 1);
            particle->object.x = random & 255;
            particle->object.y = 0;
            UpdateSpriteIfActive(particle->image, ((random >> 16) & 31) << MICROGAME_FIXED_SHIFT);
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
