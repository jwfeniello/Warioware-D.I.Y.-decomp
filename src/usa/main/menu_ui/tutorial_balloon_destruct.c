#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

void DestructImageBuffer();
void FreeTextStringBuffer();
void DestructDisplayContainerBase();
void DestructSprite();
void DestructDisplayContainer();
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
