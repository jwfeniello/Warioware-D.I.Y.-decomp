/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateNote ov005_02202f1c_usa_UpdateTransferNumberWidgets_v0
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SplitNumberIntoDigits target_021de7d4
#define IsAnimationFinished target_02047940
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
struct Widget {
    u8 body[368];
};
/* The scene and its second base, the callbacks' receiver. */
struct B0 {
    u8 b0[56];
};
struct B1 {
    u8 b1[4];
};
struct D : B0, B1 {};
struct Flags {
    unsigned char forward : 1;
};
extern "C" {
extern SceneCallback gCenterSteps[], gCenterSteps2[];
int IsAnimationFinished(u8 *motion);
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short),
    SplitNumberIntoDigits(unsigned *digits, unsigned count, unsigned number);  /* ones first */
}
/* The note's parts; the scene comes in as bytes. */
#define NOTE 0x3714                    /* shelfInfoList */
#define NOTE_MOTION 0x3738
#define NOTE_MOTION_FLAGS 0x3740
#define NOTE_RECEIVER 0x376c
#define NOTE_PAD_AC 0x37c0
#define NOTE_DONE 0x37c8
#define SHIPPED_COUNT (*(int *)(bytes + 0x28e44)) /* scene->shippedCount */
#define PAPERS 0x37ec                  /* shelfInfoSprites: "Available until", "#Shipped" */
#define UNTIL_DIGITS 0x3acc
#define SHIPPED_DIGITS 0x408c
#define ANIM_SHIPPED_DIGIT 115
#define ANIM_UNTIL_DIGIT 95

/* Slides the note beside the case in or out. Sliding in it is drawn: three
 * digits for "#Shipped", or month and day with two each; leading zeros are
 * left out. At the end FinishNoteSlide runs. */
extern "C" void UpdateNote(u8 *bytes, bool slidesIn) {
#define scene ((CenterScene *)bytes)
    unsigned pair[2];
    u8 *motion = bytes + NOTE_MOTION;
    if (*(int *)motion <= 0 && slidesIn)
        return;
    scene->noteChanged = 0;
    if (IsAnimationFinished(motion) && !slidesIn)
        return;
    ((Flags *)(bytes + NOTE_MOTION_FLAGS))->forward = slidesIn;
    SetControlVisibility(bytes + NOTE, 1);
    *(B1 **)(bytes + NOTE_RECEIVER) = static_cast<B1 *>((D *)bytes);
    {
        SceneCallback next = CENTER_STEPS2(600) /* FinishNoteSlide */;
        next.adjust -= SCENE_CALLBACK_ADJUST;
        *(SceneCallback *)(bytes + NOTE_PAD_AC) = next;
    }
    {
        SceneCallback next = gCenterSteps[260] /* FinishNoteSlide */;
        next.adjust -= SCENE_CALLBACK_ADJUST;
        *(SceneCallback *)(bytes + NOTE_DONE) = next;
    }
    if (!slidesIn)
        return;
    int counts = SHIPPED_COUNT >= 0;
    for (int i = 0; i < 4; i++)
        SetControlVisibility(((Widget *)(bytes + UNTIL_DIGITS))[i].body, !counts);
    for (int i = 0; i < 3; i++)
        SetControlVisibility(((Widget *)(bytes + SHIPPED_DIGITS))[i].body, counts);
    SetControlVisibility(bytes + PAPERS, !counts);
    SetControlVisibility(((Widget *)(bytes + PAPERS))[1].body, counts);
    if (counts) {
        unsigned digits[3];
        int place = 1;
        SplitNumberIntoDigits(digits, 3, SHIPPED_COUNT);
        for (int i = 0; i < 3; i++) {
            u8 *sprite = ((Widget *)(bytes + SHIPPED_DIGITS))[i].body;
            SetSpriteAnimationIndex(sprite + 200, digits[i] + ANIM_SHIPPED_DIGIT);
            SetControlVisibility(sprite, SHIPPED_COUNT >= place || i == 0);
            place *= 10;
        }
    } else {
        int value = scene->untilMonth, index = 0;
        for (int part = 0; part < 2; part++) {
            int place = 1;
            SplitNumberIntoDigits(pair, 2, value);
            for (int i = 0; i < 2; i++, index++) {
                u8 *sprite = ((Widget *)(bytes + UNTIL_DIGITS))[index].body;
                SetSpriteAnimationIndex(sprite + 200, pair[i] + ANIM_UNTIL_DIGIT);
                SetControlVisibility(sprite, value >= place || i == 0);
                place *= 10;
            }
            value = scene->untilDay;
        }
    }
}
