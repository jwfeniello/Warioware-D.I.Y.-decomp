/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpDelivery ov005_021fb0bc_usa_boundedarrays_v0
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define SetSpriteAnimationIndex target_0200aa2c
#define IsDeliveryLeftward target_021fb094
#define IsScreenShown target_0220286c
#define PlaySoundEffect target_02005ba4
#define UpdateSpriteImageMatrix target_0200a90c
#define SetTopScreen target_021fa5b0
#define StartCenterFadeIn target_02202800
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef short s16;
typedef signed char s8;
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps2[];
extern CenterDelivery gCenterDeliveries[];
s32 IsDeliveryLeftward(CenterScene *);    /* right to left */
s32 IsScreenShown(CenterScene *);        /* the screen is shown */
void PlaySoundEffect(void *, s32);
void UpdateSpriteImageMatrix(void *);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);
void SetTopScreen(CenterScene *, s32);
void StartCenterFadeIn(CenterScene *, s32, s32);

/* Fields of MenuSprite.image: byte 0x17 bit 0 mirrored, words 0xC and 0x10 the
 * horizontal and vertical scale (20.12). */
#define IMAGE_MIRROR 0x17
#define IMAGE_SCALE_X(sprite) (*(s32 *)&(sprite)->image[0xC])
#define IMAGE_SCALE_Y(sprite) (*(s32 *)&(sprite)->image[0x10])

/* scene->deliveryReturns, as the original reads it. */
#define DELIVERY_RETURNS(scene) (*((u8 *)(scene) + 0x261D))

/* Places the picture of the delivery chosen (gCenterDeliveries): the screen,
 * the carrier at the left edge, mirrored as needed, the pile of boxes and the
 * sound; the top list's step walks the carrier. Run behind a dark screen
 * (SetUpDeliveryStep), it also hides the Center's own sprites but the signal,
 * remembers which were shown, and fades in; run while the screen is shown, it
 * only changes the route. */
void SetUpDelivery(CenterScene *scene) {
    s32 rightStepAdjust;
    s32 rightStepFunction;
    s32 leftStepAdjust;
    s32 leftStepFunction;
    s32 stepAdjust;
    s32 stepFunction;
    s16 loadedAnimation;
    s16 sound;
    s16 boxesX;
    s16 animation;
    s32 adjust;
    MenuSprite *sprite;
    s32 scale;
    s32 mirrored;
    s32 loaded;
    s32 i;
    s32 fromDark;
    s8 wasShown;
    u8 returns;
    MenuSprite *carrier;
    MenuSprite *boxes;
    CenterDelivery *delivery;

    delivery = &gCenterDeliveries[scene->deliveryRoute];
    if (IsScreenShown(scene) == 0) {
        fromDark = 1;
    } else {
        fromDark = 0;
    }
    if (IsDeliveryLeftward(scene) != 0) {
        adjust = CENTER_STEPS2(617) /* StepDeliveryLeft */.adjust - SCENE_CALLBACK_ADJUST;
        leftStepFunction = CENTER_STEPS2(617).function;
        leftStepAdjust = adjust;
        stepFunction = CENTER_STEPS2(617).function;
        stepAdjust = adjust;
    } else {
        s32 adjustRight = CENTER_STEPS2(613) /* StepDeliveryRight */.adjust - SCENE_CALLBACK_ADJUST;
        rightStepFunction = CENTER_STEPS2(613).function;
        rightStepAdjust = adjustRight;
        stepFunction = CENTER_STEPS2(613).function;
        stepAdjust = adjustRight;
    }
    scene->control28480.step.function = stepFunction;
    scene->control28480.step.adjust = stepAdjust;
    if (fromDark != 0) {
        SetTopScreen(scene, (s32) delivery->topScreen);
        SetControlVisibility(&scene->packageCase, 0);
        i = 0;
        do {
            sprite = &scene->topSprites[i];
            if (((u32) (sprite->flags << 0x1C) >> 0x1F) != 0) {
                wasShown = 1;
            } else {
                wasShown = 0;
            }
            scene->topSpriteShown[i] = wasShown;
            SetControlVisibility((void *) sprite, 0);
            i += 1;
        } while (i < 7);
        SetControlVisibility(&scene->topSprites[CENTER_TOP_SIGNAL], 1);
    }
    carrier = &scene->topSprites[CENTER_TOP_CARRIER];
    animation = delivery->animation;
    if ((DELIVERY_RETURNS(scene) != 0) && (scene->deliveryLoaded != 0)) {
        loaded = 1;
    } else {
        loaded = 0;
    }
    loadedAnimation = delivery->loadedAnimation;
    if ((animation == loadedAnimation) || ((s32) loadedAnimation < 0)) {
        loaded = 0;
    }
    if ((loaded != 0) && ((s32) loadedAnimation >= 0)) {
        animation = loadedAnimation;
    }
    SetControlVisibility(carrier, 1);
    SetSpriteAnimationIndex(carrier->image, animation);
    carrier->x = -0x32;
    carrier->y = (s16) delivery->y;
    if ((DELIVERY_RETURNS(scene) != 0) && (loaded == 0)) {
        mirrored = 1;
    } else {
        mirrored = 0;
    }
    if (delivery->mirrored != 0) {
        if (mirrored == 0) {
            mirrored = 1;
        } else {
            mirrored = 0;
        }
    }
    carrier->image[IMAGE_MIRROR] = (u8) ((carrier->image[IMAGE_MIRROR] & ~1) | (mirrored & 1));
    scale = 0x1000;
    if (mirrored != 0) {
        scale = -0x1000;
    }
    IMAGE_SCALE_X(carrier) = scale;
    IMAGE_SCALE_Y(carrier) = 0x1000;
    UpdateSpriteImageMatrix(carrier->image);
    scene->carrierX = -0x1E * CENTER_DELIVERY_PIXEL;
    returns = DELIVERY_RETURNS(scene);
    if ((returns == 0) && ((s32) delivery->boxesAnimation >= 0)) {
        boxes = &scene->topSprites[CENTER_TOP_BOXES];
        boxesX = 0x128;
        if (delivery->incoming != 0) {
            boxesX = -0x29;
        }
        SetControlVisibility(boxes, 1);
        SetSpriteAnimationIndex(boxes->image, delivery->boxesAnimation);
        boxes->x = boxesX;
    } else if ((returns != 0) && ((s32) delivery->boxesAnimation >= 0)) {
        SetControlVisibility(&scene->topSprites[CENTER_TOP_BOXES], 1);
    }
    if (fromDark != 0) {
        StartCenterFadeIn(scene, gNoCallback.function, gNoCallback.adjust);
    }
    sound = delivery->sound;
    if ((s32) sound >= 0) {
        PlaySoundEffect(scene->soundB, (s32) sound);
    }
}
