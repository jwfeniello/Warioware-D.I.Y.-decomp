/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructShipScreen ov016_021de4e0_usa_m2c_stackargs_composed
#define ConstructImageBuffer target_01ff81c4
#define ConstructTilemap target_02008c18
#define ConstructArrayElements target_020b5f70
#define ConstructDisplayObjectB target_0200dcd0
#define vtable_CShip target_021e5abc
#define vtable_CShip_021e5b2c target_021e5b2c
#define DestructSprite target_02012898
#define DestructTilemap target_02008c44
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define ConstructDisplayFade target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructSavingWindow target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructCaseBase target_02040814
#define ConstructEventProc target_02046ad8
#define ConstructTask target_0200138c
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef int s32;

s32 ** ConstructDisplayObjectB();
/* The vtables: the scene's (vtable_CShip_021e5a5c), its virtual base's
 * (021e5b2c) and its control's at +0x38 (021e5abc); 021e55fc is passed to
 * the scene base's constructor and destructor. */
extern s32 target_021e55fc;
extern s32 target_021e5a5c;
extern s32 vtable_CShip;
extern s32 vtable_CShip_021e5b2c;
s32 DestructSprite();
void * DestructTilemap();
void * ConstructDisplayContainerB();
void * ConstructSpriteB();
void * ConstructDisplayFade();
void * ConstructSceneBase();
void * ConstructSavingWindow();
void * ConstructKeyboard();
void * ConstructCaseBase();
void * ConstructEventProc();
void ConstructImageBuffer();
void ConstructTask();
void ConstructTilemap();
void ConstructArrayElements();

/* The scene is addressed as bytes (PART(field)), as in the
 * matched source: member access schedules some of the calls' arguments
 * differently. */
#define SHIP ((ShipScreen *)ship)
#define PART(member) (ship + SHIP_OFFSET(member))
/* A widget list and the sprites attached to it. */
#define CONSTRUCT_SPRITES(sprites, count) \
    destruct = DestructSprite; \
    ConstructArrayElements(PART(sprites), count, SHIP_SPRITE_SIZE, ConstructSpriteB, destruct)
#define CONSTRUCT_LIST(list, sprites, count) \
    ConstructDisplayContainerB(PART(list)); \
    CONSTRUCT_SPRITES(sprites, count)

/* The ship screen's constructor (ShipScreen in wwdiy/ship_screen.h): the
 * virtual base, the scene base, the vtables, then every member in order;
 * the sprite files, the creation, the page and the choices start at 0, the
 * zoom at 1.0 with a step of 0x200. */
void * ConstructShipScreen(void *ship) {
    void *destruct;

    ConstructTask(ship + SHIP_VIRTUAL_BASE);
    ConstructSceneBase(ship, &target_021e55fc);
    SHIP->base.vtable = &target_021e5a5c;
    *(s32 **)(ship + SHIP_VIRTUAL_BASE) = &vtable_CShip_021e5b2c;
    SHIP->base.control.vtable = &vtable_CShip;
    ConstructImageBuffer(PART(windowImage));
    ConstructImageBuffer(PART(helpImage));
    destruct = DestructTilemap;
    ConstructArrayElements(PART(tilemaps), SHIP_TILEMAPS, sizeof(BgLayer), ConstructTilemap, destruct);
    ConstructTilemap(PART(windowTilemap));
    CONSTRUCT_LIST(colorList, colors, SHIP_COLOR_SPRITES);
    CONSTRUCT_LIST(shapeList, shapes, SHIP_SHAPE_SPRITES);
    CONSTRUCT_LIST(logoList, logos, SHIP_LOGO_SPRITES);
    CONSTRUCT_LIST(lockList, locks, SHIP_LOCK_SPRITES);
    CONSTRUCT_LIST(navList, navButtons, SHIP_NAV_BUTTONS);
    CONSTRUCT_LIST(previewList, preview, SHIP_PREVIEW_SPRITES);
    CONSTRUCT_LIST(finaleList, finale, SHIP_FINALE_SPRITES);
    CONSTRUCT_LIST(conveyorList, conveyor, SHIP_CONVEYOR_SPRITES);
    CONSTRUCT_LIST(list8A58, sprite8B30, 1);
    CONSTRUCT_LIST(truckList, truck, SHIP_TRUCK_SPRITES);
    ConstructDisplayObjectB(PART(timer));
    CONSTRUCT_LIST(savedList, saved, SHIP_SAVED_SPRITES);
    ConstructCaseBase(PART(packageCase));
    CONSTRUCT_SPRITES(caseSprites, SHIP_CASE_SPRITES);
    ConstructSavingWindow(PART(savingWindow));
    ConstructDisplayFade(PART(fade));
    ConstructEventProc(PART(scriptPanel));
    ConstructKeyboard(PART(keyboard));
    SHIP->saveDone =
        SHIP->lock =
        SHIP->logoStyle =
        SHIP->logoColor =
        SHIP->shape =
        SHIP->color =
        SHIP->nextPage =
        SHIP->page =
        SHIP->creation =
        SHIP->sprites[1].files[1] =
        SHIP->sprites[1].files[0] =
        SHIP->sprites[0].files[1] =
        SHIP->sprites[0].files[0] = 0;
    SHIP->zoomTarget = 0x1000;
    SHIP->zoom = 0x1000;
    SHIP->zoomStep = 0x200;
    return ship;
}

