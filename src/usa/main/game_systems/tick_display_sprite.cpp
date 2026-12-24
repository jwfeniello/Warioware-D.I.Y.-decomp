#include "wwdiy/microgame_engine.h"
#include "wwdiy/menu_ui.h"

extern "C" {
extern int gDisplayFrameTimes[]; /* 20.12 ticks a frame lasts, by rate */
u8 GetObjectArtFrameCount(u8 *game, int object, int art);
int GetObjectArtRate(u8 *game, int object, int art);
void UpdateDisplaySpriteFrame(DisplaySprite *), SetSpriteAnimationIndex(u8 *image, short);
}

/* Bits of DisplaySprite.flags and flags40, read as bit fields. */
struct SpriteFlagBits {
    u8 bit0 : 1, bit1 : 1, bit2 : 1, visible : 1;
};
struct MotionFlagBits {
    u8 shown : 1;
};
#define SPRITE_FLAGS(sprite) ((SpriteFlagBits *)&(sprite)->flags)
#define MOTION_FLAGS(sprite) ((MotionFlagBits *)&(sprite)->flags40)

/* The two extra widgets of the sprite (a sprite control each). */
#define CORNER_WIDGET(sprite) ((MenuSprite *)(sprite)->cornerWidget)
#define CENTRE_WIDGET(sprite) ((MenuSprite *)(sprite)->centreWidget)
/* The corner widget bobs: down 2 pixels and back in BOB_TICKS ticks. */
#define BOB_TICKS 64
#define BOB_TICKS_PER_PIXEL 16

#pragma always_inline on
static inline void SetPosition(MenuSprite *widget, int x, int y) {
    widget->x = x;
    widget->y = y;
}

/* The tick of a display sprite (virtual slot 4; one sprite per microgame
 * object): advances the art's animation by `delta` (20.12 ticks).
 * - The corner widget (the switch marker) follows the art's top-right
 *   corner, bobbing up and down, and shows animation id + switchOn. It is
 *   drawn in front (OAM priority 0) while that corner is inside the play
 *   area, else behind (2). The centre widget follows the position.
 * - While the animation plays (unknownEC) the frame follows from the time
 *   played: a one-shot stops at the last frame, a loop wraps. The frame
 *   time is that of `rate`, or of the art's own rate for -1.
 * PositionObjectSpriteOverlays (0x02033068) places the widgets in the same
 * way without the bobbing. */
extern "C" void TickDisplaySprite(DisplaySprite *const sprite, int delta) {
    if (!sprite->game || !sprite->shown)
        return;
    sprite->elapsed += delta;
    if (!SPRITE_FLAGS(sprite)->visible)
        return;
    if (!MOTION_FLAGS(sprite)->shown)
        return;
    MenuSprite *corner = CORNER_WIDGET(sprite);
    if (corner) {
        int half = ((sprite->size + 1) * 16) / 2;
        int offset;
        int bob = (corner->timer / 4096) & (BOB_TICKS - 1);
        if (bob >= BOB_TICKS / 2)
            offset = -(bob - BOB_TICKS / 2) / BOB_TICKS_PER_PIXEL;
        else
            offset = bob / BOB_TICKS_PER_PIXEL;
        SetPosition(corner, sprite->x + half, offset + (sprite->y - half));
        corner = CORNER_WIDGET(sprite);
        SetSpriteAnimationIndex(corner->image, corner->id + sprite->switchOn);
        if (sprite->x + half >= DISPLAY_SCREEN_OFFSET &&
            sprite->x + half <= DISPLAY_SCREEN_OFFSET + MICROGAME_PLAY_WIDTH &&
            sprite->y - half >= DISPLAY_SCREEN_OFFSET &&
            sprite->y - half <= DISPLAY_SCREEN_OFFSET + MICROGAME_PLAY_HEIGHT)
            CORNER_WIDGET(sprite)->attributes &= ~SCENE_SPRITE_PRIORITY_MASK;
        else
            CORNER_WIDGET(sprite)->attributes =
                (CORNER_WIDGET(sprite)->attributes & ~SCENE_SPRITE_PRIORITY_MASK) |
                2 << SCENE_SPRITE_PRIORITY_SHIFT;
    }
    MenuSprite *centre = CENTRE_WIDGET(sprite);
    if (centre) {
        short y = sprite->y, x = sprite->x;
        centre->x = x;
        centre->y = y;
    }
    if (!sprite->unknownEC)
        return;
    switch (sprite->unknownF0) {
    case PLAYBACK_HOLD:
        break;
    case PLAYBACK_ONCE: {
        u8 frames = GetObjectArtFrameCount(sprite->game, sprite->object, sprite->art);
        int rate = GetObjectArtRate(sprite->game, sprite->object, sprite->art);
        if (sprite->rate != ANIMATION_RATE_DEFAULT)
            rate = sprite->rate;
        int frameTime = gDisplayFrameTimes[rate];
        if (sprite->elapsed >= frameTime * frames)
            sprite->frame = frames - 1;
        else
            sprite->frame = sprite->elapsed / frameTime;
        break;
    }
    case PLAYBACK_LOOP: {
        unsigned frames = GetObjectArtFrameCount(sprite->game, sprite->object, sprite->art);
        int rate = GetObjectArtRate(sprite->game, sprite->object, sprite->art);
        if (sprite->rate != ANIMATION_RATE_DEFAULT)
            rate = sprite->rate;
        unsigned frameTime = gDisplayFrameTimes[rate];
        sprite->frame = (unsigned)sprite->elapsed / frameTime % frames;
        break;
    }
    }
    UpdateDisplaySpriteFrame(sprite);
}
