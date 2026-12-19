/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShopScene ov002_021dee74_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructShopScene ov002_021df304_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestructSoundPlayer target_02005b70
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestructMotion target_0200cd04
#define DestructPalette target_0200794c
#define DestructKeyboard target_0203aa6c
#define DestructShelf target_0203d70c
#define DestructCase target_0204094c
#define DestructMask target_02045da8
#define DestructEventProc target_02046c20
#define vtable_CShop_021f0420 target_021f0420
#define vtable_CShop target_021f0480
#define vtable_CShop_021f04f0 target_021f04f0
#define DestructSavingWindow target_0203a420
#define DestructSceneBase target_0203553c
#define DestructStagePlate target_021dee4c
#define ReleaseSceneResources_021e1964 target_021e1964
#define __cxa_vec_cleanup target_020b6020
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef int s32;
#include "wwdiy/shop.h"
/* Destroys every element of a member array. */
#define DESTROY_ARRAY(array, destroy) __cxa_vec_cleanup(array, SHOP_COUNT(array), sizeof((array)[0]), destroy)

void *DestructPalette(void *);
void *DestructDisplayContainer(void *);
void *DestructKeyboard(void *);
void *DestructShelf(void *);
void *DestructCase(void *);
void *DestructMask(void *);
void *DestructEventProc(void *);
/* The vtables of the scene (021f0420), its control (021f0480) and its
 * virtual base (021f04f0), and the construction table passed to the base
 * destructor (021efd8c). */
