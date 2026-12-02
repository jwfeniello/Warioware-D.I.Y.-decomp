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
extern u8 target_021a2760[];
void target_02035ad4(u8 *), target_01ff8364(u8 *), target_02008dec(u8 *),
    target_0200274c(void *), target_0203b2e8(u8 *), target_0200c390(u8 *, int);
}

extern "C" {
void target_020079c0(u8 *), target_0203dc58(u8 *);
}

extern "C" void ov002_021e1964_usa_ReleaseSceneResources(u8 *scene) {
  target_02035ad4(scene);
  for (int i = 0; i < 4; i++) {
    target_01ff8364(scene + 0x24f8 + i * 40);
    target_01ff8364(scene + 0x2598 + i * 40);
  }
  target_01ff8364(scene + 0x2638);
  target_01ff8364(scene + 0x2660);
  target_01ff8364(scene + 0x2688);
  for (int i = 0; i < 4; i++)
    target_02008dec(scene + 0x26b0 + i * 20);
  target_02008dec(scene + 0x2700);
  target_02008dec(scene + 0x2714);
  target_02008dec(scene + 0x2728);
  target_02008dec(scene + 0x273c);
  target_020079c0(scene + 0x2750);
  ((SceneWidget *)(scene + 0x12854))->clear();
  ((SceneWidget *)(scene + 0x170e8))->clear();
  target_0203dc58(scene + 0x18128);
  target_0203b2e8(scene + 0x225e4);
  ((SceneWidget *)(scene + 0x38))->release();
  if (*(void **)(scene + 0x24c8)) {
    target_0200274c(*(void **)(scene + 0x24c8));
    *(void **)(scene + 0x24c8) = 0;
  }
  if (*(void **)(scene + 0x24cc)) {
    target_0200274c(*(void **)(scene + 0x24cc));
    *(void **)(scene + 0x24cc) = 0;
  }
  if (*(void **)(scene + 0x24d8)) {
    target_0200274c(*(void **)(scene + 0x24d8));
    *(void **)(scene + 0x24d8) = 0;
  }
  if (*(void **)(scene + 0x24dc)) {
    target_0200274c(*(void **)(scene + 0x24dc));
    *(void **)(scene + 0x24dc) = 0;
  }
  if (*(void **)(scene + 0x24e8)) {
    target_0200274c(*(void **)(scene + 0x24e8));
    *(void **)(scene + 0x24e8) = 0;
  }
  if (*(void **)(scene + 0x24ec)) {
    target_0200274c(*(void **)(scene + 0x24ec));
    *(void **)(scene + 0x24ec) = 0;
  }
  target_0200c390(target_021a2760, 5);
  target_0200c390(target_021a2760, 6);
}
