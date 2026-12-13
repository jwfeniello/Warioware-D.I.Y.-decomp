/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructStaffRoll ov011_021de864_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructStaffRollDeleting ov011_021dea74_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructDisplayContainer target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestructActiveMessage target_02012838
#define DestructTilemap target_02008c44
#define DestroyMemberAt20 target_0200cd04
#define DestructSceneBase target_0203553c
#define FreeStaffRollResources target_021e0324
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/staff_roll.h"

void *DestructActiveMessage(void *);
void *DestructDisplayContainer(void *);
/* The vtables (see the constructor, ConstructRecordListScene). */
extern int target_021e5bd4;
extern int target_021e5e98;
extern int target_021e5ef8;
extern int target_021e5f68;
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, int, int, void *);
void FreeStaffRollResources(StaffRoll *);

#define TILEMAP_SIZE 0x14

/* The destructor of CStaff: frees the loaded files, then destroys the
 * members in the reverse order of the constructor and the scene base. */
StaffRoll *DestructStaffRoll(StaffRoll *scene) {
    scene->base.vtable = &target_021e5e98;
    scene->virtualBaseVtable = &target_021e5f68;
    scene->base.control.vtable = &target_021e5ef8;
    FreeStaffRollResources(scene);
    DestroySoundHandle(scene->sounds[1]);
    DestroySoundHandle(scene->sounds[0]);
    DestructActiveMessage(&scene->captions[1]);
    DestructActiveMessage(&scene->captions[0]);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestroyArray(scene->pauseSprites, STAFF_PAUSE_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->pauseList);
    DestroyArray(scene->boardObjects, 8, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->boardObjectList);
    DestroyArray(scene->stageSprites, STAFF_STAGE_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->stageList);
    DestroyArray(scene->digits, STAFF_DIGITS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->digitList);
    DestroyArray(scene->trailSprites, STAFF_TRAILS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->trailList);
    DestroyArray(scene->fallerSprites, STAFF_FALLERS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->fallerList);
    DestroyArray(scene->sparks, STAFF_SPARKS + STAFF_PARTICLES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->effectList);
    DestroyArray(scene->targetSprites, STAFF_TARGET_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->targetList);
    DestroyArray(&scene->pauseButton, 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->pauseButtonList);
    DestroyArray(scene->boardOn, STAFF_COLORS, TILEMAP_SIZE, DestructTilemap);
    DestroyArray(scene->boardOff, STAFF_COLORS, TILEMAP_SIZE, DestructTilemap);
    DestructSceneBase(scene, &target_021e5bd4);
    return scene;
}

/* The deleting destructor: the same, then frees the scene. */
StaffRoll *DestructStaffRollDeleting(StaffRoll *scene) {
    scene->base.vtable = &target_021e5e98;
    scene->virtualBaseVtable = &target_021e5f68;
    scene->base.control.vtable = &target_021e5ef8;
    FreeStaffRollResources(scene);
    DestroySoundHandle(scene->sounds[1]);
    DestroySoundHandle(scene->sounds[0]);
    DestructActiveMessage(&scene->captions[1]);
    DestructActiveMessage(&scene->captions[0]);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestroyArray(scene->pauseSprites, STAFF_PAUSE_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->pauseList);
    DestroyArray(scene->boardObjects, 8, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->boardObjectList);
    DestroyArray(scene->stageSprites, STAFF_STAGE_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->stageList);
    DestroyArray(scene->digits, STAFF_DIGITS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->digitList);
    DestroyArray(scene->trailSprites, STAFF_TRAILS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->trailList);
    DestroyArray(scene->fallerSprites, STAFF_FALLERS, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->fallerList);
    DestroyArray(scene->sparks, STAFF_SPARKS + STAFF_PARTICLES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->effectList);
    DestroyArray(scene->targetSprites, STAFF_TARGET_SPRITES, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->targetList);
    DestroyArray(&scene->pauseButton, 1, sizeof(MenuSprite), DestructWidget_02012898);
    DestructDisplayContainer(&scene->pauseButtonList);
    DestroyArray(scene->boardOn, STAFF_COLORS, TILEMAP_SIZE, DestructTilemap);
    DestroyArray(scene->boardOff, STAFF_COLORS, TILEMAP_SIZE, DestructTilemap);
    DestructSceneBase(scene, &target_021e5bd4);
    OperatorDelete_02002878(scene);
    return scene;
}
