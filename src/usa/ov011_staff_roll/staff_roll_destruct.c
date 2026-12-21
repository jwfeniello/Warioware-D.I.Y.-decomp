#include "wwdiy/staff_roll.h"

void *DestructActiveMessage(void *);
void *DestructDisplayContainer(void *);
/* The vtables (see the constructor, ConstructRecordListScene). */
extern int target_021e5bd4;
extern int vtable_CStaff_021e5e98;
extern int vtable_CStaff;
extern int vtable_CStaff_021e5f68;
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, int, int, void *);
void FreeStaffRollResources(StaffRoll *);

#define TILEMAP_SIZE 0x14

/* The destructor of CStaff: frees the loaded files, then destroys the
 * members in the reverse order of the constructor and the scene base. */
StaffRoll *DestructStaffRoll(StaffRoll *scene) {
    scene->base.vtable = &vtable_CStaff_021e5e98;
    scene->virtualBaseVtable = &vtable_CStaff_021e5f68;
    scene->base.control.vtable = &vtable_CStaff;
    FreeStaffRollResources(scene);
    DestructSoundPlayer(scene->sounds[1]);
    DestructSoundPlayer(scene->sounds[0]);
    DestructActiveMessage(&scene->captions[1]);
    DestructActiveMessage(&scene->captions[0]);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    __cxa_vec_cleanup(scene->pauseSprites, STAFF_PAUSE_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->pauseList);
    __cxa_vec_cleanup(scene->boardObjects, 8, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->boardObjectList);
    __cxa_vec_cleanup(scene->stageSprites, STAFF_STAGE_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->stageList);
    __cxa_vec_cleanup(scene->digits, STAFF_DIGITS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->digitList);
    __cxa_vec_cleanup(scene->trailSprites, STAFF_TRAILS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->trailList);
    __cxa_vec_cleanup(scene->fallerSprites, STAFF_FALLERS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->fallerList);
    __cxa_vec_cleanup(scene->sparks, STAFF_SPARKS + STAFF_PARTICLES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->effectList);
    __cxa_vec_cleanup(scene->targetSprites, STAFF_TARGET_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->targetList);
    __cxa_vec_cleanup(&scene->pauseButton, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->pauseButtonList);
    __cxa_vec_cleanup(scene->boardOn, STAFF_COLORS, TILEMAP_SIZE, DestructTilemap);
    __cxa_vec_cleanup(scene->boardOff, STAFF_COLORS, TILEMAP_SIZE, DestructTilemap);
    DestructSceneBase(scene, &target_021e5bd4);
    return scene;
}

/* The deleting destructor: the same, then frees the scene. */
StaffRoll *DestructStaffRollDeleting(StaffRoll *scene) {
    scene->base.vtable = &vtable_CStaff_021e5e98;
    scene->virtualBaseVtable = &vtable_CStaff_021e5f68;
    scene->base.control.vtable = &vtable_CStaff;
    FreeStaffRollResources(scene);
    DestructSoundPlayer(scene->sounds[1]);
    DestructSoundPlayer(scene->sounds[0]);
    DestructActiveMessage(&scene->captions[1]);
    DestructActiveMessage(&scene->captions[0]);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    __cxa_vec_cleanup(scene->pauseSprites, STAFF_PAUSE_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->pauseList);
    __cxa_vec_cleanup(scene->boardObjects, 8, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->boardObjectList);
    __cxa_vec_cleanup(scene->stageSprites, STAFF_STAGE_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->stageList);
    __cxa_vec_cleanup(scene->digits, STAFF_DIGITS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->digitList);
    __cxa_vec_cleanup(scene->trailSprites, STAFF_TRAILS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->trailList);
    __cxa_vec_cleanup(scene->fallerSprites, STAFF_FALLERS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->fallerList);
    __cxa_vec_cleanup(scene->sparks, STAFF_SPARKS + STAFF_PARTICLES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->effectList);
    __cxa_vec_cleanup(scene->targetSprites, STAFF_TARGET_SPRITES, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->targetList);
    __cxa_vec_cleanup(&scene->pauseButton, 1, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&scene->pauseButtonList);
    __cxa_vec_cleanup(scene->boardOn, STAFF_COLORS, TILEMAP_SIZE, DestructTilemap);
    __cxa_vec_cleanup(scene->boardOff, STAFF_COLORS, TILEMAP_SIZE, DestructTilemap);
    DestructSceneBase(scene, &target_021e5bd4);
    OperatorDelete_02002878(scene);
    return scene;
}
