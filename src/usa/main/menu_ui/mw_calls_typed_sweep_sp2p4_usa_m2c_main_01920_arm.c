/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructTutorialBalloon main_02043f0c_usa_m2c_sweep_sp2p4_byte
#define DeleteTutorialBalloon main_02043fe8_usa_m2c_sweep_sp2p4_byte
#define DestructSprite target_02012898
#define DestructImageBuffer target_01ff81fc
#define DestructDisplayContainer target_02012908
#define __cxa_vec_cleanup target_020b6020
#define FreeTextStringBuffer target_0200c05c
#define DestructDisplayContainerBase target_02011b80
#define ReleaseTutorialBalloon target_02044530
#define gTutorialBalloonVtable target_020c2164
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/menu_ui.h"

void DestructImageBuffer();
void OperatorDelete_02002878();
void FreeTextStringBuffer();
void DestructDisplayContainerBase();
void DestructSprite();
void DestructDisplayContainer();
void ReleaseTutorialBalloon();
void __cxa_vec_cleanup();
extern int gTutorialBalloonVtable;        /* CTutorialBalloon's vtable */

/* Destroys the tutorial balloon (CTutorialBalloon): releases what it
 * loaded, then its members in reverse order of construction. */
TutorialBalloon *DestructTutorialBalloon(TutorialBalloon *balloon) {
    balloon->list.vtable = &gTutorialBalloonVtable;
    ReleaseTutorialBalloon();
    FreeTextStringBuffer(&balloon->text);
    __cxa_vec_cleanup(balloon->spritesF18, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&balloon->groupE40);
    __cxa_vec_cleanup(balloon->pointerSprites, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&balloon->pointer);
    DestructSprite(&balloon->sprite918);
    DestructSprite(&balloon->nextIcon);
    DestructSprite(&balloon->body);
    DestructDisplayContainer(&balloon->balloon);
    DestructSprite(&balloon->rightSpeaker);
    DestructSprite(&balloon->leftSpeaker);
    DestructDisplayContainer(&balloon->panel);
    DestructImageBuffer(&balloon->image150);
    DestructImageBuffer(&balloon->image128);
    DestructImageBuffer(&balloon->image);
    DestructImageBuffer(&balloon->blankImage);
    DestructDisplayContainerBase(balloon);
    return balloon;
}

/* The same, and frees the balloon (the deleting destructor). */
TutorialBalloon *DeleteTutorialBalloon(TutorialBalloon *balloon) {
    balloon->list.vtable = &gTutorialBalloonVtable;
    ReleaseTutorialBalloon();
    FreeTextStringBuffer(&balloon->text);
    __cxa_vec_cleanup(balloon->spritesF18, 3, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&balloon->groupE40);
    __cxa_vec_cleanup(balloon->pointerSprites, 2, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&balloon->pointer);
    DestructSprite(&balloon->sprite918);
    DestructSprite(&balloon->nextIcon);
    DestructSprite(&balloon->body);
    DestructDisplayContainer(&balloon->balloon);
    DestructSprite(&balloon->rightSpeaker);
    DestructSprite(&balloon->leftSpeaker);
    DestructDisplayContainer(&balloon->panel);
    DestructImageBuffer(&balloon->image150);
    DestructImageBuffer(&balloon->image128);
    DestructImageBuffer(&balloon->image);
    DestructImageBuffer(&balloon->blankImage);
    DestructDisplayContainerBase(balloon);
    OperatorDelete_02002878(balloon);
    return balloon;
}
