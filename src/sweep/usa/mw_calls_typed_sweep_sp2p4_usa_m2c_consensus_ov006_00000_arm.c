/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructFactoryScene ov006_021de6f4_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteFactoryScene ov006_021de8b0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructTilemap target_02008c44
#define DestructMicInput target_02018530
#define DestructMenuWidget target_0203aa6c
#define DestructWidget_0203a420 target_0203a420
#define DestructImageBuffer target_01ff81fc
#define DestructSceneBase target_0203553c
#define ReleaseFactoryResources target_021df3d4
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/factory_settings.h"

void *DestructWidgetList_02012908(void *);
void *DestructMicInput(FactoryMicInput *);
void *DestructMenuWidget(Keyboard *);
/* The vtables, as in ConstructOverlay06Scene. */
extern int target_021e18e4;
extern int target_021e1bb8;
extern int target_021e1c18;
extern int target_021e1c88;
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
int DestructWidget_0203a420(void *);
void *DestructImageBuffer(void *);
void *DestructTilemap(void *);
void *DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, int, int, void *);
void ReleaseFactoryResources(FactoryScene *);

/* The scene destructor: releases the resources, then destroys the members
 * in the reverse order of ConstructOverlay06Scene and the scene base. */
FactoryScene *DestructFactoryScene(FactoryScene *scene) {
    scene->base.vtable = &target_021e1bb8;
    scene->resourceVtable = &target_021e1c88;
    *(int **)&scene->base.control = &target_021e1c18;
    ReleaseFactoryResources(scene);
    DestructMicInput(&scene->micInput);
    DestructMenuWidget(&scene->keyboard);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestructWidget_0203a420(&scene->promptSprite);
    DestroySoundHandle(scene->widget51E0.sound);
    DestroyMemberAt20(scene->widget51E0.motion);
    DestroyArray(scene->titleSprites, 3, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->titleList);
    DestroyArray(scene->buttons, 4, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->buttonList);
    DestroyArray(scene->eraseSprites, 3, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->eraseList);
    DestroyArray(&scene->micMeter, 1, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->micList);
    DestroyArray(scene->soundOptions, 3, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->soundList);
    DestroyArray(scene->brandSprites, 6, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->brandList);
    DestroyArray(scene->menuItems, 7, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->menuList);
    DestructTilemap(scene->windowFrames[1]);
    DestructTilemap(scene->windowFrames[0]);
    DestructImageBuffer(&scene->windowImage);
    DestructSceneBase(scene, &target_021e18e4);
    return scene;
}

/* The deleting destructor: as DestructFactoryScene, then frees the
 * scene. */
FactoryScene *DeleteFactoryScene(FactoryScene *scene) {
    scene->base.vtable = &target_021e1bb8;
    scene->resourceVtable = &target_021e1c88;
    *(int **)&scene->base.control = &target_021e1c18;
    ReleaseFactoryResources(scene);
    DestructMicInput(&scene->micInput);
    DestructMenuWidget(&scene->keyboard);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestructWidget_0203a420(&scene->promptSprite);
    DestroySoundHandle(scene->widget51E0.sound);
    DestroyMemberAt20(scene->widget51E0.motion);
    DestroyArray(scene->titleSprites, 3, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->titleList);
    DestroyArray(scene->buttons, 4, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->buttonList);
    DestroyArray(scene->eraseSprites, 3, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->eraseList);
    DestroyArray(&scene->micMeter, 1, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->micList);
    DestroyArray(scene->soundOptions, 3, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->soundList);
    DestroyArray(scene->brandSprites, 6, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->brandList);
    DestroyArray(scene->menuItems, 7, sizeof(FactorySprite), DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->menuList);
    DestructTilemap(scene->windowFrames[1]);
    DestructTilemap(scene->windowFrames[0]);
    DestructImageBuffer(&scene->windowImage);
    DestructSceneBase(scene, &target_021e18e4);
    OperatorDelete_02002878(scene);
    return scene;
}
