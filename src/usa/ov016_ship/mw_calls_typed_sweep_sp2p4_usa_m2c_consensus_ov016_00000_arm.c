/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShipScreen ov016_021de828_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteShipScreen ov016_021deab4_usa_m2c_consensus_sweep_sp2p4_byte
#define __cxa_vec_cleanup target_020b6020
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define ReleaseShipScreenResources target_021e0340
#define DestructKeyboard target_0203aa6c
#define DestructCase target_0204094c
#define DestructEventProc target_02046c20
#define vtable_CShip target_021e5abc
#define vtable_CShip_021e5b2c target_021e5b2c
#define DestructSavingWindow target_0203a420
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef int s32;

s32 ** DestructDisplayContainer(void *);
s32 ** DestructKeyboard(void *);
s32 ** DestructCase(void *);
s32 ** DestructEventProc(void *);
/* The vtables: the scene's (vtable_CShip_021e5a5c), its virtual base's
 * (021e5b2c) and its control's at +0x38 (021e5abc); 021e55fc is passed to
 * the scene base's constructor and destructor. */
extern s32 target_021e55fc;
extern s32 target_021e5a5c;
extern s32 vtable_CShip;
extern s32 vtable_CShip_021e5b2c;
s32 DestructSoundPlayer(void *);
s32 DestructMotion(void *);
s32 DestructSprite(void *);
s32 DestructSavingWindow(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, s32, s32, void *);
void ReleaseShipScreenResources(void *);

/* The ship screen's destructor (vtable slot 0): restores the vtables,
 * releases the loaded resources (ReleaseShipScreenResources) and destroys
 * the members in reverse order, then the scene base. */
void * DestructShipScreen(ShipScreen *ship) {
    ship->base.vtable = &target_021e5a5c;
    *(s32 **)((char *)ship + SHIP_VIRTUAL_BASE) = &vtable_CShip_021e5b2c;
    ship->base.control.vtable = &vtable_CShip;
    ReleaseShipScreenResources(ship);
    DestructKeyboard(&ship->keyboard);
    DestructEventProc(&ship->scriptPanel);
    DestructSoundPlayer(&ship->fade.sound);
    DestructMotion(&ship->fade.motion);
    DestructSavingWindow(&ship->savingWindow);
    __cxa_vec_cleanup(&ship->caseSprites, SHIP_CASE_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructCase(&ship->packageCase);
    __cxa_vec_cleanup(&ship->saved, SHIP_SAVED_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->savedList);
    DestructSoundPlayer(&ship->timer.sound);
    DestructMotion(&ship->timer.motion);
    __cxa_vec_cleanup(&ship->truck, SHIP_TRUCK_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->truckList);
    __cxa_vec_cleanup(&ship->sprite8B30, 1, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->list8A58);
    __cxa_vec_cleanup(&ship->conveyor, SHIP_CONVEYOR_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->conveyorList);
    __cxa_vec_cleanup(&ship->finale, SHIP_FINALE_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->finaleList);
    __cxa_vec_cleanup(&ship->preview, SHIP_PREVIEW_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->previewList);
    __cxa_vec_cleanup(&ship->navButtons, SHIP_NAV_BUTTONS, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->navList);
    __cxa_vec_cleanup(&ship->locks, SHIP_LOCK_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->lockList);
    __cxa_vec_cleanup(&ship->logos, SHIP_LOGO_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->logoList);
    __cxa_vec_cleanup(&ship->shapes, SHIP_SHAPE_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->shapeList);
    __cxa_vec_cleanup(&ship->colors, SHIP_COLOR_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->colorList);
    DestructTilemap(&ship->windowTilemap);
    __cxa_vec_cleanup(&ship->tilemaps, SHIP_TILEMAPS, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(&ship->helpImage);
    DestructImageBuffer(&ship->windowImage);
    DestructSceneBase(ship, &target_021e55fc);
    return ship;
}

/* The deleting destructor (vtable slot 1): the same, then frees the
 * object. */
void * DeleteShipScreen(ShipScreen *ship) {
    ship->base.vtable = &target_021e5a5c;
    *(s32 **)((char *)ship + SHIP_VIRTUAL_BASE) = &vtable_CShip_021e5b2c;
    ship->base.control.vtable = &vtable_CShip;
    ReleaseShipScreenResources(ship);
    DestructKeyboard(&ship->keyboard);
    DestructEventProc(&ship->scriptPanel);
    DestructSoundPlayer(&ship->fade.sound);
    DestructMotion(&ship->fade.motion);
    DestructSavingWindow(&ship->savingWindow);
    __cxa_vec_cleanup(&ship->caseSprites, SHIP_CASE_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructCase(&ship->packageCase);
    __cxa_vec_cleanup(&ship->saved, SHIP_SAVED_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->savedList);
    DestructSoundPlayer(&ship->timer.sound);
    DestructMotion(&ship->timer.motion);
    __cxa_vec_cleanup(&ship->truck, SHIP_TRUCK_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->truckList);
    __cxa_vec_cleanup(&ship->sprite8B30, 1, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->list8A58);
    __cxa_vec_cleanup(&ship->conveyor, SHIP_CONVEYOR_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->conveyorList);
    __cxa_vec_cleanup(&ship->finale, SHIP_FINALE_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->finaleList);
    __cxa_vec_cleanup(&ship->preview, SHIP_PREVIEW_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->previewList);
    __cxa_vec_cleanup(&ship->navButtons, SHIP_NAV_BUTTONS, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->navList);
    __cxa_vec_cleanup(&ship->locks, SHIP_LOCK_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->lockList);
    __cxa_vec_cleanup(&ship->logos, SHIP_LOGO_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->logoList);
    __cxa_vec_cleanup(&ship->shapes, SHIP_SHAPE_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->shapeList);
    __cxa_vec_cleanup(&ship->colors, SHIP_COLOR_SPRITES, SHIP_SPRITE_SIZE, DestructSprite);
    DestructDisplayContainer(&ship->colorList);
    DestructTilemap(&ship->windowTilemap);
    __cxa_vec_cleanup(&ship->tilemaps, SHIP_TILEMAPS, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(&ship->helpImage);
    DestructImageBuffer(&ship->windowImage);
    DestructSceneBase(ship, &target_021e55fc);
    OperatorDelete_02002878(ship);
    return ship;
}

