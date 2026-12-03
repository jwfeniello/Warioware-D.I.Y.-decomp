struct Record {
  int value, pad[4];
};
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[];
extern short target_021ef900[], target_021ef908[];
extern int target_020c0b70;
int target_020b3f68(int, int), target_021ef6ec(void *, int, int);
void target_0200aa2c(void *, int), target_0200ea20(void *, int),
    target_021ef674(void *, int), target_021ef748(void *, int);
}
extern "C" {
void target_0200aa6c(void *, int), target_02005ba4(void *, int),
    target_021ef100(void *, int), target_021ef200(void *, int),
    target_021ef180(void *, int), target_021ef2e0(void *, int),
    target_021ef5f8(void *, int);
int target_0200c51c(int, int, int, int, int),
    target_0200c4e8(int, int, int, int, int),
    target_0200c558(int, int, int, int, int),
    target_0200c4b8(int, int, int, int, int);
}
extern "C" {
extern Record target_021efc28[], target_021efc2c[], target_021efc30[],
    target_021efc34[], target_021efc38[];
}

extern "C" void ov024_021ed19c_usa_AdvanceSceneSelectionExit(u8 *scene,
                                                             int timer) {
  int position;
  int frame;

  int k;
  int j;

  frame = timer >> 0xC;
  if (frame > 0x41) {
    target_0200ea20(scene + 0x44018, 0);
  } else if (frame > 0x28) {
    target_0200aa6c(scene + 0x43280,
                    target_021ef6ec(scene, (*(int *)(scene + 0x411F4)), 9));
    target_0200aa6c(scene + 0x440E0, 0x3F);
    target_0200ea20(scene + 0x44018, 1);
  }
  if ((frame >= 0x10) && (frame <= 0x28)) {
    k = 0;
    do {
      target_0200ea20((void *)((k * 0x170) + (scene + 0x43328)), 1);
      k += 1;
    } while (k < 2);
    position = target_0200c4e8(frame, 0x10, 0x28, 0x1C8000, 0x7A000);
    (*(int *)(scene + 0x44754)) = position;
    target_021ef748(scene, ((*(int *)(scene + 0x44754)) >> 0xC));
  } else {
    j = 0;
    do {
      target_0200ea20((void *)((j * 0x170) + (scene + 0x43328)), 0);
      j += 1;
    } while (j < 2);
  }
  {
    short y = (short)(((int)(*(int *)(scene + 0x44754)) >> 0xC) - 0x4A);
    *(short *)(scene + 0x4419C) = 0x80;
    *(short *)(scene + 0x4419E) = y;
  }
  if (frame > 0x41) {
    target_0200ea20(scene + 0x44188, 0);
  } else if (frame > 0x28) {
    target_0200aa6c(scene + 0x44250, 0xA);
  }
  if (frame >= 0x63) {
    (*(short *)(scene + 0x4447C)) =
        (short)target_0200c4e8(frame, 0x63, 0x69, 0x80, -0x80);
  } else if ((frame < 9) && (frame >= 1)) {
    (*(short *)(scene + 0x4447C)) = target_0200c558(frame, 1, 8, 0x180, 0x80);
    target_0200ea20(scene + 0x44468, 1);
  }
  (*(int *)(scene + 0x44748)) = target_0200c4b8(
      frame, 0, 0xF0, (*(int *)(scene + 0x4474C)), (*(int *)(scene + 0x44750)));
  for (int i = 0; i < 14; ++i) {
    if (frame <= (int)target_021efc28[i].value) {
      target_021ef100(scene, target_021efc2c[i].value);
      target_021ef200(scene, target_021efc30[i].value);
      target_021ef180(scene, target_021efc34[i].value);
      target_021ef2e0(scene, target_021efc38[i].value);
      target_021ef5f8(scene, 1);
      return;
    }
  }
}
