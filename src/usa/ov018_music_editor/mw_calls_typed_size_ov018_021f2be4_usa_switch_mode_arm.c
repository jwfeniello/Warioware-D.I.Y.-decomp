/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateArrangementPanFigure ov018_021f2be4_usa_switch_mode
#define SetSpriteAnimationIfChanged target_0200aa6c
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* __dynamic_cast type descriptors */
extern s32 gTypeInfoCSprite;
MusicWidget *__dynamic_cast(MusicWidget *, s32 *, s32 *, s32);
void SetSpriteAnimationIfChanged(u8 *, s32);

/* Animations of the pan picker's figure: each is a pair, even facing left,
 * odd facing right; the _PLAYING ones are used in ARRANGE_PLAYING (as in
 * the note editor's AnimateTrackSliderTowardValue). */
#define ANIM_IDLE 0x62
#define ANIM_IDLE_PLAYING 0x64
#define ANIM_WALK 0x66
#define ANIM_WALK_PLAYING 0x68

/* Moves the pan figure `figure` 2 px per call toward the x of option
 * panPicker[pickerPan], with a walking animation facing the direction
 * of travel. Once there it shows the idle animation facing the same way,
 * and swaps the idle animation for the other set when the mode changes to
 * or from ARRANGE_PLAYING. */
void AnimateArrangementPanFigure(ArrangementScene *scene, MusicWidget *figure) {
    s16 target_x;
    s16 anim;
    u32 anim_from_idle;
    u32 anim_from_idle_playing;
    u8 *sprite;
    u8 *sprite_2;
    MusicWidget *object;
    s16 x;

    object = figure;
    if (figure != NULL) {
        object = __dynamic_cast(object, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    x = figure->x;
    /* panPicker[pickerPan].x as byte arithmetic (index times the widget
     * size, plus the scene); the member form compiles differently. */
    target_x = *(s16 *)((scene->pickerPan * (s32)sizeof(MusicWidget)) + (s32)scene + 0x1B118);
    if (target_x == x) {
        if (scene->mode == ARRANGE_PLAYING) {
            anim = object->animation;
            anim_from_idle = anim - ANIM_IDLE;
            switch (anim_from_idle) {
            case ANIM_IDLE - ANIM_IDLE:
            case ANIM_WALK - ANIM_IDLE:
            case ANIM_WALK_PLAYING - ANIM_IDLE:
                SetSpriteAnimationIfChanged(object->image, ANIM_IDLE_PLAYING);
                break;
            case ANIM_IDLE + 1 - ANIM_IDLE:
            case ANIM_WALK + 1 - ANIM_IDLE:
            case ANIM_WALK_PLAYING + 1 - ANIM_IDLE:
                SetSpriteAnimationIfChanged(object->image, ANIM_IDLE_PLAYING + 1);
                break;
                break;
            }
        } else {
            anim = object->animation;
            anim_from_idle_playing = anim - ANIM_IDLE_PLAYING;
            switch (anim_from_idle_playing) {
            default:
                break;
            case ANIM_IDLE_PLAYING - ANIM_IDLE_PLAYING:
            case ANIM_WALK - ANIM_IDLE_PLAYING:
            case ANIM_WALK_PLAYING - ANIM_IDLE_PLAYING:
                SetSpriteAnimationIfChanged(object->image, ANIM_IDLE);
                return;
            case ANIM_IDLE_PLAYING + 1 - ANIM_IDLE_PLAYING:
            case ANIM_WALK + 1 - ANIM_IDLE_PLAYING:
            case ANIM_WALK_PLAYING + 1 - ANIM_IDLE_PLAYING:
                SetSpriteAnimationIfChanged(object->image, ANIM_IDLE + 1);
                return;
            }
        }
    } else {
        if ((s32) x < (s32) target_x) {
            figure->x = (s16) (x + 2);
            sprite = object->image;
            if (scene->mode == ARRANGE_PLAYING) {
                SetSpriteAnimationIfChanged(sprite, ANIM_WALK_PLAYING + 1);
                return;
            }
            SetSpriteAnimationIfChanged(sprite, ANIM_WALK + 1);
            return;
        }
        if ((s32) x <= (s32) target_x) {
            return;
        }
        figure->x = (s16) (x - 2);
        sprite_2 = object->image;
        if (scene->mode == ARRANGE_PLAYING) {
            SetSpriteAnimationIfChanged(sprite_2, ANIM_WALK_PLAYING);
            return;
        }
        SetSpriteAnimationIfChanged(sprite_2, ANIM_WALK);
    }
}
