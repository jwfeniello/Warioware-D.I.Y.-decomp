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

extern "C" void ov008_021dfc30_usa_ReleaseSceneResources(u8 *scene) {
  target_02035ad4(scene);
  target_01ff8364(scene + 0x22528);
  for (int i = 0; i < 2; i++)
    target_01ff8364(scene + 0x224d8 + i * 40);
  for (int i = 0; i < 4; i++)
    target_01ff8364(scene + 0x22550 + i * 40);
  target_02008dec(scene + 0x225f0);
  target_02008dec(scene + 0x22604);
  target_02008dec(scene + 0x22618);
  target_02008dec(scene + 0x2262c);
  target_02008dec(scene + 0x22640);
  ((SceneWidget *)(scene + 0x38))->release();
  if (*(void **)(scene + 0x224c8)) {
    target_0200274c(*(void **)(scene + 0x224c8));
    *(void **)(scene + 0x224c8) = 0;
  }
  if (*(void **)(scene + 0x224cc)) {
    target_0200274c(*(void **)(scene + 0x224cc));
    *(void **)(scene + 0x224cc) = 0;
  }
  target_0203b2e8(scene + 0x2fb50);
  for (int i = 0; i < 4; i++)
    target_01ff8364(scene + 0x22550 + i * 40);
  target_0200c390(target_021a2760, 3);
  target_0200c390(target_021a2760, 4);
}
