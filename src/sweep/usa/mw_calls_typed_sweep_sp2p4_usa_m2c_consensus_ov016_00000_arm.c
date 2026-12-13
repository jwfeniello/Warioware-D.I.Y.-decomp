/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShipScreen ov016_021de828_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteShipScreen ov016_021deab4_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define ReleaseShipScreenResources target_021e0340
#define DestructMenuWidget target_0203aa6c
#define DestructCase target_0204094c
#define DestructTextPanel target_02046c20
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
M2C_UNK ** DestructMenuWidget(M2C_UNK **);
M2C_UNK ** DestructCase(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
/* The vtables: the scene's (data_ov016_021e5a5c), its virtual base's
 * (021e5b2c) and its control's at +0x38 (021e5abc); 021e55fc is passed to
 * the scene base's constructor and destructor. */
extern M2C_UNK target_021e55fc;
extern M2C_UNK target_021e5a5c;
extern M2C_UNK target_021e5abc;
extern M2C_UNK target_021e5b2c;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseShipScreenResources(void *);

/* The scene is addressed as bytes (ship + SHIP_OFFSET(field)), as in the
 * matched source: member access schedules some of the calls' arguments
 * differently. */
/* The ship screen's destructor (vtable slot 0): restores the vtables,
 * releases the loaded resources (ReleaseShipScreenResources) and destroys
 * the members in reverse order, then the scene base. */
void * DestructShipScreen(void *ship) {
    M2C_FIELD(ship, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(ship, M2C_UNK **, SHIP_VIRTUAL_BASE) = &target_021e5b2c;
    M2C_FIELD(ship, M2C_UNK **, 0x38) = &target_021e5abc;
    ReleaseShipScreenResources(ship);
    DestructMenuWidget(((void *)ship) + SHIP_OFFSET(keyboard));
    DestructTextPanel(((void *)ship) + SHIP_OFFSET(scriptPanel));
    DestroySoundHandle(((void *)ship) + SHIP_OFFSET(fade.sound));
    DestroyMemberAt20(((void *)ship) + SHIP_OFFSET(fade.motion));
    DestructWidget_0203a420(((void *)ship) + SHIP_OFFSET(savingWindow));
    DestroyArray(((void *)ship) + SHIP_OFFSET(caseSprites), SHIP_CASE_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructCase(((void *)ship) + SHIP_OFFSET(packageCase));
    DestroyArray(((void *)ship) + SHIP_OFFSET(saved), SHIP_SAVED_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(savedList));
    DestroySoundHandle(((void *)ship) + SHIP_OFFSET(timer.sound));
    DestroyMemberAt20(((void *)ship) + SHIP_OFFSET(timer.motion));
    DestroyArray(((void *)ship) + SHIP_OFFSET(truck), SHIP_TRUCK_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(truckList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(sprite8B30), 1, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(list8A58));
    DestroyArray(((void *)ship) + SHIP_OFFSET(conveyor), SHIP_CONVEYOR_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(conveyorList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(finale), SHIP_FINALE_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(finaleList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(preview), SHIP_PREVIEW_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(previewList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(navButtons), SHIP_NAV_BUTTONS, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(navList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(locks), SHIP_LOCK_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(lockList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(logos), SHIP_LOGO_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(logoList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(shapes), SHIP_SHAPE_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(shapeList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(colors), SHIP_COLOR_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(colorList));
    DestructTilemap(((void *)ship) + SHIP_OFFSET(windowTilemap));
    DestroyArray(((void *)ship) + SHIP_OFFSET(tilemaps), SHIP_TILEMAPS, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(((void *)ship) + SHIP_OFFSET(helpImage));
    DestructImageBuffer(((void *)ship) + SHIP_OFFSET(windowImage));
    DestructSceneBase(ship, &target_021e55fc);
    return ship;
}

/* The deleting destructor (vtable slot 1): the same, then frees the
 * object. */
void * DeleteShipScreen(void *ship) {
    M2C_FIELD(ship, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(ship, M2C_UNK **, SHIP_VIRTUAL_BASE) = &target_021e5b2c;
    M2C_FIELD(ship, M2C_UNK **, 0x38) = &target_021e5abc;
    ReleaseShipScreenResources(ship);
    DestructMenuWidget(((void *)ship) + SHIP_OFFSET(keyboard));
    DestructTextPanel(((void *)ship) + SHIP_OFFSET(scriptPanel));
    DestroySoundHandle(((void *)ship) + SHIP_OFFSET(fade.sound));
    DestroyMemberAt20(((void *)ship) + SHIP_OFFSET(fade.motion));
    DestructWidget_0203a420(((void *)ship) + SHIP_OFFSET(savingWindow));
    DestroyArray(((void *)ship) + SHIP_OFFSET(caseSprites), SHIP_CASE_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructCase(((void *)ship) + SHIP_OFFSET(packageCase));
    DestroyArray(((void *)ship) + SHIP_OFFSET(saved), SHIP_SAVED_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(savedList));
    DestroySoundHandle(((void *)ship) + SHIP_OFFSET(timer.sound));
    DestroyMemberAt20(((void *)ship) + SHIP_OFFSET(timer.motion));
    DestroyArray(((void *)ship) + SHIP_OFFSET(truck), SHIP_TRUCK_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(truckList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(sprite8B30), 1, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(list8A58));
    DestroyArray(((void *)ship) + SHIP_OFFSET(conveyor), SHIP_CONVEYOR_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(conveyorList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(finale), SHIP_FINALE_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(finaleList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(preview), SHIP_PREVIEW_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(previewList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(navButtons), SHIP_NAV_BUTTONS, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(navList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(locks), SHIP_LOCK_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(lockList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(logos), SHIP_LOGO_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(logoList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(shapes), SHIP_SHAPE_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(shapeList));
    DestroyArray(((void *)ship) + SHIP_OFFSET(colors), SHIP_COLOR_SPRITES, SHIP_SPRITE_SIZE, DestructWidget_02012898);
    DestructWidgetList_02012908(((void *)ship) + SHIP_OFFSET(colorList));
    DestructTilemap(((void *)ship) + SHIP_OFFSET(windowTilemap));
    DestroyArray(((void *)ship) + SHIP_OFFSET(tilemaps), SHIP_TILEMAPS, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(((void *)ship) + SHIP_OFFSET(helpImage));
    DestructImageBuffer(((void *)ship) + SHIP_OFFSET(windowImage));
    DestructSceneBase(ship, &target_021e55fc);
    OperatorDelete_02002878(ship);
    return ship;
}

