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
extern u8 target_021a2760[];
void target_02035ad4(u8 *), target_01ff8364(u8 *), target_02008dec(u8 *),
    target_0200274c(void *), target_0203b2e8(u8 *), target_0200c390(u8 *, int);
}

extern "C" void ov014_021dfc24_usa_ReleaseSceneResources(u8 *scene) {
  target_02035ad4(scene);
  target_01ff8364(scene + 0x24d8);
  target_01ff8364(scene + 0x2500);
  for (int i = 0; i < 4; ++i)
    target_01ff8364(scene + 0x2528 + i * 40);
  target_02008dec(scene + 0x25c8);
  for (int i = 0; i < 2; ++i)
    target_02008dec(scene + 0x25dc + i * 20);
  target_02008dec(scene + 0x2604);
  target_02008dec(scene + 0x2618);
  ((SceneWidget *)(scene + 0x38))->release();
  if (*(void **)(scene + 0x24c8)) {
    target_0200274c(*(void **)(scene + 0x24c8));
    *(void **)(scene + 0x24c8) = 0;
  }
  if (*(void **)(scene + 0x24cc)) {
    target_0200274c(*(void **)(scene + 0x24cc));
    *(void **)(scene + 0x24cc) = 0;
  }
  target_0203b2e8(scene + 0x7318);
  target_0200c390(target_021a2760, 26);
  target_0200c390(target_021a2760, 27);
}
