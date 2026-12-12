/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSceneResources_021dfc30 ov008_021dfc30_usa_ReleaseSceneResources
#define ReleaseTileBuffer target_02008dec
#define ReleaseImageBuffer target_01ff8364
#define gMessageBank target_021a2760
#define FreeHeapLocked target_0200274c
#define FreeResourceSlot target_0200c390
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseWidgetBuffers target_0203b2e8
/* NAMES END */
typedef unsigned char u8;
struct SceneWidget {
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
void DestroySceneWidgetResources(u8 *), ReleaseImageBuffer(u8 *), ReleaseTileBuffer(u8 *),
    FreeHeapLocked(void *), ReleaseWidgetBuffers(u8 *), FreeResourceSlot(u8 *, int);
}

extern "C" void ReleaseSceneResources_021dfc30(u8 *scene) {
  DestroySceneWidgetResources(scene);
  ReleaseImageBuffer(scene + 0x22528);
  for (int i = 0; i < 2; i++)
    ReleaseImageBuffer(scene + 0x224d8 + i * 40);
  for (int i = 0; i < 4; i++)
    ReleaseImageBuffer(scene + 0x22550 + i * 40);
  ReleaseTileBuffer(scene + 0x225f0);
  ReleaseTileBuffer(scene + 0x22604);
  ReleaseTileBuffer(scene + 0x22618);
  ReleaseTileBuffer(scene + 0x2262c);
  ReleaseTileBuffer(scene + 0x22640);
  ((SceneWidget *)(scene + 0x38))->release();
  if (*(void **)(scene + 0x224c8)) {
    FreeHeapLocked(*(void **)(scene + 0x224c8));
    *(void **)(scene + 0x224c8) = 0;
  }
  if (*(void **)(scene + 0x224cc)) {
    FreeHeapLocked(*(void **)(scene + 0x224cc));
    *(void **)(scene + 0x224cc) = 0;
  }
  ReleaseWidgetBuffers(scene + 0x2fb50);
  for (int i = 0; i < 4; i++)
    ReleaseImageBuffer(scene + 0x22550 + i * 40);
  FreeResourceSlot(gMessageBank, 3);
  FreeResourceSlot(gMessageBank, 4);
}
