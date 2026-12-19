/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepDelivery ov005_021fb390_usa_Function
#define ClampS16_021fb690 target_021fb690
#define IsDeliveryPastEnd target_021fafc0
#define RuntimeU32Div target_020b4174
#define SetControlVisibility target_0200ea20
#define StopSoundEffect target_02005bb0
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
typedef int s32;
typedef short s16;

extern "C" CenterDelivery gCenterDeliveries[];
extern "C" s32 IsDeliveryPastEnd(void *p);
extern "C" void ClampS16_021fb690(s16 *v, s32 lo, s32 hi);
extern "C" s32 RuntimeU32Div(s32 a, s32 b);
extern "C" void SetControlVisibility(void *p, s32 a);
extern "C" void StopSoundEffect(void *p, s32 a);

/* Sub BG3's scroll, the street. */
#define STREET_SCROLL_X (*(s32 *)((u8 *)gScreens + 0x1f4))
#define STREET_SCROLL_Y (*(s32 *)((u8 *)gScreens + 0x1f8))
#define PIXELS(n) ((n) * CENTER_DELIVERY_PIXEL)

/* A frame of the delivery on the top screen. The street scrolls half a pixel,
 * and with it the pile of boxes (towards boxesX) when the product comes in or
 * has arrived. The carrier heads for the point deliveryDone / deliveryTotal
 * says (144 pixels for the whole way, then off the screen once
 * deliveryArrived is set) with a smoothed, accelerating step; while nothing
 * moves it still creeps on if deliveryTimed is set or it has only just
 * started. carrierX always counts up; `leftward` mirrors it. */
extern "C" void StepDelivery(CenterScene *scene, s32 leftward)
{
    u8 *delivery = (u8 *)gCenterDeliveries + scene->deliveryRoute * 16;
    s32 scrolls = scene->deliveryFailed == 0;
    s32 target;
    s16 x;
    s32 maxAcceleration, old, wasVisible;
    MenuSprite *carrier;
    if (IsDeliveryPastEnd(scene) != 0)
        scrolls = 0;
    if (scrolls) {
        s32 direction = leftward ? -1 : 1;
        s32 previous = scene->streetScroll;
        s32 scroll = previous + direction * 0x800;
        s32 previousPixel;
        scene->streetScroll = scroll;
        STREET_SCROLL_X = scroll / CENTER_DELIVERY_PIXEL;
        STREET_SCROLL_Y = 0;
        previousPixel = previous / CENTER_DELIVERY_PIXEL;
        if (scene->deliveryArrived != 0 || scene->deliveryReturns != 0) {
            MenuSprite *boxes = &scene->topSprites[CENTER_TOP_BOXES];
            x = boxes->x;
            s32 rest = ((CenterDelivery *)delivery)->boxesX;
            x = x - (scene->streetScroll / CENTER_DELIVERY_PIXEL - previousPixel);
            if (rest < 0x80)
                ClampS16_021fb690(&x, (s16)(rest - 0x46), rest);
            else
                ClampS16_021fb690(&x, rest, (s16)(rest + 0x46));
            boxes->x = x;
        }
    }
    if (scene->deliveryFailed != 0)
        return;
    maxAcceleration = PIXELS(3);
    target = scene->carrierX;
    if (scene->deliveryArrived != 0) {
        target = PIXELS(0x11c);
    } else if (scene->deliveryTotal != 0) {
        s32 creeps = scene->deliveryTimed;
        target = (RuntimeU32Div(scene->deliveryDone * 0x90, scene->deliveryTotal) - 0x10) << 12;
        if (creeps == 0 && scene->carrierX < PIXELS(10))
            creeps = 1;
        if (creeps != 0 && target <= scene->carrierX) {
            target = scene->carrierX + 0x800;
            if (target > PIXELS(0x80))
                target = PIXELS(0x80);
        }
        target = *((target < scene->carrierX) ? &scene->carrierX : &target);
        target = (scene->carrierX + target) / 2;
    }
    if (target <= scene->carrierX) {
        maxAcceleration = 0;
        scene->carrierAcceleration = 0;
    }
    scene->carrierAcceleration = scene->carrierAcceleration + 0x200;
    if (scene->carrierAcceleration < 0)
        scene->carrierAcceleration = 0;
    if (scene->carrierAcceleration > maxAcceleration)
        scene->carrierAcceleration = maxAcceleration;
    old = scene->carrierX;
    scene->carrierX = old + scene->carrierAcceleration;
    if (scene->carrierX > target)
        scene->carrierX = target;
    scene->carrierAcceleration = scene->carrierX - old;
    if (scene->carrierAcceleration < 0)
        scene->carrierAcceleration = 0;
    carrier = &scene->topSprites[CENTER_TOP_CARRIER];
    {
        s32 position = leftward ? PIXELS(0x100) - scene->carrierX : scene->carrierX;
        carrier->x = position / CENTER_DELIVERY_PIXEL;
    }
    wasVisible = MENU_CONTROL_BITS(carrier)->visible ? 1 : 0;
    SetControlVisibility(carrier, scene->carrierX != PIXELS(0x11c));
    if (wasVisible != 0 && MENU_CONTROL_BITS(carrier)->visible == 0)
        StopSoundEffect(scene->soundB, 0xf);
}
