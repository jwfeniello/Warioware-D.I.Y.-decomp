/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructTutorialBalloon main_02043d54_usa_ConstructPanel
#define ConstructSpriteB target_02011758
#define ConstructImageBuffer target_01ff81c4
#define ConstructDisplayContainerB target_0200feb4
#define DestructSprite target_02012898
#define ConstructArrayElements target_020b5f70
#define gTutorialBalloonVtable target_020c2164
#define InitTextStringBuffer target_0200c034
#define ConstructDisplayContainer target_0200fe84
/* NAMES END */
#include "wwdiy/menu_ui.h"

#define BALLOON_NO_TAG 24 /* command.kind, one past the last BalloonTag */

extern "C" {
extern unsigned char DestructSprite[];
extern unsigned char gTutorialBalloonVtable[]; /* the class's vtable (16CTutorialBalloon) */
void ConstructImageBuffer(CanvasSurface *);
void InitTextStringBuffer(MenuTextBuffer *);
void ConstructDisplayContainer(MenuList *);  /* for a base class */
void ConstructDisplayContainerB(MenuList *); /* for a member */
void ConstructSpriteB(MenuSprite *);
void ConstructArrayElements(void *, int count, int size, void *construct, void *destruct);
}

/* Constructs the tutorial balloon (CTutorialBalloon, SceneBase.panel): the
 * speakers, the balloon with its text and the pointer, idle and without a
 * message: no entry, one frame between characters, full width, text
 * colour 8, the left speaker, all BalloonBits clear. */
extern "C" TutorialBalloon *ConstructTutorialBalloon(TutorialBalloon *balloon) {
    ConstructDisplayContainer(&balloon->list);
    balloon->list.vtable = gTutorialBalloonVtable;
    ConstructImageBuffer(&balloon->blankImage);
    ConstructImageBuffer(&balloon->image);
    ConstructImageBuffer(&balloon->image128);
    ConstructImageBuffer(&balloon->image150);
    ConstructDisplayContainerB(&balloon->panel);
    ConstructSpriteB(&balloon->leftSpeaker);
    ConstructSpriteB(&balloon->rightSpeaker);
    ConstructDisplayContainerB(&balloon->balloon);
    ConstructSpriteB(&balloon->body);
    ConstructSpriteB(&balloon->nextIcon);
    ConstructSpriteB(&balloon->sprite918);
    ConstructDisplayContainerB(&balloon->pointer);
    ConstructArrayElements(balloon->pointerSprites, 2, sizeof(MenuSprite),
                           (void *)ConstructSpriteB, (void *)DestructSprite);
    ConstructDisplayContainerB(&balloon->groupE40);
    ConstructArrayElements(balloon->spritesF18, 3, sizeof(MenuSprite), (void *)ConstructSpriteB,
                           (void *)DestructSprite);
    InitTextStringBuffer(&balloon->text);
    balloon->subTiles = 0;
    balloon->mainTiles = 0;
    balloon->delay = 0;
    balloon->wait = 0;
    balloon->speed = 1;
    balloon->width = 0;
    balloon->fullWidth = BALLOON_MAX_WIDTH;
    balloon->scrollFrames = 0;
    {
        /* Clears stopped, open, done, scrolling, paused and skip one by
         * one, as the retail code does, probably from bit fields. */
        unsigned char bits = balloon->flags;
        bits &= ~1;
        bits &= ~2;
        balloon->flags = bits;
        bits &= ~4;
        bits &= ~8;
        balloon->flags = bits;
        bits &= ~16;
        bits &= ~32;
        balloon->flags = bits;
    }
    balloon->entry = BALLOON_NO_ENTRY;
    balloon->nextEntry = BALLOON_NO_ENTRY;
    balloon->position = 0;
    balloon->penStartX = 2;
    balloon->penX = 2;
    balloon->penY = 0;
    balloon->color = 8;
    balloon->speaker = BALLOON_SPEAKER_LEFT;
    for (int i = 0; i < 2; ++i)
        balloon->speakerFrames[i] = 0;
    balloon->talkTimer = 0;
    *(short *)&balloon->command.kind = BALLOON_NO_TAG;
    return balloon;
}
