/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructFactoryScene ov006_021de6f4_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteFactoryScene ov006_021de8b0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructDisplayContainer target_02012908
#define DestructSprite target_02012898
#define DestroyArray target_020b6020
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestructTilemap target_02008c44
#define DestructMicInput target_02018530
#define DestructKeyboard target_0203aa6c
#define vtable_CFactory_021e1bb8 target_021e1bb8
#define vtable_CFactory target_021e1c18
#define vtable_CFactory_021e1c88 target_021e1c88
#define DestructSavingWindow target_0203a420
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define ReleaseFactoryResources target_021df3d4
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/factory_settings.h"

void *DestructDisplayContainer(void *);
void *DestructMicInput(FactoryMicInput *);
void *DestructKeyboard(Keyboard *);
/* The vtables, as in ConstructOverlay06Scene. */
extern int target_021e18e4;
extern int vtable_CFactory_021e1bb8;
extern int vtable_CFactory;
extern int vtable_CFactory_021e1c88;
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
int DestructSavingWindow(void *);
void *DestructImageBuffer(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, int, int, void *);
void ReleaseFactoryResources(FactoryScene *);

/* The scene destructor: releases the resources, then destroys the members
 * in the reverse order of ConstructOverlay06Scene and the scene base. */
FactoryScene *DestructFactoryScene(FactoryScene *scene) {
    scene->base.vtable = &vtable_CFactory_021e1bb8;
    scene->resourceVtable = &vtable_CFactory_021e1c88;
    *(int **)&scene->base.control = &vtable_CFactory;
    ReleaseFactoryResources(scene);
    DestructMicInput(&scene->micInput);
    DestructKeyboard(&scene->keyboard);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructSavingWindow(&scene->promptSprite);
    DestructSoundPlayer(scene->widget51E0.sound);
    DestructMotion(scene->widget51E0.motion);
    DestroyArray(scene->titleSprites, 3, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->titleList);
    DestroyArray(scene->buttons, 4, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->buttonList);
    DestroyArray(scene->eraseSprites, 3, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->eraseList);
    DestroyArray(&scene->micMeter, 1, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->micList);
    DestroyArray(scene->soundOptions, 3, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->soundList);
    DestroyArray(scene->brandSprites, 6, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->brandList);
    DestroyArray(scene->menuItems, 7, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->menuList);
    DestructTilemap(scene->windowFrames[1]);
    DestructTilemap(scene->windowFrames[0]);
    DestructImageBuffer(&scene->windowImage);
    DestructSceneBase(scene, &target_021e18e4);
    return scene;
}

/* The deleting destructor: as DestructFactoryScene, then frees the
 * scene. */
FactoryScene *DeleteFactoryScene(FactoryScene *scene) {
    scene->base.vtable = &vtable_CFactory_021e1bb8;
    scene->resourceVtable = &vtable_CFactory_021e1c88;
    *(int **)&scene->base.control = &vtable_CFactory;
    ReleaseFactoryResources(scene);
    DestructMicInput(&scene->micInput);
    DestructKeyboard(&scene->keyboard);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructSavingWindow(&scene->promptSprite);
    DestructSoundPlayer(scene->widget51E0.sound);
    DestructMotion(scene->widget51E0.motion);
    DestroyArray(scene->titleSprites, 3, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->titleList);
    DestroyArray(scene->buttons, 4, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->buttonList);
    DestroyArray(scene->eraseSprites, 3, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->eraseList);
    DestroyArray(&scene->micMeter, 1, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->micList);
    DestroyArray(scene->soundOptions, 3, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->soundList);
    DestroyArray(scene->brandSprites, 6, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->brandList);
    DestroyArray(scene->menuItems, 7, sizeof(FactorySprite), DestructSprite);
    DestructDisplayContainer(&scene->menuList);
    DestructTilemap(scene->windowFrames[1]);
    DestructTilemap(scene->windowFrames[0]);
    DestructImageBuffer(&scene->windowImage);
    DestructSceneBase(scene, &target_021e18e4);
    OperatorDelete_02002878(scene);
    return scene;
}
