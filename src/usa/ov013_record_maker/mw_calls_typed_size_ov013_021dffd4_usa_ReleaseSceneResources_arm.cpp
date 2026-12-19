/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSceneResources_021dffd4 ov013_021dffd4_usa_ReleaseSceneResources
#define ReleaseTilemapCells target_02008dec
#define gMessageBank target_021a2760
#define FreeHeapLocked target_0200274c
#define FreeMessageBank target_0200c390
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseImageBuffer target_01ff8364
#define ReleaseKeyboardSprites target_0203b2e8
/* NAMES END */
#include "wwdiy/record_home.h"
typedef unsigned char u8;

/* The scene's control (SceneBase.control): virtual slot 9 releases the
 * controls attached to it (wwdiy/scene.h, SceneList). */
struct RecordHomeControl {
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
extern u8 gMessageBank[];
void DestroySceneWidgetResources(RecordHome *), ReleaseImageBuffer(CanvasSurface *), ReleaseTilemapCells(u8 *),
    FreeHeapLocked(void *), ReleaseKeyboardSprites(Keyboard *), FreeMessageBank(u8 *, int);
}

/* Frees what InitPreviewSceneDisplay loaded: the scene base's resources,
 * the window image and tilemaps, the page backgrounds, the controls, the
 * two sprite files, the keyboard's buffers and the two message banks. */
extern "C" void ReleaseSceneResources_021dffd4(RecordHome *home) {
  DestroySceneWidgetResources(home);
  ReleaseImageBuffer(&home->windowImage);
  ReleaseTilemapCells(home->windowFrame);
  ReleaseTilemapCells(home->windowFrameAlt);
  for (int page = 0; page < RECORD_HOME_PAGES; ++page)
    ReleaseTilemapCells(home->pageBackgrounds[page]);
  ((RecordHomeControl *)&home->base.control)->release();
  if (home->sprites.files[0]) {
    FreeHeapLocked(home->sprites.files[0]);
    home->sprites.files[0] = 0;
  }
  if (home->sprites.files[1]) {
    FreeHeapLocked(home->sprites.files[1]);
    home->sprites.files[1] = 0;
  }
  ReleaseKeyboardSprites(&home->keyboard);
  FreeMessageBank(gMessageBank, RECORD_HOME_PROMPT_BANK);
  FreeMessageBank(gMessageBank, RECORD_HOME_HELP_BANK);
}
