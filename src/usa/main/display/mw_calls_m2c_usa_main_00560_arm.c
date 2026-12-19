/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSprite main_02012898_usa_m2c
#define ClampInt_0201217c main_0201217c_usa_m2c
#define DestructDisplayButton main_020129c0_usa_m2c
#define DestructSpriteEx2 main_02012968_usa_m2c
#define CopyCanvasLayerBuffer main_02012c1c_usa_m2c
#define Get8bppTiledPixelAddress main_02012d9c_usa_m2c
#define FreeHeapLocked target_0200274c
#define DestructSoundPlayer target_02005b70
#define DestructSpriteImage target_02009ec8
#define DestructMotion target_0200cd04
#define CopyClampedBufferRange target_01ff8488
#define InitCanvasSurface target_01ff82f0
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/canvas.h"

void InitCanvasSurface();
void CopyClampedBufferRange();             /* (surface, offset, pixels, 0, size) */
void FreeHeapLocked();
void DestructSoundPlayer();
void DestructSpriteImage();                 /* the sprite image's destructor, empty */
void DestructMotion();                  /* the motion's destructor */

/* CSprite's destructor. CDisplayButton and CSpriteEx2 have a copy each, below,
 * since their own members need no destroying. */
DisplaySpriteControl *DestructSprite(DisplaySpriteControl *sprite) {
    DestructSpriteImage(sprite->image);
    DestructSoundPlayer(sprite->object.sound);
    DestructMotion(sprite->object.motion);
    return sprite;
}

/* Keeps `*value` between `min` and `max`; UpdateDisplayFade limits the
 * brightness with it. */
void ClampInt_0201217c(int *value, int min, int max) {
    if (*value < min) {
        *value = min;
    }
    if (*value > max) {
        *value = max;
    }
}

/* CDisplayButton's destructor. */
DisplaySpriteControl *DestructDisplayButton(DisplaySpriteControl *button) {
    DestructSpriteImage(button->image);
    DestructSoundPlayer(button->object.sound);
    DestructMotion(button->object.motion);
    return button;
}

/* CSpriteEx2's destructor. */
DisplaySpriteControl *DestructSpriteEx2(DisplaySpriteControl *sprite) {
    DestructSpriteImage(sprite->image);
    DestructSoundPlayer(sprite->object.sound);
    DestructMotion(sprite->object.motion);
    return sprite;
}

/* Makes a drawing canvas a copy of another: the clip rectangle, the pixels
 * and the brush. The pixels are allocated again only when the size or the
 * format differs. A shape or effect in progress is not copied, and the
 * effect's buffers of `dest` are freed. */
CanvasBitmap *CopyCanvasLayerBuffer(CanvasBitmap *dest, CanvasBitmap *source) {
    if ((source->surface.size == dest->surface.size) && (source->surface.format == dest->surface.format)) {
        dest->surface.clipLeft = source->surface.clipLeft;
        dest->surface.clipTop = source->surface.clipTop;
        dest->surface.clipRight = source->surface.clipRight;
        dest->surface.clipBottom = source->surface.clipBottom;
        CopyClampedBufferRange(dest, 0, source->surface.pixels, 0, source->surface.size);
    } else {
        dest->surface.format = source->surface.format;
        InitCanvasSurface(dest, source->surface.widthTiles, source->surface.heightTiles);
        dest->surface.clipLeft = source->surface.clipLeft;
        dest->surface.clipTop = source->surface.clipTop;
        dest->surface.clipRight = source->surface.clipRight;
        dest->surface.clipBottom = source->surface.clipBottom;
        CopyClampedBufferRange(dest, 0, source->surface.pixels, 0, source->surface.size);
    }
    dest->brush = source->brush;
    /* FreeHeapLocked takes each buffer in the register it is already in. */
    if (dest->buffers[0] != 0) {
        FreeHeapLocked();
        dest->buffers[0] = 0;
    }
    if (dest->buffers[1] != 0) {
        FreeHeapLocked();
        dest->buffers[1] = 0;
    }
    if (dest->buffers[2] != 0) {
        FreeHeapLocked();
        dest->buffers[2] = 0;
    }
    if (dest->buffers[3] != 0) {
        FreeHeapLocked();
        dest->buffers[3] = 0;
    }
    return dest;
}

/* The address of pixel (x, y) in 8-bit tile data, `widthTiles` tiles wide:
 * tile row, tile column and column in the tile, row in the tile. */
int Get8bppTiledPixelAddress(int pixels, int x, int y, int widthTiles) {
    return pixels + ((((y >> 3) << 6) * widthTiles) + ((x & 7) + ((x >> 3) << 6)) + ((unsigned int)(y << 29) >> 26));
}
