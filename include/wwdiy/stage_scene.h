/* What the stages of slot B (ov021-ov026) share: subclasses of the
 * microgame play scene (MicrogamePlay, wwdiy/microgame_play.h) that draw
 * what both screens show around the microgames. Used by ov023
 * (wwdiy/ashley_stage.h) and ov024 (wwdiy/orbulon_stage.h).
 *
 * The main engine draws the bottom (touch) screen and the sub engine the
 * top one: the graphics files the stages load for them end in B and T.
 * C and C++ compatible. */
#ifndef WWDIY_STAGE_SCENE_H
#define WWDIY_STAGE_SCENE_H
#include "wwdiy/microgame_play.h"
#include "wwdiy/widget.h"
#include "wwdiy/system.h"

#define STAGE_FIELD MICROGAME_PLAY_FIELD
#define STAGE_CHECK MICROGAME_PLAY_CHECK

/* The hooks of MicrogamePlayScene get the time of their phase in 20.12
 * ticks; every stage counts in whole ticks. */
#define STAGE_TICKS(time) ((time) >> 12)
/* One tick of animation time at the current play speed: the value of
 * SPRITE_SPEED that makes a sprite follow the tempo. */
#define STAGE_TEMPO_SPEED(tempo) (((tempo) << 12) / PLAY_TEMPO_BASE)
/* Motion keyframes count frames: `ticks` at the current play speed. */
#define STAGE_TEMPO_FRAMES(ticks) target_020b3f68((ticks) * PLAY_TEMPO_BASE, gPlayTempo)

/* ---- Sprites --------------------------------------------------------------- */
/* The speed a sprite's cell animation plays at, 20.12 (0x34 of its image,
 * in the cell animation object; 0x1000 is normal). */
#define SPRITE_SPEED(sprite) (*(int *)((sprite)->image + 0x34))
/* The number of its cell animation (SpriteImage.sequence). */
#define SPRITE_ANIMATION(sprite) (*(short *)((sprite)->image + 0x78))
/* Stops a motion from looping (MotionControl.loop, written as a byte). */
#define SPRITE_MOTION_ONCE(sprite) ((sprite)->motion[8] &= ~MOTION_LOOP)
/* SceneSprite.target: the bottom or the top screen. */
#define SPRITE_BOTTOM_SCREEN (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)
#define SPRITE_TOP_SCREEN (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)

/* ---- Screens --------------------------------------------------------------- */
/* VRAM targets of the two backgrounds a stage draws on each screen. */
#define TARGET_MAIN_BG1 (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1)
#define TARGET_MAIN_BG2 (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)
#define TARGET_SUB_BG1 (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1)
#define TARGET_SUB_BG2 (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2)
#define TARGET_SUB_BG3 (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3)
/* Targets for GetPaletteIndexForTarget: the palette of an engine's
 * backgrounds or sprites. */
#define TARGET_MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)
#define TARGET_SUB_BG (GRAPHICS_SUB_ENGINE | GRAPHICS_BG)
#define TARGET_MAIN_OBJ (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)
#define TARGET_SUB_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)
/* The palette buffer of a target, as the code finds it. */
#define STAGE_PALETTE(target) (&gPalettes[target_02007eb0(target)])
#define SCREEN_LAYER_BG1 0x02
/* Bytes into a BG palette: 16 colours. */
#define PALETTE_ROW_BYTES 32

/* gScreens as DisplaySettings (wwdiy/system.h), by screen. A stage uses
 * BG1 and BG2; BG0 is the microgame's. The cast matters to the compiler:
 * some functions only match with the plain gScreens[SCREEN_MAIN].layers
 * (bottom) and gScreens[SCREEN_SUB].layers (top) of wwdiy/scene.h. */
#define STAGE_BOTTOM ((*(DisplaySettings *)&gScreens).main)
#define STAGE_TOP ((*(DisplaySettings *)&gScreens).sub)
/* DisplayBg23.textSize: BG2 is 64 tiles wide (Ashley's title scrolls
 * sideways) or 64 tiles high (Orbulon's sky scrolls up). */
#define BG_SIZE_WIDE 1
#define BG_SIZE_TALL 2
/* DisplayScreen.scroll[bg] */
#define SCROLL_X 0
#define SCROLL_Y 1
/* DisplayScreen.blend with DISPLAY_BLEND_BRIGHTNESS: the layers it changes
 * and the brightness, 0 to -16 (black). */
#define BLEND_LAYERS 0
#define BLEND_BRIGHTNESS 4
#define STAGE_BLACK (-16)
/* Everything a stage draws, without the microgame's BG0. */
#define STAGE_LAYERS (SCREEN_LAYER_BG1 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ)
/* Both screens at `brightness`. */
#define STAGE_SET_BRIGHTNESS(brightness) do { \
    STAGE_BOTTOM.blendMode = DISPLAY_BLEND_BRIGHTNESS; \
    STAGE_BOTTOM.blend[BLEND_LAYERS] = STAGE_LAYERS; \
    STAGE_BOTTOM.blend[BLEND_BRIGHTNESS] = (brightness); \
    STAGE_TOP.blendMode = DISPLAY_BLEND_BRIGHTNESS; \
    STAGE_TOP.blend[BLEND_LAYERS] = STAGE_LAYERS; \
    STAGE_TOP.blend[BLEND_BRIGHTNESS] = (brightness); } while (0)
