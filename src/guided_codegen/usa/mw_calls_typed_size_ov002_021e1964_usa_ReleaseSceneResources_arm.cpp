/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSceneResources_021e1964 ov002_021e1964_usa_ReleaseSceneResources
#define FreeHeapLocked target_0200274c
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseWidgetBuffers target_0203b2e8
#define FreeDynamicBuffer target_020079c0
#define ReleaseTextKeyboardResources target_0203dc58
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
void DestroySceneWidgetResources(u8 *), ReleaseImageBuffer(u8 *), ReleaseTileBuffer(u8 *),
    FreeHeapLocked(void *), ReleaseWidgetBuffers(u8 *), FreeResourceSlot(u8 *, int);
}

extern "C" {
void FreeDynamicBuffer(u8 *), ReleaseTextKeyboardResources(u8 *);
}

extern "C" void ReleaseSceneResources_021e1964(u8 *scene) {
  DestroySceneWidgetResources(scene);
  for (int i = 0; i < 4; i++) {
    ReleaseImageBuffer(scene + 0x24f8 + i * 40);
    ReleaseImageBuffer(scene + 0x2598 + i * 40);
  }
  ReleaseImageBuffer(scene + 0x2638);
  ReleaseImageBuffer(scene + 0x2660);
  ReleaseImageBuffer(scene + 0x2688);
  for (int i = 0; i < 4; i++)
    ReleaseTileBuffer(scene + 0x26b0 + i * 20);
  ReleaseTileBuffer(scene + 0x2700);
  ReleaseTileBuffer(scene + 0x2714);
  ReleaseTileBuffer(scene + 0x2728);
  ReleaseTileBuffer(scene + 0x273c);
  FreeDynamicBuffer(scene + 0x2750);
  ((SceneWidget *)(scene + 0x12854))->clear();
  ((SceneWidget *)(scene + 0x170e8))->clear();
  ReleaseTextKeyboardResources(scene + 0x18128);
  ReleaseWidgetBuffers(scene + 0x225e4);
  ((SceneWidget *)(scene + 0x38))->release();
  if (*(void **)(scene + 0x24c8)) {
    FreeHeapLocked(*(void **)(scene + 0x24c8));
    *(void **)(scene + 0x24c8) = 0;
  }
  if (*(void **)(scene + 0x24cc)) {
    FreeHeapLocked(*(void **)(scene + 0x24cc));
    *(void **)(scene + 0x24cc) = 0;
  }
  if (*(void **)(scene + 0x24d8)) {
    FreeHeapLocked(*(void **)(scene + 0x24d8));
    *(void **)(scene + 0x24d8) = 0;
  }
  if (*(void **)(scene + 0x24dc)) {
    FreeHeapLocked(*(void **)(scene + 0x24dc));
    *(void **)(scene + 0x24dc) = 0;
  }
  if (*(void **)(scene + 0x24e8)) {
    FreeHeapLocked(*(void **)(scene + 0x24e8));
    *(void **)(scene + 0x24e8) = 0;
  }
  if (*(void **)(scene + 0x24ec)) {
    FreeHeapLocked(*(void **)(scene + 0x24ec));
    *(void **)(scene + 0x24ec) = 0;
  }
  FreeResourceSlot(gMessageBank, 5);
  FreeResourceSlot(gMessageBank, 6);
}
