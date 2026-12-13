/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructShipScreen ov016_021de4e0_usa_m2c_stackargs_control_sweep_sp2p4_init_chain_54
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructImageBuffer target_01ff81c4
#define ConstructTilemap target_02008c18
#define ConstructWidget_0200dcd0 target_0200dcd0
#define DestructTilemap target_02008c44
#define ConstructListControl target_02011f90
#define ConstructSceneBase target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructCaseBase target_02040814
#define ConstructEventProc target_02046ad8
#define ConstructResourceHandle target_0200138c
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK ** ConstructWidget_0200dcd0(M2C_UNK **);
/* The vtables: the scene's (data_ov016_021e5a5c), its virtual base's
 * (021e5b2c) and its control's at +0x38 (021e5abc); 021e55fc is passed to
 * the scene base's constructor and destructor. */
extern M2C_UNK target_021e55fc;
extern M2C_UNK target_021e5a5c;
extern M2C_UNK target_021e5abc;
extern M2C_UNK target_021e5b2c;
s32 DestructWidget_02012898(void *);
void * DestructTilemap(void *);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * ConstructListControl(void *);
void * ConstructSceneBase(void *, void *);
void * ConstructPromptSprite(void *);
void * ConstructKeyboard(void *);
void * ConstructCaseBase(void *);
void * ConstructEventProc(void *);
void ConstructImageBuffer(void *);
void ConstructResourceHandle(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

/* The scene is addressed as bytes (ship + SHIP_OFFSET(field)), as in the
 * matched source: member access schedules some of the calls' arguments
 * differently. */
/* The ship screen's constructor (ShipScreen in wwdiy/ship_screen.h): the
 * virtual base, the scene base, the vtables, then every member in order;
 * the sprite files, the creation, the page and the choices start at 0, the
 * zoom at 1.0 with a step of 0x200. */
void * ConstructShipScreen(void *ship) {
    void *destruct;

    ConstructResourceHandle(ship + SHIP_VIRTUAL_BASE);
    ConstructSceneBase(ship, &target_021e55fc);
    M2C_FIELD(ship, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(ship, M2C_UNK **, SHIP_VIRTUAL_BASE) = &target_021e5b2c;
    M2C_FIELD(ship, M2C_UNK **, 0x38) = &target_021e5abc;
    ConstructImageBuffer(ship + SHIP_OFFSET(windowImage));
    ConstructImageBuffer(ship + SHIP_OFFSET(helpImage));
    destruct = DestructTilemap;
    ConstructArrayElements(ship + SHIP_OFFSET(tilemaps), SHIP_TILEMAPS, sizeof(BgLayer), ConstructTilemap, destruct);
    ConstructTilemap(ship + SHIP_OFFSET(windowTilemap));
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(colorList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(colors), SHIP_COLOR_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(shapeList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(shapes), SHIP_SHAPE_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(logoList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(logos), SHIP_LOGO_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(lockList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(locks), SHIP_LOCK_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(navList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(navButtons), SHIP_NAV_BUTTONS, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(previewList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(preview), SHIP_PREVIEW_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(finaleList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(finale), SHIP_FINALE_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(conveyorList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(conveyor), SHIP_CONVEYOR_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(list8A58));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(sprite8B30), 1, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(truckList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(truck), SHIP_TRUCK_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructWidget_0200dcd0(ship + SHIP_OFFSET(timer));
    ConstructMenuControlBaseB(ship + SHIP_OFFSET(savedList));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(saved), SHIP_SAVED_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructCaseBase(ship + SHIP_OFFSET(packageCase));
    destruct = DestructWidget_02012898;
    ConstructArrayElements(ship + SHIP_OFFSET(caseSprites), SHIP_CASE_SPRITES, SHIP_SPRITE_SIZE, ConstructWidgetList_02011758, destruct);
    ConstructPromptSprite(ship + SHIP_OFFSET(savingWindow));
    ConstructListControl(ship + SHIP_OFFSET(fade));
    ConstructEventProc(ship + SHIP_OFFSET(scriptPanel));
    ConstructKeyboard(ship + SHIP_OFFSET(keyboard));
    M2C_FIELD(ship, s8 *, SHIP_OFFSET(saveDone)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(lock)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(logoStyle)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(logoColor)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(shape)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(color)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(nextPage)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(page)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(creation)) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(sprites[1].files[1])) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(sprites[1].files[0])) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(sprites[0].files[1])) = M2C_FIELD(ship, s32 *, SHIP_OFFSET(sprites[0].files[0])) = 0;
    M2C_FIELD(ship, s32 *, SHIP_OFFSET(zoomTarget)) = 0x1000;
    M2C_FIELD(ship, s32 *, SHIP_OFFSET(zoom)) = 0x1000;
    M2C_FIELD(ship, s32 *, SHIP_OFFSET(zoomStep)) = 0x200;
    return ship;
}

