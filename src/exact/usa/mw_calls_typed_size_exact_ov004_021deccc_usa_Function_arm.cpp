/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSwingSprite ov004_021deccc_usa_Function
#define _s32_div_f target_020b3f68
#define FX_SinCosTable_ target_020ba9c0
#define SetWidgetSpritePriority target_0200a90c
#define AdvanceComponentTimeIfActive target_0200df2c
/* NAMES END */
typedef unsigned short u16;
typedef short s16;
typedef int s32;
#include "wwdiy/company.h"

extern "C" s16 FX_SinCosTable_[];
extern "C" s32 _s32_div_f(s32 a, s32 b);
extern "C" void SetWidgetSpritePriority(void *p);
extern "C" void AdvanceComponentTimeIfActive(void *p, s32 arg);

/* The swing's rotation, a halfword of the sprite image. */
#define ROTATION(sprite) (*(u16 *)((unsigned char *)(sprite) + COMPANY_SWING_ROTATION))

/* Update of a CompanySwingSprite: while swingTime is positive, sets the
 * rotation to the sine of the elapsed value (swingLength - swingTime)
 * divided by a factor that grows with it, and counts swingTime down by
 * swingDecay over that factor; at 0 the rotation is reset. Then the
 * sprite's own update (priority, animation time). */
extern "C" void UpdateSwingSprite(CompanySwingSprite *sprite, s32 frameTime)
{
    s32 cur = sprite->swingTime;
    if (cur > 0) {
        s32 d = sprite->swingLength - cur;
        s32 s = FX_SinCosTable_[((u16)d >> 4) * 2];
        u16 q = (u16)(_s32_div_f(d, 0xffff) + 1);
        u16 v;
        if (s < 0) {
            v = _s32_div_f(s, q) + 0xffff;
        } else {
            v = _s32_div_f(s, q);
        }
        ROTATION(sprite) = (u16)v;
        s32 t = sprite->swingTime - _s32_div_f(sprite->swingDecay, q + 1);
        sprite->swingTime = t;
        if (t <= 0) {
            ROTATION(sprite) = 0;
            sprite->swingTime = 0;
        }
    }
    SetWidgetSpritePriority(sprite->sprite.image);
    AdvanceComponentTimeIfActive(sprite, frameTime);
}
