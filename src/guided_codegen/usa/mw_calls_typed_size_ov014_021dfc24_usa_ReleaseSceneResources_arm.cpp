/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSceneResources_021dfc24 ov014_021dfc24_usa_ReleaseSceneResources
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

extern "C" void ReleaseSceneResources_021dfc24(u8 *scene) {
  DestroySceneWidgetResources(scene);
  ReleaseImageBuffer(scene + 0x24d8);
  ReleaseImageBuffer(scene + 0x2500);
  for (int i = 0; i < 4; ++i)
    ReleaseImageBuffer(scene + 0x2528 + i * 40);
  ReleaseTileBuffer(scene + 0x25c8);
  for (int i = 0; i < 2; ++i)
    ReleaseTileBuffer(scene + 0x25dc + i * 20);
  ReleaseTileBuffer(scene + 0x2604);
  ReleaseTileBuffer(scene + 0x2618);
  ((SceneWidget *)(scene + 0x38))->release();
  if (*(void **)(scene + 0x24c8)) {
    FreeHeapLocked(*(void **)(scene + 0x24c8));
    *(void **)(scene + 0x24c8) = 0;
  }
  if (*(void **)(scene + 0x24cc)) {
    FreeHeapLocked(*(void **)(scene + 0x24cc));
    *(void **)(scene + 0x24cc) = 0;
  }
  ReleaseWidgetBuffers(scene + 0x7318);
  FreeResourceSlot(gMessageBank, 26);
  FreeResourceSlot(gMessageBank, 27);
}
