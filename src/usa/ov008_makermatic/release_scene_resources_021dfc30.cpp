#include "wwdiy/makermatic.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;

/* The scene's control (SceneBase.control); slot 9 of its vtable releases
 * the controls attached to it (SceneList in wwdiy/scene.h). */
struct MakerMaticControl {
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
};
extern "C" {
void DestroySceneWidgetResources(MakerMatic *), ReleaseTilemapCells(BgLayer *),
    ReleaseKeyboardSprites(Keyboard *), FreeMessageBank(u8 *, int);
}

/* Frees what InitNameEntryScene loaded: the base's resources, the images,
 * the tilemaps, the controls, the sprite files, the keyboard's buffers and
 * message banks 3 and 4. The comic panel images are released twice, as in
 * the retail code. */
extern "C" void ReleaseSceneResources_021dfc30(MakerMatic *scene) {
  DestroySceneWidgetResources(scene);
  ReleaseImageBuffer(&scene->messageImage);
  for (int i = 0; i < MAKERMATIC_SLOTS; i++)
    ReleaseImageBuffer(&scene->thumbnails[i]);
  for (int i = 0; i < MAKERMATIC_COMIC_PANELS; i++)
    ReleaseImageBuffer(&scene->comicPanels[i]);
  ReleaseTilemapCells(&scene->canvasFrame);
  ReleaseTilemapCells(&scene->windowFrames[0]);
  ReleaseTilemapCells(&scene->windowFrames[1]);
  ReleaseTilemapCells(&scene->windowFrames[2]);
  ReleaseTilemapCells(&scene->backTilemap);
  ((MakerMaticControl *)&scene->base.control)->release();
  if (scene->spriteFiles.files[0]) {
    FreeHeapLocked(scene->spriteFiles.files[0]);
    scene->spriteFiles.files[0] = 0;
  }
  if (scene->spriteFiles.files[1]) {
    FreeHeapLocked(scene->spriteFiles.files[1]);
    scene->spriteFiles.files[1] = 0;
  }
  ReleaseKeyboardSprites(&scene->keyboard);
  for (int i = 0; i < MAKERMATIC_COMIC_PANELS; i++)
    ReleaseImageBuffer(&scene->comicPanels[i]);
  FreeMessageBank(gMessageBank, MAKERMATIC_MESSAGE_BANK);
  FreeMessageBank(gMessageBank, MAKERMATIC_HELP_BANK);
}
