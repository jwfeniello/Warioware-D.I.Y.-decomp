/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildObjectSpriteAttributes main_020325f8_usa_Function
#define NNS_G2dEntryOamManExOam target_020892c4
#define SetSpriteAttributes target_02032c98
#define gOamManagers target_021a0ba8
#define GetObjectFrameTile target_020310dc
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;
typedef int s32;
typedef short s16;

extern "C" {
// data_021a0ba8: two OAM managers of 0x30 bytes, [0] the main screen's and
// [1] the sub screen's (NNS_G2dEntryOamManExOam).
extern u8 gOamManagers[];
// BuildObjectSpriteAttributes_bss_021a1b70: `count` (+0xb98) counts the OAM entries added this frame.
struct OamCount { u8 pad[0xb98]; u32 count; };
extern OamCount target_021a1b70;
u32 GetObjectFrameTile(u8 *game, u32 object, u32 art, u32 frame);
void SetSpriteAttributes(void *out, s32 x, s32 y, u32 priority, u32 mode, u32 mosaic, u32 flags, u32 shape,
                         u32 depth, u32 tile, u32 palette, u32 affine);
void NNS_G2dEntryOamManExOam(void *manager, void *oam, u32 order);
}

#define OAM_MANAGER_SIZE 0x30
// Shape and size bits of SetSpriteAttributes (attr0 shape | attr1 size << 16).
#define OBJ_16X16 0x40000000
#define OBJ_32X32 0x80000000
#define OBJ_64X64 0xc0000000
#define OBJ_16X32 0x80008000   // tall
#define OBJ_32X16 0x80004000   // wide
// attr1 flip bits, in the same word.
#define OBJ_FLIP_X 0x10000000
#define OBJ_FLIP_Y 0x20000000

// One OAM entry of the sprite, and its submission to the screen's OAM
// manager in the sprite's draw order.
#define MAKE(buf, x, y, shape, tile) \
    SetSpriteAttributes(buf, x, y, sprite->priority, 0, 0, attr, shape, 0, tile, sprite->palette, 0)
#define SUBMIT(buf) NNS_G2dEntryOamManExOam(managers + manager, buf, sprite->drawOrder)

// The flag bytes at 0x20 (bit 3 visible) and 0x40 as bits.
struct Bits { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 4; };

// Adds the OAM entries of an object's sprite for this frame: nothing when
// it is not shown, not visible, has no game or is off screen. The art is
// centred on (drawX, drawY) + (offsetX, offsetY), mirrored by flipX/flipY,
// and uses OAM tile firstTile + the frame's first art block. Art of size 0,
// 1 and 3 is one OBJ of 16, 32 or 64 pixels; size 2 (48 pixels) is four
// OBJs (DISPLAY_48_*), placed so that the picture stays whole when
// mirrored.
extern "C" void BuildObjectSpriteAttributes(DisplaySprite *sprite) {
    u32 oam[4][2];
    s32 manager, half, x, y;
    u32 tile, attr;
    u8 flipX, flipY;
    u8 *managers;

    if (sprite->shown == 0) {
        return;
    }
    if (((Bits *)&sprite->flags)->b3 == 0) {
        return;
    }
    if (((Bits *)&sprite->flags40)->b0 == 0 || sprite->game == 0) {
        return;
    }

    manager = ((sprite->target & GRAPHICS_MAIN_ENGINE) ? 0 : 1) * OAM_MANAGER_SIZE;
    half = (s32)(((u32)sprite->size + 1) << 4) / 2;
    {
        s32 left = sprite->drawX - half, top = sprite->drawY - half;
        x = (s16)(left + sprite->offsetX);
        y = (s16)(top + sprite->offsetY);
    }

    managers = gOamManagers;
    // The OBJ must be at least partly on the 256 x 192 screen.
    if (-0x40 > x || x >= 0x100 || -0x40 > y || y >= 0xc0) {
        return;
    }
    tile = sprite->firstTile; tile += GetObjectFrameTile(sprite->game, sprite->object, sprite->art, sprite->frame);

    flipX = sprite->flipX;
    flipY = sprite->flipY;
    attr = 0;
    if (flipX) {
        attr |= OBJ_FLIP_X;
    }
    if (flipY) {
        attr |= OBJ_FLIP_Y;
    }
    switch ((u32)sprite->size) {
    case 0:
        MAKE(oam[0], x, y, OBJ_16X16, tile);
        SUBMIT(oam[0]);
        target_021a1b70.count += 1;
        break;
    case 1:
        MAKE(oam[0], x, y, OBJ_32X32, tile);
        SUBMIT(oam[0]);
        target_021a1b70.count += 1;
        break;
    case DISPLAY_ART_SIZE_48:
        if (flipX && flipY) {
            MAKE(oam[0], x + 16, y + 16, OBJ_32X32, tile);
            MAKE(oam[1], x, y + 16, OBJ_16X32, tile + DISPLAY_48_TALL_TILE);
            MAKE(oam[2], x + 16, y, OBJ_32X16, tile + DISPLAY_48_WIDE_TILE);
            MAKE(oam[3], x, y, OBJ_16X16, tile + DISPLAY_48_SMALL_TILE);
        } else if (flipX) {
            MAKE(oam[0], x + 16, y, OBJ_32X32, tile);
            MAKE(oam[1], x, y, OBJ_16X32, tile + DISPLAY_48_TALL_TILE);
            MAKE(oam[2], x + 16, y + 32, OBJ_32X16, tile + DISPLAY_48_WIDE_TILE);
            MAKE(oam[3], x, y + 32, OBJ_16X16, tile + DISPLAY_48_SMALL_TILE);
        } else if (flipY) {
            MAKE(oam[0], x, y + 16, OBJ_32X32, tile);
            MAKE(oam[1], x + 32, y + 16, OBJ_16X32, tile + DISPLAY_48_TALL_TILE);
            MAKE(oam[2], x, y, OBJ_32X16, tile + DISPLAY_48_WIDE_TILE);
            MAKE(oam[3], x + 32, y, OBJ_16X16, tile + DISPLAY_48_SMALL_TILE);
        } else {
            MAKE(oam[0], x, y, OBJ_32X32, tile);
            MAKE(oam[1], x + 32, y, OBJ_16X32, tile + DISPLAY_48_TALL_TILE);
            MAKE(oam[2], x, y + 32, OBJ_32X16, tile + DISPLAY_48_WIDE_TILE);
            MAKE(oam[3], x + 32, y + 32, OBJ_16X16, tile + DISPLAY_48_SMALL_TILE);
        }
        SUBMIT(oam[0]);
        SUBMIT(oam[1]);
        SUBMIT(oam[2]);
        SUBMIT(oam[3]);
        target_021a1b70.count += 4;
        break;
    case 3:
        MAKE(oam[0], x, y, OBJ_64X64, tile);
        SUBMIT(oam[0]);
        target_021a1b70.count += 1;
        break;
    }
}
