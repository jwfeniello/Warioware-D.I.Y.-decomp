/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSceneResources_021e1964 ov002_021e1964_usa_ReleaseSceneResources
#define FreeHeapLocked target_0200274c
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseKeyboardSprites target_0203b2e8
#define FreeDynamicBuffer target_020079c0
#define ReleaseShelf target_0203dc58
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* The virtual functions of the scene's members; slot 9 releases a widget
 * list's controls, slot 20 clears a case. */
struct MemberVirtuals {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void release();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void slot16();
  virtual void slot17();
  virtual void slot18();
  virtual void slot19();
  virtual void clear();
};
extern "C" {
extern u8 gMessageBank[];
void DestroySceneWidgetResources(ShopScene *), ReleaseImageBuffer(CanvasSurface *), ReleaseTileBuffer(BgLayer *),
    FreeHeapLocked(void *), ReleaseKeyboardSprites(Keyboard *), FreeResourceSlot(u8 *, int);
}

extern "C" {
void FreeDynamicBuffer(PaletteBuffer *), ReleaseShelf(Shelf *);
}

/* Frees what the scene loaded (SceneInit loads it again; the destructor
 * calls this first): the canvases, tilemaps and palette, the cases' and
 * the shelf's and keyboard's buffers, the control's widgets, the three
 * sprite sets' files and message banks 5 and 6. */
extern "C" void ReleaseSceneResources_021e1964(ShopScene *scene) {
  DestroySceneWidgetResources(scene);
  for (int i = 0; i < SHOP_BOOTHS; i++) {
    ReleaseImageBuffer(&scene->boothTopImages[i]);
    ReleaseImageBuffer(&scene->boothImages[i]);
  }
  ReleaseImageBuffer(&scene->homeImage);
  ReleaseImageBuffer(&scene->logoImage);
  ReleaseImageBuffer(&scene->image2688);
  for (int i = 0; i < SHOP_BOOTHS; i++)
    ReleaseTileBuffer(&scene->boothTilemaps[i]);
  ReleaseTileBuffer(&scene->logoTilemap);
  ReleaseTileBuffer(&scene->rackTilemap);
  ReleaseTileBuffer(&scene->windowTilemap);
  ReleaseTileBuffer(&scene->windowTilemap2);
  FreeDynamicBuffer(&scene->logoPalette);
  ((MemberVirtuals *)&scene->itemPanel)->clear();
  ((MemberVirtuals *)&scene->stagePlate)->clear();
  ReleaseShelf(&scene->shelf);
  ReleaseKeyboardSprites(&scene->keyboard);
  ((MemberVirtuals *)&scene->base.control)->release();
  if (scene->spriteSets[0].files[0]) {
    FreeHeapLocked(scene->spriteSets[0].files[0]);
    scene->spriteSets[0].files[0] = 0;
  }
  if (scene->spriteSets[0].files[1]) {
    FreeHeapLocked(scene->spriteSets[0].files[1]);
    scene->spriteSets[0].files[1] = 0;
  }
  if (scene->spriteSets[1].files[0]) {
    FreeHeapLocked(scene->spriteSets[1].files[0]);
    scene->spriteSets[1].files[0] = 0;
  }
  if (scene->spriteSets[1].files[1]) {
    FreeHeapLocked(scene->spriteSets[1].files[1]);
    scene->spriteSets[1].files[1] = 0;
  }
  if (scene->spriteSets[2].files[0]) {
    FreeHeapLocked(scene->spriteSets[2].files[0]);
    scene->spriteSets[2].files[0] = 0;
  }
  if (scene->spriteSets[2].files[1]) {
    FreeHeapLocked(scene->spriteSets[2].files[1]);
    scene->spriteSets[2].files[1] = 0;
  }
  FreeResourceSlot(gMessageBank, 5);
  FreeResourceSlot(gMessageBank, 6);
}