extern s32 target_021efd8c;
extern s32 vtable_CShop_021f0420;
extern s32 vtable_CShop;
extern s32 vtable_CShop_021f04f0;
s32 DestructSoundPlayer(void *);
s32 DestructMotion(void *);
s32 DestructSprite(void *);
s32 DestructSavingWindow(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void * DestructStagePlate(void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, s32, s32, void *);
void ReleaseSceneResources_021e1964(void *);

/* The scene's destructor (vtable slot 0): frees the resources, then destroys
 * the members in the reverse order of the constructor (0x021de824) and the
 * scene base. */
void *DestructShopScene(ShopScene *scene) {
    scene->base.vtable = &vtable_CShop_021f0420;
    scene->virtualBaseVtable = &vtable_CShop_021f04f0;
    scene->base.control.vtable = &vtable_CShop;
    ReleaseSceneResources_021e1964(scene);
    DestructSoundPlayer(&scene->sound2EA5C);
    DESTROY_ARRAY(scene->musicSounds, DestructSoundPlayer);
    DestructKeyboard(&scene->keyboard);
    DestructEventProc(&scene->script);
    DestructSprite(&scene->sprite22168);
    DestructSoundPlayer(&scene->fade.sound);
    DestructMotion(&scene->fade.motion);
    DestructMask(&scene->textWidget);
    DestructSavingWindow(&scene->promptSprite);
    DestructShelf(&scene->shelf);
    DestructSoundPlayer(&scene->slotWidget.sound);
    DestructMotion(&scene->slotWidget.motion);
    DestructSoundPlayer(&scene->pageWidget.sound);
    DestructMotion(&scene->pageWidget.motion);
    DESTROY_ARRAY(scene->slideSprites, DestructSprite);
    DestructDisplayContainer(&scene->slideList);
    DESTROY_ARRAY(scene->sprites17900, DestructSprite);
    DestructDisplayContainer(&scene->list17828);
    DESTROY_ARRAY(scene->plateSprites, DestructSprite);
    DestructStagePlate(&scene->stagePlate);
    DESTROY_ARRAY(scene->scoreDigits, DestructSprite);
    DestructDisplayContainer(&scene->scoreList);
    DESTROY_ARRAY(scene->itemSprites, DestructSprite);
    DestructCase(&scene->itemPanel);
    DESTROY_ARRAY(scene->statSprites, DestructSprite);
    DestructDisplayContainer(&scene->statList);
    DESTROY_ARRAY(scene->secondaryActionButtons, DestructSprite);
    DestructDisplayContainer(&scene->secondaryActionList);
    DESTROY_ARRAY(scene->actionButtons, DestructSprite);
    DestructDisplayContainer(&scene->actionList);
    DESTROY_ARRAY(scene->pairSprites, DestructSprite);
    DestructDisplayContainer(&scene->pairList);
    DESTROY_ARRAY(scene->panelSprites, DestructSprite);
    DestructDisplayContainer(&scene->panelList);
    DESTROY_ARRAY(scene->dialogSprites, DestructSprite);
    DestructDisplayContainer(&scene->dialogList);
    DESTROY_ARRAY(scene->stageMarks, DestructSprite);
    DESTROY_ARRAY(scene->stageTiles, DestructSprite);
    DestructDisplayContainer(&scene->stageList);
    DESTROY_ARRAY(scene->entrySprites, DestructSprite);
    DestructDisplayContainer(&scene->entryList);
    DESTROY_ARRAY(scene->tabSprites, DestructSprite);
    DestructDisplayContainer(&scene->tabList);
    DESTROY_ARRAY(scene->sprites6A2C, DestructSprite);
    DestructDisplayContainer(&scene->list6954);
    DESTROY_ARRAY(scene->optionSprites, DestructSprite);
    DestructDisplayContainer(&scene->optionList);
    DESTROY_ARRAY(scene->categorySprites, DestructSprite);
    DestructDisplayContainer(&scene->categoryList);
    DESTROY_ARRAY(scene->homeSprites, DestructSprite);
    DestructDisplayContainer(&scene->homeList);
    DestructSoundPlayer(&scene->widget3DC4.sound);
    DestructMotion(&scene->widget3DC4.motion);
    DESTROY_ARRAY(scene->sprites2834, DestructSprite);
    DestructDisplayContainer(&scene->list275C);
    DestructPalette(&scene->logoPalette);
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
    scene->base.vtable = &vtable_CShop_021f0420;
    scene->virtualBaseVtable = &vtable_CShop_021f04f0;
    scene->base.control.vtable = &vtable_CShop;
    ReleaseSceneResources_021e1964(scene);
    DestructSoundPlayer(&scene->sound2EA5C);
    DESTROY_ARRAY(scene->musicSounds, DestructSoundPlayer);
    DestructKeyboard(&scene->keyboard);
    DestructEventProc(&scene->script);
    DestructSprite(&scene->sprite22168);
    DestructSoundPlayer(&scene->fade.sound);
    DestructMotion(&scene->fade.motion);
    DestructMask(&scene->textWidget);
    DestructSavingWindow(&scene->promptSprite);
    DestructShelf(&scene->shelf);
    DestructSoundPlayer(&scene->slotWidget.sound);
    DestructMotion(&scene->slotWidget.motion);
    DestructSoundPlayer(&scene->pageWidget.sound);
    DestructMotion(&scene->pageWidget.motion);
    DESTROY_ARRAY(scene->slideSprites, DestructSprite);
    DestructDisplayContainer(&scene->slideList);
    DESTROY_ARRAY(scene->sprites17900, DestructSprite);
    DestructDisplayContainer(&scene->list17828);
    DESTROY_ARRAY(scene->plateSprites, DestructSprite);
    DestructStagePlate(&scene->stagePlate);
    DESTROY_ARRAY(scene->scoreDigits, DestructSprite);
    DestructDisplayContainer(&scene->scoreList);
    DESTROY_ARRAY(scene->itemSprites, DestructSprite);
    DestructCase(&scene->itemPanel);
    DESTROY_ARRAY(scene->statSprites, DestructSprite);
    DestructDisplayContainer(&scene->statList);
    DESTROY_ARRAY(scene->secondaryActionButtons, DestructSprite);
    DestructDisplayContainer(&scene->secondaryActionList);
    DESTROY_ARRAY(scene->actionButtons, DestructSprite);
    DestructDisplayContainer(&scene->actionList);
    DESTROY_ARRAY(scene->pairSprites, DestructSprite);
    DestructDisplayContainer(&scene->pairList);
    DESTROY_ARRAY(scene->panelSprites, DestructSprite);
    DestructDisplayContainer(&scene->panelList);
    DESTROY_ARRAY(scene->dialogSprites, DestructSprite);
    DestructDisplayContainer(&scene->dialogList);
    DESTROY_ARRAY(scene->stageMarks, DestructSprite);
    DESTROY_ARRAY(scene->stageTiles, DestructSprite);
    DestructDisplayContainer(&scene->stageList);
    DESTROY_ARRAY(scene->entrySprites, DestructSprite);
    DestructDisplayContainer(&scene->entryList);
    DESTROY_ARRAY(scene->tabSprites, DestructSprite);
    DestructDisplayContainer(&scene->tabList);
    DESTROY_ARRAY(scene->sprites6A2C, DestructSprite);
    DestructDisplayContainer(&scene->list6954);
    DESTROY_ARRAY(scene->optionSprites, DestructSprite);
    DestructDisplayContainer(&scene->optionList);
    DESTROY_ARRAY(scene->categorySprites, DestructSprite);
    DestructDisplayContainer(&scene->categoryList);
    DESTROY_ARRAY(scene->homeSprites, DestructSprite);
    DestructDisplayContainer(&scene->homeList);
    DestructSoundPlayer(&scene->widget3DC4.sound);
    DestructMotion(&scene->widget3DC4.motion);
    DESTROY_ARRAY(scene->sprites2834, DestructSprite);
    DestructDisplayContainer(&scene->list275C);
    DestructPalette(&scene->logoPalette);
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

