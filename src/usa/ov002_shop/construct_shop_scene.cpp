#include "wwdiy/shop.h"
typedef unsigned char u8;

/* Constructors return the object; declared void, the calls are scheduled
 * differently. __cxa_vec_ctor(array, count, size, constructor, destructor)
 * runs one over an array. */
extern "C" {
int ConstructImageBuffer(...);
int ConstructTilemap(...);
int ConstructPalette(...);
int ConstructTask(...);
int ConstructSceneBase(...);
int ConstructDisplayContainerB(...);
int ConstructDisplayObjectB(...);
int ConstructSpriteB(...);
int ConstructSoundPlayer(...);
int ConstructCaseBase(...);
int ConstructStagePlate(...);
int ConstructShelf(...);
int ConstructSavingWindow(...);
int ConstructMask(...);
int ConstructDisplayFade(...);
int ConstructEventProc(...);
int ConstructKeyboard(...);
int ConstructTempoTiming(...);
int DestructImageBuffer(...);
int DestructTilemap(...);
int DestructSoundPlayer(...);
int DestructSprite(...);
void __cxa_vec_ctor(...);
/* CShop's vtables: the base class construction table, the scene's own, the
 * one of its control (SceneBase.control) and the virtual base's. */
extern u8 target_021efd8c[], vtable_CShop_021f0420[], vtable_CShop[], vtable_CShop_021f04f0[];
}

#define CONSTRUCT_SPRITES(sprites) \
    __cxa_vec_ctor(sprites, SHOP_COUNT(sprites), sizeof(MenuSprite), \
                   (void *)ConstructSpriteB, (void *)DestructSprite)
/* A widget list and the sprites that follow it. */
#define CONSTRUCT_LIST(list, sprites) \
    ConstructDisplayContainerB(&(list)); \
    CONSTRUCT_SPRITES(sprites)

/* The constructor of CShop: the scene base, the images and tilemaps, every
 * widget list with its sprites, the case, the stage plate, the shelf and
 * the keyboard, then the members' starting values (the home view with the
 * blind open, zoom 1.0, no music). */
extern "C" ShopScene *ConstructShopScene(ShopScene *scene)
{
  ConstructTask(&scene->virtualBaseVtable);
  ConstructSceneBase(scene, target_021efd8c);
  scene->base.vtable = vtable_CShop_021f0420;
  scene->virtualBaseVtable = vtable_CShop_021f04f0;
  scene->base.control.vtable = vtable_CShop;
  __cxa_vec_ctor(scene->boothTopImages, SHOP_BOOTHS, sizeof(CanvasSurface),
                 (void *)ConstructImageBuffer, (void *)DestructImageBuffer);
  __cxa_vec_ctor(scene->boothImages, SHOP_BOOTHS, sizeof(CanvasSurface),
                 (void *)ConstructImageBuffer, (void *)DestructImageBuffer);
  ConstructImageBuffer(&scene->homeImage);
  ConstructImageBuffer(&scene->logoImage);
  ConstructImageBuffer(&scene->image2688);
  __cxa_vec_ctor(scene->boothTilemaps, SHOP_BOOTHS, sizeof(BgLayer),
                 (void *)ConstructTilemap, (void *)DestructTilemap);
  ConstructTilemap(&scene->logoTilemap);
  ConstructTilemap(&scene->rackTilemap);
  ConstructTilemap(&scene->windowTilemap);
  ConstructTilemap(&scene->windowTilemap2);
  ConstructPalette(&scene->logoPalette);
  CONSTRUCT_LIST(scene->list275C, scene->sprites2834);
  ConstructDisplayObjectB(&scene->widget3DC4);
  CONSTRUCT_LIST(scene->homeList, scene->homeSprites);
  CONSTRUCT_LIST(scene->categoryList, scene->categorySprites);
  CONSTRUCT_LIST(scene->optionList, scene->optionSprites);
  CONSTRUCT_LIST(scene->list6954, scene->sprites6A2C);
  CONSTRUCT_LIST(scene->tabList, scene->tabSprites);
  CONSTRUCT_LIST(scene->entryList, scene->entrySprites);
  CONSTRUCT_LIST(scene->stageList, scene->stageTiles);
  CONSTRUCT_SPRITES(scene->stageMarks);
  CONSTRUCT_LIST(scene->dialogList, scene->dialogSprites);
  CONSTRUCT_LIST(scene->panelList, scene->panelSprites);
  CONSTRUCT_LIST(scene->pairList, scene->pairSprites);
  CONSTRUCT_LIST(scene->actionList, scene->actionButtons);
  CONSTRUCT_LIST(scene->secondaryActionList, scene->secondaryActionButtons);
  CONSTRUCT_LIST(scene->statList, scene->statSprites);
  ConstructCaseBase(&scene->itemPanel);
  CONSTRUCT_SPRITES(scene->itemSprites);
  CONSTRUCT_LIST(scene->scoreList, scene->scoreDigits);
  ConstructStagePlate(&scene->stagePlate);
  CONSTRUCT_SPRITES(scene->plateSprites);
  CONSTRUCT_LIST(scene->list17828, scene->sprites17900);
  CONSTRUCT_LIST(scene->slideList, scene->slideSprites);
  ConstructDisplayObjectB(&scene->pageWidget);
  ConstructDisplayObjectB(&scene->slotWidget);
  ConstructShelf(&scene->shelf);
  ConstructSavingWindow(&scene->promptSprite);
  ConstructMask(&scene->textWidget);
  ConstructDisplayFade(&scene->fade);
  ConstructSpriteB(&scene->sprite22168);
  ConstructEventProc(scene->script);
  ConstructKeyboard(&scene->keyboard);
  ConstructTempoTiming(scene->musicTiming);
  __cxa_vec_ctor(scene->musicSounds, SHOP_COUNT(scene->musicSounds), sizeof(scene->musicSounds[0]),
                 (void *)ConstructSoundPlayer, (void *)DestructSoundPlayer);
  ConstructSoundPlayer(scene->sound2EA5C);
  scene->spriteSets[0].files[0] = 0;
  scene->spriteSets[0].files[1] = 0;
  scene->spriteSets[1].files[0] = 0;
  scene->spriteSets[1].files[1] = 0;
  scene->spriteSets[2].files[0] = 0;
  scene->spriteSets[2].files[1] = 0;
  scene->view = SHOP_VIEW_HOME_OPEN;
  scene->shownEntry = 0;
  scene->transitionFrames = 0;
  SHOP_FLAG2_BITS(scene)->lastStages = 1;
  SHOP_FLAG_BITS(scene)->dailyChanged = 0;
  SHOP_FLAG_BITS(scene)->bit2 = 1;
  SHOP_FLAG_BITS(scene)->itemReady = 0;
  SHOP_FLAG_BITS(scene)->bit4 = 0;
  SHOP_FLAG2_BITS(scene)->panelToggled = 0;
  SHOP_FLAG2_BITS(scene)->panelPage = 0;
  SHOP_FLAG2_BITS(scene)->nameKeyboard = 0;
  scene->zoomTarget = SHOP_ZOOM_1X;
  scene->zoom = SHOP_ZOOM_1X;
  scene->zoomStep = 0x200;
  scene->musicPlaying = 0;
  return scene;
}
