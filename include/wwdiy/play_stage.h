/* What the stages of the microgame play scene share (the slot B overlays
 * ov021-ov026; so far used by ov021 Mona and ov022 Jimmy T.). A stage is a
 * subclass of MicrogamePlay (wwdiy/microgame_play.h) that fills the hooks
 * of MicrogamePlayScene; its own members start at 0x422EC. Each stage has a
 * header with its members: wwdiy/mona_stage.h, wwdiy/jimmy_t_stage.h.
 *
 * In play the main engine draws the bottom screen and the sub engine the
 * top one: the stages' picture files with a B in the name go to main BG2,
 * those with a T to sub BG2.
 *
 * C and C++ compatible. */
#ifndef WWDIY_PLAY_STAGE_H
#define WWDIY_PLAY_STAGE_H
#include "wwdiy/microgame_play.h"
#include "wwdiy/widget.h"
#include "wwdiy/system.h"

#define PLAY_STAGE_FIELD MICROGAME_PLAY_FIELD
#define PLAY_STAGE_CHECK MICROGAME_PLAY_CHECK

/* The time argument of the update hooks in whole ticks. */
#define STAGE_TICKS(time) ((time) >> 12)

/* VRAM targets (GRAPHICS_* of wwdiy/canvas.h). */
#define STAGE_BOTTOM_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)     /* 0x14, + BG number */
#define STAGE_BOTTOM_OBJ (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)   /* 0x18 */
#define STAGE_TOP_BG (GRAPHICS_SUB_ENGINE | GRAPHICS_BG)         /* 0x24, + BG number */
#define STAGE_TOP_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)       /* 0x28 */
#define STAGE_BOTH_BG (GRAPHICS_ENGINE_MASK | GRAPHICS_BG)       /* 0x34, + BG number */

/* The palette buffer of a target without its BG number. GetPaletteIndexForTarget
 * turns the target into the index (see gPalettes in wwdiy/scene.h). */
#define STAGE_PALETTE(target) (&gPalettes[GetPaletteIndexForTarget(target)])
/* Most stage pictures use the first 32 colours; bytes copied. */
#define STAGE_PALETTE_BYTES 0x40

/* gScreens with the names of ApplyDisplaySettings (wwdiy/system.h):
 * `main` is the bottom screen, `sub` the top one. */
#define gStageDisplay (*(DisplaySettings *)gScreens)
#define STAGE_LAYER_BG1 0x02
#define STAGE_LAYER_BG2 SCREEN_LAYER_BG2
#define STAGE_LAYER_BG3 SCREEN_LAYER_BG3
#define STAGE_LAYER_OBJ SCREEN_LAYER_OBJ
/* DisplayScreen.blend. The brightness goes from -16, black, to 0. */
#define STAGE_BLEND_TOP_LAYERS 0
#define STAGE_BLEND_BOTTOM_LAYERS 1
#define STAGE_BLEND_TOP_WEIGHT 2
#define STAGE_BLEND_BOTTOM_WEIGHT 3
#define STAGE_BLEND_BRIGHTNESS 4
#define STAGE_BLACK (-16)

/* gBgLayers[7], sub BG3. */
#define gSubBg3 target_021a0b5c

/* A NitroSystem cell bank and its animation bank (.NCER and .NANR), as a
 * stage loads them for its sprites. SetSpriteAnimParams takes the two
 * banks. */
typedef struct StageSpriteBank {
    void *cellsFile;               /* +0x0 heap copies, freed by the destructor */
    void *animationsFile;          /* +0x4 */
    int cells;                     /* +0x8 the banks inside them */
    int animations;                /* +0xC */
} StageSpriteBank;
PLAY_STAGE_CHECK(sizeof(StageSpriteBank) == 0x10);

/* The 0x170-byte sprite control (CSprite, ConstructSpriteB) as the stages
 * use it: SceneSprite of wwdiy/scene.h with the types of its keyframe
 * animation and its image written out. Members that are structs, not byte
 * arrays, because the compiler forms their addresses differently. */
typedef struct StageSprite {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 bit PLAY_WIDGET_VISIBLE_BIT (SetControlVisibility) */
    unsigned char pad21[0x24 - 0x21];
    WidgetMotion motion;           /* 0x24 */
    unsigned char pad50[0xC8 - 0x50];
    SpriteImage image;             /* 0xC8 */
    short target;                  /* 0x16C STAGE_BOTTOM_OBJ or STAGE_TOP_OBJ */
    short animationBase;           /* 0x16E */
} StageSprite;
PLAY_STAGE_FIELD(StageSprite, x, 0x14);
PLAY_STAGE_FIELD(StageSprite, motion, 0x24);
PLAY_STAGE_FIELD(StageSprite, image, 0xC8);
PLAY_STAGE_FIELD(StageSprite, target, 0x16C);
PLAY_STAGE_CHECK(sizeof(StageSprite) == 0x170);

/* The speed a sprite plays its animation at, 20.12 (SpriteImage + 0x34, in
 * the pad after animationActive). The stages set it to the tempo, so the
 * sprites keep up with the music. */
#define STAGE_SPRITE_SPEED(sprite) (*(int *)&(sprite)->image.pad30[0x34 - 0x30])

/* OAM attribute 2 bits 10-11 (SpriteImage.attributes), the sprite's
 * priority among the BGs. */
#define STAGE_SPRITE_PRIORITY_MASK 0xC00
#define STAGE_SPRITE_PRIORITY(n) ((n) << 10)

/* An array of sprites of a stage, with its address written as stage +
 * offset: some functions only compile to the same code in this form, not
 * with stage->member[i]. */
#define STAGE_SPRITES(type, stage, member) \
    ((StageSprite *)((unsigned char *)(stage) + (unsigned long)((type *)0)->member))

/* Frames a motion of `ticks` ticks lasts at the current tempo; most
 * callers give the product with PLAY_TEMPO_BASE as one number. */
#define STAGE_FRAMES(ticks) ((ticks) * PLAY_TEMPO_BASE / gPlayTempo)

#ifdef __cplusplus
extern "C" {
#endif
extern BgLayer gSubBg3;
#ifdef __cplusplus
}
#endif

#endif