/* Gives BG1 and BG2 of both screens the same priority, 1. */
#define STAGE_SET_BG_PRIORITIES() do { \
    STAGE_BOTTOM.priority[1] = 1; \
    STAGE_BOTTOM.priority[2] = 1; \
    STAGE_TOP.priority[1] = 1; \
    STAGE_TOP.priority[2] = 1; } while (0)

/* The score is shown with three digits (PLAY_SHOWN_SCORE_MAX). */
#define STAGE_SCORE_DIGITS 3
/* The most lives a stage draws. */
#define STAGE_MAX_LIVES 4

/* Gives a sprite the cell and animation banks of a PlaySpriteSet. */
#define STAGE_USE_SPRITES(sprite, set) \
    target_020118bc(sprite, (set).cells, (set).animations, 0)

/* ---- Functions of the main binary the stages call --------------------------
 * A source whose code needs other argument types (or none) defines
 * STAGE_OWN_PROTOTYPES before including the stage header and declares the
 * functions itself. */
#ifndef STAGE_OWN_PROTOTYPES
#ifdef __cplusplus
extern "C" {
#endif
/* Shows or hides a sprite or a list. */
void target_0200ea20(void *control, int visible);               /* SetControlVisibility */
/* Starts cell animation `animation` of a sprite's image; the second does
 * nothing when it already plays. */
void target_0200aa2c(void *image, short animation);             /* SetSpriteAnimationIndex */
void target_0200aa6c(void *image, short animation);             /* SetAnimationIfChanged */
/* Gives a sprite its cell bank and animation bank. */
void target_020118bc(void *sprite, int cells, int animations, int unknown); /* SetSpriteAnimParams */
void target_02010eb0(void *list, void *sprite);                 /* AddDisplayChild */
/* A sprite's motion: forget its keyframes; add one that shows the sprite
 * at (x, y) with cell animation `animation` (-1 keeps it) from `frame` on.
 * The second also takes MotionKeyframe.flags, the third a sound as well. */
void target_0200d814(void *motion);                             /* ClearMotion */
void target_0200d75c(void *motion, unsigned short frame, int animation, int x, int y,
                     int curve);                                /* PushShownMotionKeyframe */
void target_0200d78c(void *motion, unsigned short frame, int animation, int x, int y,
                     int curve, int flags);                     /* PushMotionKeyframe */
/* The value at `time` between (start, first) and (end, last): along a
 * line, speeding up (quadratic or cubic) or slowing down. */
int target_0200c4b8(int time, int start, int end, int first, int last); /* LinearInterpolate */
int target_0200c4e8(int time, int start, int end, int first, int last); /* InterpolateQuadratic */
int target_0200c51c(int time, int start, int end, int first, int last); /* CubicInterpolate */
int target_0200c558(int time, int start, int end, int first, int last); /* StartInterpolationReversed */
/* Music (MicrogamePlay.music) and effects. */
void target_02005b84(void *music, int id);                      /* PlaySoundIfEnabled */
void target_02005ba4(void *sound, int id);                      /* PlaySoundEffect */
void target_02005bb0(void *sound, int fadeFrames);              /* StopSoundEffect: stops it */
/* Make the music, or one sound, follow gPlayTempo. */
void target_021e41c4(void *scene);                              /* SetPlayMusicTempo */
void target_021e42ec(void *scene, void *sound);                 /* SetTrackTempoAndPitch */
int target_020b3f68(int value, int divisor);                    /* _s32_div_f */
/* VRAM and palettes. */
int target_02007eb0(int target);                                /* GetPaletteIndexForTarget: index into gPalettes */
void target_02007b0c(PaletteBuffer *, const void *file, int byteOffset); /* LoadPaletteFromBuffer */
void target_02007a58(PaletteBuffer *, const void *name, int byteOffset); /* LoadPaletteFile */
void target_02008a28(int target, const void *file, int, int packed); /* LoadSceneBackgroundCharData */
void target_02008fac(BgLayer *layer, int, const BgLayer *screen); /* LoadTileResourceAt */
void target_0200b1c0(OamSystem *, int engine, const void *file, int, int packed); /* QueueObjCharData */
void target_0200b0d8(OamSystem *, int engine, const void *name, int, int packed); /* QueueObjCharFile */
void target_0200136c(const void *folder);                       /* SetRomDirectory: the folder of file names */
void target_02008ddc(BgLayer *layer, int size, int format);     /* SetTilemapFormatAndSize */
#ifdef __cplusplus
}
#endif
#endif

#endif
