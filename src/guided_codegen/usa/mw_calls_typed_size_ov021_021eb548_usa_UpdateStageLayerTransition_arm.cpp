typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_021ee15c[], target_021a0a6c[], target_021eee54[],
    target_021ee248[];
int target_02007eb0(int);
void target_0200136c(void *), target_02005bb0(void *, int),
    target_02005b84(void *, int), target_020118bc(void *, int, int, int),
    target_0200aa2c(void *, int), target_02010eb0(void *, void *),
    target_02007b0c(void *, void *, int), target_02007a58(void *, void *, int);
}
extern "C" {
extern int target_020c0b70;
extern u8 target_020c94f4[], target_021a0af8[], target_021a0b48[];
void target_021ece3c(void *), target_021ed220(void *, int),
    target_021ed250(void *, int), target_0200ea20(void *, int),
    target_01ff87cc(void *, int, int),
    target_0200906c(void *, int, int, int, int, void *, int, int);
int target_020b3f68(int, int);
}
struct WidgetPosition {
  short x, y;
};
static inline void place(WidgetPosition *w, short x, short y) {
  w->x = x;
  w->y = y;
}

template <class A0, class A1, class A2>
inline void updatePalette(const A0 &v0, A1 v1, A2 v2) {
  target_02007a58(v0, v1, v2);
}

extern "C" void ov021_021eb548_usa_UpdateStageLayerTransition(u8 *scene,
                                                              int timer) {
  short y;
  int frame;
  int i;
  int elapsed;
  int elapsed2;

  frame = timer >> 0xC;
  if (frame < 0xAB) {
    if (((*(u8 *)(scene + 0x4619C)) == 0) &&
        (frame >= (int)(0x96 - target_020b3f68(0xB40, target_020c0b70)))) {
      target_021ece3c(scene);
    }
    if (frame > 0x96) {
      elapsed = frame - 0x96;
      target_021ed220(scene, (elapsed / 2) + 6);
    }
  } else {
    if ((*(u8 *)(scene + 0x4619D)) == 0) {
      target_0200ea20(scene + 0x2704, 0);
      (*(int *)(target_020c94f4 + 0x10)) =
          (int)((*(int *)(target_020c94f4 + 0x10)) & ~2);
      (*(int *)(target_020c94f4 + 0x138)) =
          (int)((*(int *)(target_020c94f4 + 0x138)) & ~2);
      target_0200136c(target_021ee15c);
      target_02007a58((0xC * target_02007eb0(0x14)) + target_021a0a6c,
                      target_021ee248, 0);
      updatePalette((0xC * target_02007eb0(0x24)) + target_021a0a6c,
                         target_021ee248, 0);
      target_01ff87cc(scene + 0x423A4, 0x16, 0);
      target_0200906c(target_021a0af8, 0, 0, 0x20U, 0x18U, scene + 0x42430, 0,
                      0x19);
      target_01ff87cc(scene + 0x423A4, 0x26, 0);
      target_0200906c(target_021a0b48, 0, 0, 0x20U, 0x18U, scene + 0x42430, 0,
                      0);
      target_0200ea20(scene + 0x44DF8, 1);
      target_0200aa2c(scene + 0x44D50, 9);
      (*(volatile short *)(scene + 0x44C9C)) = 0x80;
      (*(volatile short *)(scene + 0x44C9E)) = 0x4D;
      target_0200ea20(scene + 0x44C88, 0);
      i = 0;
      do {
        target_0200ea20((void *)((i * 0x170) + (scene + 0x43138)), 0);
        i += 1;
      } while (i < 3);
      target_0200ea20(scene + 0x44B18, 0);
      (*(u8 *)(scene + 0x4619D)) = 1U;
    }
    elapsed2 = frame - 0xAB;
    target_021ed250(scene, (elapsed2 / 2) - 0x10);
    if (frame >= 0x10) {
      target_0200ea20(scene + 0x44C88, 1);
      y = (*(short *)(scene + 0x44C9E)) + 3;
      if ((int)y > 0xD9) {
        y = 0xD9;
      }
      (*(short *)(scene + 0x44C9E)) = y;
    }
  }
  if (((*(u8 *)(scene + 0x4619C)) == 0) &&
      (frame >= (int)(0xF0 - target_020b3f68(0xB40, target_020c0b70)))) {
    target_021ece3c(scene);
  }
}