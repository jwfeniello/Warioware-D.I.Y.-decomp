#include "wwdiy/comic_home.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
/* The scene's control (SceneBase.control) seen through its vtable: slot 9
 * releases the controls attached to it. */
struct ControlTable {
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
void DestroySceneWidgetResources(ComicHome *), ReleaseTilemapCells(u8 *),
    ReleaseKeyboardSprites(Keyboard *), FreeMessageBank(u8 *, int);
}

/* Releases what the setup loaded (proposed ReleaseComicHomeResources): the
 * scene base's resources, the images and tilemaps, the controls attached to
 * the scene's control, the two sprite files, the keyboard's buffers and the
 * screen's message banks. */
extern "C" void ov014_021dfc24_usa_ReleaseSceneResources(ComicHome *home) {
  DestroySceneWidgetResources(home);
  ReleaseImageBuffer(&home->windowImage);
  ReleaseImageBuffer(&home->preview);
  for (int i = 0; i < COMIC_HOME_PANELS; ++i)
    ReleaseImageBuffer(&home->thumbnails[i]);
  ReleaseTilemapCells(home->previewFrame);
  for (int i = 0; i < COMIC_HOME_TABS; ++i)
    ReleaseTilemapCells(home->tabBackgrounds[i]);
  ReleaseTilemapCells(home->windowFrame);
  ReleaseTilemapCells(home->windowFrameAlt);
  ((ControlTable *)&home->base.control)->release();
  if (home->sprites.files[0]) {
    FreeHeapLocked(home->sprites.files[0]);
    home->sprites.files[0] = 0;
  }
  if (home->sprites.files[1]) {
    FreeHeapLocked(home->sprites.files[1]);
    home->sprites.files[1] = 0;
  }
  ReleaseKeyboardSprites(&home->keyboard);
  FreeMessageBank(gMessageBank, COMIC_MESSAGE_BANK);
  FreeMessageBank(gMessageBank, COMIC_HELP_BANK);
}
