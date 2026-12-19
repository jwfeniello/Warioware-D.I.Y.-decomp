/* What the stages ov025 (wwdiy/nine_volt_stage.h) and ov026
 * (wwdiy/tv_stage.h) share: the typed view of their sprites, the VRAM
 * targets they load graphics to, and the fields of gScreens they set that
 * ScreenSettings does not name.
 *
 * C and C++ compatible. It includes wwdiy/microgame_play.h (the scene the
 * stages extend) and wwdiy/widget.h (the motion and the sprite image). */
#ifndef WWDIY_STAGE_SPRITE_H
#define WWDIY_STAGE_SPRITE_H
#include "wwdiy/microgame_play.h"
#include "wwdiy/widget.h"

#define STAGE_CAT2(a, b) a##b
#define STAGE_CAT(a, b) STAGE_CAT2(a, b)
#define STAGE_FIELD(type, field, offset) \
    typedef char STAGE_CAT(stage_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define STAGE_CHECK(condition) \
    typedef char STAGE_CAT(stage_check_, __LINE__)[(condition) ? 1 : -1]

/* The 0x170-byte sprite control (CSprite; DisplaySpriteControl in
 * wwdiy/display.h, PlayWidget in wwdiy/microgame_play.h) with its motion
 * and its image typed. */
typedef struct StageSprite {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x24 - 0x18];
    /* 0x24 its keyframes. The stages that script a sprite with keyframes
     * set x and y to 0, so the keyframe positions are screen positions. */
    WidgetMotion motion;
    unsigned char pad50[0xC8 - 0x50];
    /* 0xC8 what it draws; SetSpriteAnimationIndex picks its cell animation.
     * An array of one: `sprite->image` is then a pointer computed after the
     * sprite's own address, as in the original code (with &sprite->image the
     * compiler folds the offsets). */
    SpriteImage image[1];
    short target;                  /* 0x16C STAGE_MAIN_OBJ or STAGE_SUB_OBJ: the screen it is on */
    short animationBase;           /* 0x16E */
} StageSprite;
STAGE_FIELD(StageSprite, x, 0x14);
STAGE_FIELD(StageSprite, motion, 0x24);
STAGE_FIELD(StageSprite, motion.control, 0x2C);
STAGE_FIELD(StageSprite, image, 0xC8);
STAGE_FIELD(StageSprite, image[0].priority, 0xDE);
STAGE_FIELD(StageSprite, image[0].attributes, 0x164);
STAGE_FIELD(StageSprite, target, 0x16C);
STAGE_CHECK(sizeof(StageSprite) == 0x170);

/* A member array of sprites as a pointer. Indexing this pointer adds the
 * offset of the sprite's member after the index, as the original code does;
 * indexing the member directly makes the compiler fold both offsets. */
#define STAGE_SPRITES(array) ((StageSprite *)(array))

/* The speed of the cell animation an image plays, 20.12 (0x1000 is normal):
 * the speed field of the NitroSystem animation controller inside
 * SpriteImage.animation. */
#define STAGE_IMAGE_SPEED(image) (*(int *)&(image)->pad30[0x34 - 0x30])

/* The cells and the cell animations a sprite draws with, as
 * SetSpriteAnimParams takes them. The same 0x10 bytes as PlaySpriteSet,
 * whose names are misleading: `palette` is the cell bank of an NCER file and
 * `characters` the animation bank of an NANR file. */
typedef struct StageSpriteSet {
    void *files[2];                /* 0x0 the heap blocks of the files, or 0 */
    int cells;                     /* 0x8 */
    int animations;                /* 0xC */
} StageSpriteSet;
STAGE_CHECK(sizeof(StageSpriteSet) == 0x10);

/* VRAM targets (GRAPHICS_* of wwdiy/canvas.h). In play the main engine is
 * the bottom (touch) screen and the sub engine the top one; the names of the
 * graphics files follow that (...B and ...T). */
#define STAGE_MAIN_BG 0x14
#define STAGE_SUB_BG 0x24
#define STAGE_MAIN_OBJ 0x18
#define STAGE_SUB_OBJ 0x28
#define STAGE_MAIN_BG1 (STAGE_MAIN_BG | 1)
#define STAGE_MAIN_BG2 (STAGE_MAIN_BG | 2)
#define STAGE_SUB_BG1 (STAGE_SUB_BG | 1)
#define STAGE_SUB_BG2 (STAGE_SUB_BG | 2)
#define STAGE_BOTH_BG1 (STAGE_MAIN_BG1 | STAGE_SUB_BG1)
#define STAGE_BOTH_BG2 (STAGE_MAIN_BG2 | STAGE_SUB_BG2)

/* ScreenSettings.layers bits the stages switch: BG0 is the microgame's,
 * BG1 and BG2 are the stage's. */
#define STAGE_LAYER_GAME 1
#define STAGE_LAYER_BG1 2
#define STAGE_LAYER_BG2 4

/* The drawing priorities of BG0-BG3 in ScreenSettings, 0x64 to 0x70
 * (unknown64 and unknown6C are those of BG0 and BG2). */
#define STAGE_BG_PRIORITY(screen, bg) (((int *)&gScreens[screen].unknown64)[bg])
/* ScreenSettings + 0x24: the screen size of BG1; 1 is 64 x 32 tiles. */
#define STAGE_BG1_SIZE(screen) (*(int *)gScreens[screen].pad24)
/* The colour effect of a screen: its mode, the layers it applies to and, at
 * +0x12C (in the next record as ScreenSettings cuts them), the brightness:
 * 0 normal, -16 black. */
#define STAGE_EFFECT_MODE(screen) (gScreens[screen].blend[0])
#define STAGE_EFFECT_LAYERS(screen) (gScreens[screen].blend[1])
#define STAGE_BRIGHTNESS(screen) (((int *)&gScreens[screen])[0x12C / 4])
#define STAGE_EFFECT_FADE 2
#define STAGE_EFFECT_FADE_LAYERS 0x16 /* BG1, BG2 and the sprites */

#endif
