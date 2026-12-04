typedef unsigned char u8;
struct SceneLoop;
struct SceneLoop {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void update(int);
  virtual void slot9();
  virtual void slot10();
  virtual void draw();
  u8 data[0x19];
  u8 needsService;
  u8 resetEnabled;
};
struct RuntimeFlags {
  u8 unused[4], active;
  unsigned char low : 2, reset : 1, middle : 4, paused : 1;
};
extern "C" {
extern RuntimeFlags target_021a2b3c;
extern u8 target_020c94f4[], target_020c975c[], target_0219f920[],
    target_020c88a4[], target_021a0a6c[], target_021a0ad0[], target_021a0b70[],
    target_020c97d8[], target_020ca010[];
extern void *target_021a2b34;
void target_02094be8(), target_0209528c(int), target_02003e9c(void *),
    target_02007558(void *), target_02027ed0(SceneLoop *),
    target_02027f3c(SceneLoop *, int);
void *target_020263a8();
void target_020263c8(void *), target_02004d94(void *), target_020029a0(void *),
    target_02007e4c(void *), target_02009c10(void *), target_0200ad84(void *),
    target_0200aeac(void *), target_0200afa8(void *), target_02004e3c(void *),
    target_0201dc48(void *), target_020269c0(void *), target_02005070(void *),
    target_02005ec8(void *);
}

extern "C" void main_02027d34_usa_RunSceneLoop(SceneLoop *scene) {
  enum { ResetButtons = 0x30c, OneFrame = 1 << 12 };
  for (;;) {
    if (target_021a2b3c.reset && !target_021a2b3c.active &&
        scene->resetEnabled && (*(int *)target_020c975c & ResetButtons) == ResetButtons) {
      *(volatile u8 *)(target_020c975c + 0x78) = 1;
      *(volatile int *)(target_020c94f4 + 0xc) = -16;
      *(int *)(target_020c94f4 + 0x134) = -16;
      // Wait for VBlank before stopping DMA on channels 0 and 1.
      target_02094be8();
      target_0209528c(0);
      target_0209528c(1);
      target_02003e9c(target_020c94f4);
      target_02007558(target_0219f920);
      target_02027ed0(scene);
      target_02027f3c(scene, 0);
    }
    if (!target_021a2b3c.active || !target_021a2b3c.paused)
      scene->update(OneFrame);
    // Drawing and frame services also run while scene updates are paused.
    scene->draw();
    if (target_020263a8()) {
      target_020263c8(target_020263a8());
    }
    // Synchronize display, palette, background and sprite updates to VBlank.
    scene->needsService = 1;
    target_02094be8();
    target_02004d94(target_020c94f4);
    target_02003e9c(target_020c94f4);
    target_020029a0(target_020c88a4);
    target_02007e4c(target_021a0a6c);
    target_02009c10(target_021a0ad0);
    target_0200ad84(target_021a0b70);
    target_0200aeac(target_021a0b70);
    target_0200afa8(target_021a0b70);
    target_02004e3c(target_020c975c);
    if (target_021a2b34)
      target_0201dc48(target_021a2b34);
    target_020269c0(&target_021a2b3c);  // Update the lid state.
    target_02005070(target_020c97d8);
    target_02005ec8(target_020ca010);  // Advance the sound volume fade.
  }
}
