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
extern Record target_021ef958[], target_021ef95c[], target_021ef960[],
    target_021ef964[], target_021ef968[];
}

extern "C" void ov024_021ecf38_usa_AdvanceSceneSelectionEntrance(u8 *scene,
                                                                 int timer) {
  int position;
  int frame;

  int k;
  int j;

  frame = timer >> 0xC;
  if (frame >= 0x2E) {
    target_0200aa6c(scene + 0x43280,
                    target_021ef6ec(scene, (*(int *)(scene + 0x411F4)) + 1, 7));
  } else if (frame >= 0x15) {
    target_0200aa6c(scene + 0x43280,
                    target_021ef6ec(scene, (*(int *)(scene + 0x411F4)) + 1, 2));
  } else if (frame >= 0x10) {
    target_0200aa6c(scene + 0x43280,
                    target_021ef6ec(scene, (*(int *)(scene + 0x411F4)) + 1, 1));
  }
  if ((*(int *)(scene + 0x411F4)) != 0) {
    if (frame >= 0x24) {
      k = 0;
      do {
        target_0200ea20((void *)((k * 0x170) + (scene + 0x43328)), 1);
        k += 1;
      } while (k < 2);
      position = target_0200c51c(frame, 0x24, 0x3C, 0x72000, 0x1E0000);
      (*(int *)(scene + 0x44754)) = position;
      target_021ef748(scene, ((*(int *)(scene + 0x44754)) >> 0xC));
      if ((*(u8 *)(scene + 0x46307)) == 0) {
        target_02005ba4(scene + 0x462fc, 300);
        (*(u8 *)(scene + 0x46307)) = 1U;
      }
    } else if (frame >= 0x15) {
      j = 0;
      do {
        target_0200ea20((void *)((j * 0x170) + (scene + 0x43328)), 1);
        j += 1;
      } while (j < 2);
    }
  }
  if (frame >= 0x15) {
    target_0200aa6c(scene + 0x43F70, 0x18);
    target_0200ea20(scene + 0x43EA8, 1);
  }
  if (frame <= 0x28) {
    (*(int *)(scene + 0x44748)) =
        target_0200c558(frame, 0, 0x28, (*(int *)(scene + 0x4474C)),
                        (*(int *)(scene + 0x44750)));
  }
  for (int i = 0; i < 4; ++i) {
    if (frame <= (int)target_021ef958[i].value) {
      target_021ef100(scene, target_021ef95c[i].value);
      target_021ef200(scene, target_021ef960[i].value);
      target_021ef180(scene, target_021ef964[i].value);
      target_021ef2e0(scene, target_021ef968[i].value);
      target_021ef5f8(scene, 1);
      return;
    }
  }
}
