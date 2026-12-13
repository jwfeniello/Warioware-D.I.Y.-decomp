/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSprite main_020117ec_usa_typed_values
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateSpriteIfActive target_02009ecc
#define AdvanceAnimationIfActive target_0200e344
#define GetArrayElement16 target_02088374
#define UpdateNodeIfChanged target_02089b1c
/* NAMES END */
#include "wwdiy/display.h"

/* A NitroSystem cell animation (NNSG2dAnimSequence, probably): `frameCount`
 * entries of 8 bytes at `frameData`, each with its length in frames at +4. */
typedef struct AnimSequence {
    unsigned short frameCount;
    unsigned char pad2[0xC - 0x2];
    unsigned char *frameData;      /* 0x0C */
} AnimSequence;
#define ANIM_FRAME_SIZE 8
#define ANIM_FRAME_LENGTH(frame) (*(unsigned short *)((frame) + 4))

extern int UpdateSpriteIfActive(void *image);
extern int SetSpriteAnimationIndex(void *image, int animation);
extern int AdvanceAnimationIfActive(DisplaySpriteControl *sprite, int delta);
extern AnimSequence *GetArrayElement16(const void *animations, unsigned int index);
extern int UpdateNodeIfChanged(void *frameTimer, int length);

/* CSprite's ANIMATE (vtable slot 13): advances the image, then, when the
 * object has keyframes, the keyframe animation. When that moves to a
 * keyframe with another animation number, the image switches to it; with
 * motionFlags.playOnce the image is set to play it once (imageMode
 * DISPLAY_SPRITE_IMAGE_PLAY_ONCE) over the sum of its frame lengths. */
void AnimateSprite(DisplaySpriteControl *sprite, int delta) {
    short previous;
    int length;
    AnimSequence *sequence;
    unsigned short frameCount;
    unsigned int i;

    UpdateSpriteIfActive(sprite->image);
    if (sprite->object.keyframeCount == 0) {
        return;
    }
    previous = sprite->object.motionAnimation;
    AdvanceAnimationIfActive(sprite, delta);
    if ((sprite->object.motionAnimation != previous) && (sprite->object.motionNextAnimation != -1)) {
        sprite->imageMode = 0;
        sprite->imageF0 = 0;
        if (sprite->object.motionFlags.playOnce == 0) {
            SetSpriteAnimationIndex(sprite->image, sprite->object.motionNextAnimation);
            return;
        }
        sprite->imageMode = DISPLAY_SPRITE_IMAGE_PLAY_ONCE;
        SetSpriteAnimationIndex(sprite->image, sprite->object.motionNextAnimation);
        sequence = GetArrayElement16(sprite->animations, (unsigned short)sprite->object.motionNextAnimation);
        length = 0;
        i = 0;
        frameCount = sequence->frameCount;
        while (i < frameCount) {
            unsigned short frameLength = ANIM_FRAME_LENGTH(sequence->frameData + i * ANIM_FRAME_SIZE);
            i += 1;
            length += frameLength;
        }
        UpdateNodeIfChanged(sprite->frameTimer, length << 12);
    }
}
