#include "wwdiy/music_editor.h"
typedef unsigned char u8;

extern "C" {
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[], gRandom[];
extern MusicCallback gNoteEditorCallbacks[]; /* member-function table */
void *__dynamic_cast(void *, void *from, void *to, int);
void SetEntryAnimation(void *, int state, int offset);
unsigned RandomRangeInclusive_01ff8090(u8 *, int, int);
void SetControlVisibility(void *, int);
void ClearMotion(u8 *motion);
/* Keyframes of a motion: offset (x, y) and animation at `time` frames, -1 for
 * no animation; `curve` leads to the next one (wwdiy/widget.h). */
void PushShownMotionKeyframe(u8 *, unsigned short time, short animation, short x, short y, u8 curve);
void PushMotionKeyframe(u8 *, unsigned short time, short animation, short x, short y, u8 curve, u8 flags);
void PushAnimationKeyframe(u8 *, unsigned short time, short animation, short x, short y, u8 curve, u8 flags,
                           short sound);
}

/* Animations of the two pointers (probably hands), from the scene's first picker animation on. */
#define HAND_TAB_STILL 0x74
#define HAND_TAB_MOVING 0x75
#define HAND_ITEM_FLYING 0x76
#define HAND_ITEM_PRESSING 0x77
#define HAND_ITEM_LEAVING 0x78
#define HAND_REST_Y 208
#define HAND_SOUND 0x4f

#pragma always_inline on
static inline MusicPattern *ShownPattern(MusicInstrumentPicker *picker) {
    return &picker->song->patterns[picker->pattern];
}
/* The instrument of a track; index 4 reaches drum_kit. */
static inline u8 InstrumentOf(MusicPattern *pattern, int track) { return pattern->instrument[track]; }

/* The random button of the instrument picker. For a melodic track it takes a
 * random instrument 0-47 that differs from the current one both in its group
 * of eight and in its place in the group, for the rhythm track a random drum
 * kit 0-7 other than the current one. The choice is kept in instrument8275,
 * not in the song: a pointer (probably a hand) flies in and presses the group's tab, another one
 * the instrument's button, and their callbacks (AnimateSelectedSoundSlot,
 * PositionSoundTrackSelection) make the choice. The scene is locked
 * meanwhile. */
extern "C" void PressRandomInstrumentButton(MusicInstrumentPicker *picker, void *button) {
    if (button)
        button = __dynamic_cast(button, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    SetEntryAnimation(button, 1, 0);

    if (picker->track != MUSIC_RHYTHM_TRACK) {
        picker->base.flags |= 0x80;
        int chosen;
        do {
            chosen = picker->instrument8275 = RandomRangeInclusive_01ff8090(gRandom, 0, 47);
        } while (chosen % 8 == InstrumentOf(ShownPattern(picker), picker->track) % 8 ||
                 (unsigned)chosen >> 3 == (unsigned)InstrumentOf(ShownPattern(picker), picker->track) >> 3);
        {
            MusicWidget *hand = &picker->widgets458[7];
            short offset = picker->widgets458[0].animationOffset;
            short still, moving;
            short tabX = picker->widgets458[6 - ((unsigned)chosen >> 3)].x;
            still = offset + HAND_TAB_STILL;
            moving = offset + HAND_TAB_MOVING;
            ClearMotion(hand->motion);
            PushShownMotionKeyframe(hand->motion, 0, still, -20, 0, 1);
            PushShownMotionKeyframe(hand->motion, 30, moving, tabX, 0, 1);
            PushShownMotionKeyframe(hand->motion, 35, moving, tabX, -2, 1);
            PushShownMotionKeyframe(hand->motion, 37, moving, tabX, 4, 1);
            PushShownMotionKeyframe(hand->motion, 41, moving, tabX, 4, 1);
            PushShownMotionKeyframe(hand->motion, 43, moving, tabX, -2, 1);
            PushShownMotionKeyframe(hand->motion, 50, still, tabX, 0, 1);
            PushMotionKeyframe(hand->motion, 80, -1, 276, 0, 1, 0);
        }
        {
            MusicWidget *hand;
            short y, flying, x;
            int offset;
            MusicWidget *item = &picker->widgets458[picker->instrument8275 % 8 + 10];
            hand = &picker->widgets458[38];
            y = item->y + 20;
            offset = picker->widgets458[0].animationOffset;
            x = item->x;
            flying = offset + HAND_ITEM_FLYING;
            ClearMotion(hand->motion);
            PushShownMotionKeyframe(hand->motion, 0, flying, x - 48, HAND_REST_Y, 0);
            PushAnimationKeyframe(hand->motion, 30, flying, x - 48, HAND_REST_Y, 5, 9, HAND_SOUND);
            PushMotionKeyframe(hand->motion, 60, offset + HAND_ITEM_PRESSING, x, y, 0, 9);
            PushShownMotionKeyframe(hand->motion, 80, offset + HAND_ITEM_LEAVING, x, y, 3);
            PushMotionKeyframe(hand->motion, 110, -1, x + 48, HAND_REST_Y, 0, 8);
            hand->callbackA4 = gNoteEditorCallbacks[131];
            SetControlVisibility(&picker->widgets458[37], 0);
        }
    } else {
        picker->base.flags |= 0x80;
        int chosen;
        do {
            chosen = picker->instrument8275 = RandomRangeInclusive_01ff8090(gRandom, 0, 7);
        } while (chosen == InstrumentOf(ShownPattern(picker), picker->track));
        MusicWidget *hand;
        short y, x;
        int offset;
        MusicWidget *item = &picker->widgets3EB0[chosen % 8 + 1];
        hand = &picker->widgets3EB0[45];
        y = item->y + 20;
        x = item->x;
        offset = picker->widgets458[0].animationOffset;
        ClearMotion(hand->motion);
        PushMotionKeyframe(hand->motion, 0, offset + HAND_ITEM_FLYING, x - 48, HAND_REST_Y, 5, 1);
        PushAnimationKeyframe(hand->motion, 60, offset + HAND_ITEM_PRESSING, x, y, 0, 9, HAND_SOUND);
        PushShownMotionKeyframe(hand->motion, 80, offset + HAND_ITEM_LEAVING, x, y, 3);
        PushMotionKeyframe(hand->motion, 110, -1, x + 48, HAND_REST_Y, 0, 8);
        hand->callbackA4 = gNoteEditorCallbacks[84];
        SetControlVisibility(&picker->widgets3EB0[44], 0);
    }
}
