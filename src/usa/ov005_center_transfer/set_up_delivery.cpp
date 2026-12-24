#include "wwdiy/center_exchange.h"
typedef unsigned char u8;

/* The page's routines as the member functions of the scene that they are; its
 * control base (at 0x38) is what the callbacks are called on. */
struct CenterBase {
    unsigned char data[0x38];
};
struct CenterControl {
    int entry;
};
typedef void (CenterControl::*ControlStep)();
struct CenterSteps : CenterBase, CenterControl {
    void StepDeliveryRight();
    void StepDeliveryLeft();
};
typedef void (CenterSteps::*PageStep)();

extern "C" {
extern ControlStep gNoCallback;
extern CenterDelivery gCenterDeliveries[];
int IsScreenShown(CenterScene *);
int IsDeliveryLeftward(CenterScene *); /* right to left */
void PlaySoundEffect(void *, int);
void UpdateSpriteImageMatrix(void *);
void SetSpriteAnimationIndex(void *, int);
void SetControlVisibility(void *, int);
void SetTopScreen(CenterScene *, int);
void StartCenterFadeIn(CenterScene *, ControlStep next);
}

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gCenterSteps); these are its entries 613 and 617. Each has a function
 * here; the arrays stand for the other functions' literals. */
#pragma always_inline on
static int sOtherLiterals1[613][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static inline PageStep GetStepRight() { return &CenterSteps::StepDeliveryRight; }
static int sOtherLiterals2[3][2] = {1};
static int (*OtherLiterals2())[2] { return sOtherLiterals2; }
static inline PageStep GetStepLeft() { return &CenterSteps::StepDeliveryLeft; }
#define CONTROL_STEP(field) (*(ControlStep *)&(field))

/* MenuSprite.flags and the end of MenuSprite.image. */
struct SpriteFlagBits {
    u8 low : 3, shown : 1, high : 4;
};
struct SpriteImageBits {
    u8 before[0xc];
    int scaleX, scaleY; /* 20.12 */
    u8 pad14[3];
    u8 mirrored : 1, rest : 7;
};
#define SCALE_ONE 0x1000

static inline bool IsShown(MenuSprite *sprite) { return ((SpriteFlagBits *)&sprite->flags)->shown; }
static inline void SetPosition(MenuSprite *sprite, short x, short y) {
    sprite->x = x;
    sprite->y = y;
}
static inline void SetMirrored(MenuSprite *sprite, bool mirrored) {
    SpriteImageBits *image = (SpriteImageBits *)sprite->image;
    image->mirrored = mirrored;
    image->scaleX = mirrored ? -SCALE_ONE : SCALE_ONE;
    image->scaleY = SCALE_ONE;
    UpdateSpriteImageMatrix(image);
}

#define TOP_SPRITES 7
#define CARRIER_START_X (-50)
#define CARRIER_START (-30 * CENTER_DELIVERY_PIXEL)
#define BOXES_X 296 /* off the screen, on the right */
#define SCREEN_RIGHT 255

/* Places the picture of the delivery chosen (gCenterDeliveries): the screen,
 * the carrier at the left edge, mirrored as needed, the pile of boxes and the
 * sound; the top list's step walks the carrier. Run behind a dark screen
 * (SetUpDeliveryStep), it also hides the Center's own sprites but the signal,
 * remembers which were shown, and fades in; run while the screen is shown, it
 * only changes the route. */
extern "C" void SetUpDelivery(CenterScene *scene) {
    CenterDelivery *delivery = &gCenterDeliveries[scene->deliveryRoute];
    bool fromDark = !IsScreenShown(scene);
    CONTROL_STEP(scene->control28480.step) =
        IsDeliveryLeftward(scene) ? (ControlStep)GetStepLeft() : (ControlStep)GetStepRight();
    if (fromDark) {
        SetTopScreen(scene, delivery->topScreen);
        SetControlVisibility(&scene->packageCase, 0);
        for (int i = 0; i < TOP_SPRITES; i++) {
            MenuSprite *sprite = &scene->topSprites[i];
            scene->topSpriteShown[i] = IsShown(sprite);
            SetControlVisibility(sprite, 0);
        }
        SetControlVisibility(&scene->topSprites[CENTER_TOP_SIGNAL], 1);
    }

    MenuSprite *carrier = &scene->topSprites[CENTER_TOP_CARRIER];
    bool loaded = scene->deliveryReturns && scene->deliveryLoaded;
    int animation = delivery->animation;
    if (animation == delivery->loadedAnimation || delivery->loadedAnimation < 0)
        loaded = false;
    if (loaded && delivery->loadedAnimation >= 0)
        animation = delivery->loadedAnimation;
    SetControlVisibility(carrier, 1);
    SetSpriteAnimationIndex(carrier->image, animation);
    SetPosition(carrier, CARRIER_START_X, delivery->y);
    /* on the way back it looks the other way, unless it has a picture with
     * the product in hand */
    bool mirrored = scene->deliveryReturns && !loaded;
    if (delivery->mirrored)
        mirrored = !mirrored;
    SetMirrored(carrier, mirrored);
    scene->carrierX = CARRIER_START;

    if (!scene->deliveryReturns && delivery->boxesAnimation >= 0) {
        MenuSprite *boxes = &scene->topSprites[CENTER_TOP_BOXES];
        int x = BOXES_X;
        if (delivery->incoming)
            x = SCREEN_RIGHT - x;
        SetControlVisibility(boxes, 1);
        SetSpriteAnimationIndex(boxes->image, delivery->boxesAnimation);
        boxes->x = x;
    } else if (scene->deliveryReturns && delivery->boxesAnimation >= 0) {
        SetControlVisibility(&scene->topSprites[CENTER_TOP_BOXES], 1);
    }
    if (fromDark)
        StartCenterFadeIn(scene, gNoCallback);
    if (delivery->sound >= 0)
        PlaySoundEffect(scene->soundB, delivery->sound);
}
