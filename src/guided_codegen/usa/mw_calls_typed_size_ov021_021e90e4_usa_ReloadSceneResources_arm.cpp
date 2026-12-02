
typedef unsigned char u8;
struct SpriteList {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void remove(u8 *);
};
struct Resources {
  int ids[96];
};
extern "C" {
extern Resources target_021ed694;
extern u8 target_021a0a6c[], target_021a0af8[], target_021a0b48[],
    target_021a0ae4[], target_021a0b34[];
int target_02007eb0(int);
void target_01ff8364(u8 *), target_02008dec(u8 *), target_021ec50c(u8 *),
    target_02007bac(u8 *, int, int, int, int),
    target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *);
}
extern "C" void ov021_021e90e4_usa_ReloadSceneResources(u8 *scene) {
  for (int i = 0; i < 6; i++)
    ((SpriteList *)(scene + 0x2704))->remove(scene + 0x42898 + i * 0x170);
  for (int i = 0; i < 3; i++) {
    target_01ff8364(scene + 0x4232c + i * 40);
    target_02008dec(scene + 0x423f4 + i * 20);
  }
  target_021ec50c(scene);
  target_02007bac(target_021a0a6c + target_02007eb0(20) * 12,
                  target_021ed694.ids[65], 0, 0, 64);
  target_02007bac(target_021a0a6c + target_02007eb0(36) * 12,
                  target_021ed694.ids[95], 0, 0, 64);
  target_02008a28(22, target_021ed694.ids[71], 0, 1);
  target_02008fac(target_021a0af8, 0, scene + 0x42444);
  target_02008a28(38, target_021ed694.ids[77], 0, 1);
  target_02008fac(target_021a0b48, 0, scene + 0x424bc);
  target_02008fac(target_021a0ae4, 0, scene + 0x427dc);
  target_02008fac(target_021a0b34, 0, scene + 0x4287c);
}
