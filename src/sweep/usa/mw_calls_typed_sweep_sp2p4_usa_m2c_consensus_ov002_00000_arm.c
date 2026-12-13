/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShopScene ov002_021dee74_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructShopScene ov002_021df304_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestroyMemberAt20 target_0200cd04
#define DestructPaletteResource target_0200794c
#define DestructMenuWidget target_0203aa6c
#define DestructShelf target_0203d70c
#define DestructCase target_0204094c
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneBase target_0203553c
#define DestructStagePlate target_021dee4c
#define ReleaseSceneResources_021e1964 target_021e1964
#define DestroyArray target_020b6020
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
/* Destroys every element of a member array. */
#define DESTROY_ARRAY(array, destroy) DestroyArray(array, SHOP_COUNT(array), sizeof((array)[0]), destroy)

void *DestructPaletteResource(void *);
void *DestructWidgetList_02012908(void *);
void *DestructMenuWidget(void *);
void *DestructShelf(void *);
void *DestructCase(void *);
void *DestroySceneObject(void *);
void *DestructTextPanel(void *);
/* The vtables of the scene (021f0420), its control (021f0480) and its
 * virtual base (021f04f0), and the construction table passed to the base
 * destructor (021efd8c). */
extern M2C_UNK target_021efd8c;
extern M2C_UNK target_021f0420;
extern M2C_UNK target_021f0480;
extern M2C_UNK target_021f04f0;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void * DestructStagePlate(void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSceneResources_021e1964(void *);

/* The scene's destructor (vtable slot 0): frees the resources, then destroys
 * the members in the reverse order of the constructor (0x021de824) and the
 * scene base. */
void *DestructShopScene(ShopScene *scene) {
    scene->base.vtable = &target_021f0420;
    scene->virtualBaseVtable = &target_021f04f0;
    scene->base.control.vtable = &target_021f0480;
    ReleaseSceneResources_021e1964(scene);
    DestroySoundHandle(&scene->sound2EA5C);
    DESTROY_ARRAY(scene->musicSounds, DestroySoundHandle);
    DestructMenuWidget(&scene->keyboard);
    DestructTextPanel(&scene->script);
    DestructWidget_02012898(&scene->sprite22168);
    DestroySoundHandle(&scene->fade.sound);
    DestroyMemberAt20(&scene->fade.motion);
    DestroySceneObject(&scene->textWidget);
    DestructWidget_0203a420(&scene->promptSprite);
    DestructShelf(&scene->shelf);
    DestroySoundHandle(&scene->slotWidget.sound);
    DestroyMemberAt20(&scene->slotWidget.motion);
    DestroySoundHandle(&scene->pageWidget.sound);
    DestroyMemberAt20(&scene->pageWidget.motion);
    DESTROY_ARRAY(scene->slideSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->slideList);
    DESTROY_ARRAY(scene->sprites17900, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->list17828);
    DESTROY_ARRAY(scene->plateSprites, DestructWidget_02012898);
    DestructStagePlate(&scene->stagePlate);
    DESTROY_ARRAY(scene->scoreDigits, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->scoreList);
    DESTROY_ARRAY(scene->itemSprites, DestructWidget_02012898);
    DestructCase(&scene->itemPanel);
    DESTROY_ARRAY(scene->statSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->statList);
    DESTROY_ARRAY(scene->secondaryActionButtons, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->secondaryActionList);
    DESTROY_ARRAY(scene->actionButtons, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->actionList);
    DESTROY_ARRAY(scene->pairSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->pairList);
    DESTROY_ARRAY(scene->panelSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->panelList);
    DESTROY_ARRAY(scene->dialogSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->dialogList);
    DESTROY_ARRAY(scene->stageMarks, DestructWidget_02012898);
    DESTROY_ARRAY(scene->stageTiles, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->stageList);
    DESTROY_ARRAY(scene->entrySprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->entryList);
    DESTROY_ARRAY(scene->tabSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->tabList);
    DESTROY_ARRAY(scene->sprites6A2C, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->list6954);
    DESTROY_ARRAY(scene->optionSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->optionList);
    DESTROY_ARRAY(scene->categorySprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->categoryList);
    DESTROY_ARRAY(scene->homeSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->homeList);
    DestroySoundHandle(&scene->widget3DC4.sound);
    DestroyMemberAt20(&scene->widget3DC4.motion);
    DESTROY_ARRAY(scene->sprites2834, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->list275C);
    DestructPaletteResource(&scene->logoPalette);
    DestructTilemap(&scene->windowTilemap2);
    DestructTilemap(&scene->windowTilemap);
    DestructTilemap(&scene->rackTilemap);
    DestructTilemap(&scene->logoTilemap);
    DESTROY_ARRAY(scene->boothTilemaps, DestructTilemap);
    DestructImageBuffer(&scene->image2688);
    DestructImageBuffer(&scene->logoImage);
    DestructImageBuffer(&scene->homeImage);
    DESTROY_ARRAY(scene->boothImages, DestructImageBuffer);
    DESTROY_ARRAY(scene->boothTopImages, DestructImageBuffer);
    DestructSceneBase(scene, &target_021efd8c);
    return scene;
}

/* The deleting destructor (vtable slot 1): the same, then frees the scene. */
void *DeletingDestructShopScene(ShopScene *scene) {
    scene->base.vtable = &target_021f0420;
    scene->virtualBaseVtable = &target_021f04f0;
    scene->base.control.vtable = &target_021f0480;
    ReleaseSceneResources_021e1964(scene);
    DestroySoundHandle(&scene->sound2EA5C);
    DESTROY_ARRAY(scene->musicSounds, DestroySoundHandle);
    DestructMenuWidget(&scene->keyboard);
    DestructTextPanel(&scene->script);
    DestructWidget_02012898(&scene->sprite22168);
    DestroySoundHandle(&scene->fade.sound);
    DestroyMemberAt20(&scene->fade.motion);
    DestroySceneObject(&scene->textWidget);
    DestructWidget_0203a420(&scene->promptSprite);
    DestructShelf(&scene->shelf);
    DestroySoundHandle(&scene->slotWidget.sound);
    DestroyMemberAt20(&scene->slotWidget.motion);
    DestroySoundHandle(&scene->pageWidget.sound);
    DestroyMemberAt20(&scene->pageWidget.motion);
    DESTROY_ARRAY(scene->slideSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->slideList);
    DESTROY_ARRAY(scene->sprites17900, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->list17828);
    DESTROY_ARRAY(scene->plateSprites, DestructWidget_02012898);
    DestructStagePlate(&scene->stagePlate);
    DESTROY_ARRAY(scene->scoreDigits, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->scoreList);
    DESTROY_ARRAY(scene->itemSprites, DestructWidget_02012898);
    DestructCase(&scene->itemPanel);
    DESTROY_ARRAY(scene->statSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->statList);
    DESTROY_ARRAY(scene->secondaryActionButtons, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->secondaryActionList);
    DESTROY_ARRAY(scene->actionButtons, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->actionList);
    DESTROY_ARRAY(scene->pairSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->pairList);
    DESTROY_ARRAY(scene->panelSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->panelList);
    DESTROY_ARRAY(scene->dialogSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->dialogList);
    DESTROY_ARRAY(scene->stageMarks, DestructWidget_02012898);
    DESTROY_ARRAY(scene->stageTiles, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->stageList);
    DESTROY_ARRAY(scene->entrySprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->entryList);
    DESTROY_ARRAY(scene->tabSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->tabList);
    DESTROY_ARRAY(scene->sprites6A2C, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->list6954);
    DESTROY_ARRAY(scene->optionSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->optionList);
    DESTROY_ARRAY(scene->categorySprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->categoryList);
    DESTROY_ARRAY(scene->homeSprites, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->homeList);
    DestroySoundHandle(&scene->widget3DC4.sound);
    DestroyMemberAt20(&scene->widget3DC4.motion);
    DESTROY_ARRAY(scene->sprites2834, DestructWidget_02012898);
    DestructWidgetList_02012908(&scene->list275C);
    DestructPaletteResource(&scene->logoPalette);
    DestructTilemap(&scene->windowTilemap2);
    DestructTilemap(&scene->windowTilemap);
    DestructTilemap(&scene->rackTilemap);
    DestructTilemap(&scene->logoTilemap);
    DESTROY_ARRAY(scene->boothTilemaps, DestructTilemap);
    DestructImageBuffer(&scene->image2688);
    DestructImageBuffer(&scene->logoImage);
    DestructImageBuffer(&scene->homeImage);
    DESTROY_ARRAY(scene->boothImages, DestructImageBuffer);
    DESTROY_ARRAY(scene->boothTopImages, DestructImageBuffer);
    DestructSceneBase(scene, &target_021efd8c);
    OperatorDelete_02002878(scene);
    return scene;
}

