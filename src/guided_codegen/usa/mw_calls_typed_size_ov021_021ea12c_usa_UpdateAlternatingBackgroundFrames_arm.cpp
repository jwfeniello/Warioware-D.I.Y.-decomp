typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021a0ad0[],
    target_021a0ae4[], target_021a0af8[], target_021a0b34[], target_021a0b48[];
extern void *target_021ed6b0[], *target_021ed6c0[], *target_021ed6f0[],
    *target_021ed770[];
int target_02007eb0(int), target_020b3f68(int, int);
void target_02007bac(void *, void *, int, int, int),
    target_02008a28(int, void *, int, int),
    target_02008fac(void *, int, void *), target_0200ea20(void *, int);
}

extern "C" void
ov021_021ea12c_usa_UpdateAlternatingBackgroundFrames(u8 *scene, int timer) {
  int frame;
  int offset;
  int phase;

  frame = timer >> 0xC;
  if (frame < 0xF) {
    phase = 0;
  } else if (frame < 0x16) {
    phase = 1;
  } else if (frame < 0x1D) {
    phase = 2;
  } else if (frame < 0x24) {
    phase = 3;
  } else if (frame < 0x2C) {
    phase = 2;
  } else if (frame < 0x34) {
    phase = 3;
  } else if (frame < 0x3C) {
    phase = 2;
  } else if (frame < 0x44) {
    phase = 3;
  } else if (frame < 0x4B) {
    phase = 2;
  } else if (frame < 0x52) {
    phase = 1;
  } else {
    phase = 0;
  }
  target_02007bac((void *)((0xC * target_02007eb0(0x14)) + target_021a0a6c),
                  target_021ed6b0[phase], 0, 0, 0x40U);
  target_02007bac((void *)((0xC * target_02007eb0(0x24)) + target_021a0a6c),
                  target_021ed6f0[phase], 0, 0, 0x40U);
  target_02008a28(0x16, target_021ed770[phase], 0, 1);
  offset = phase * 0x14;
  target_02008fac(target_021a0af8, 0, scene + 0x42534 + offset);
  target_02008a28(0x26, target_021ed6c0[phase], 0, 1);
  target_02008fac(target_021a0b48, 0, scene + 0x42584 + offset);
  if (frame > 0x64) {
    (*(int *)(target_020c94f4 + 0x10)) =
        (int)((*(int *)(target_020c94f4 + 0x10)) | 2);
    if (frame > 0x67) {
      target_02008fac(target_021a0ae4, 0, scene + 0x42778);
    } else {
      target_02008fac(target_021a0ae4, 0, scene + 0x42764);
    }
    (*(signed char *)(target_021a0ad0 + 0x24)) = 1;
  }
  if (frame <= 0x5C) {
    return;
  }
  (*(int *)(target_020c94f4 + 0x138)) =
      (int)((*(int *)(target_020c94f4 + 0x138)) | 2);
  if (frame > 0x62) {
    target_02008fac(target_021a0b34, 0, scene + 0x4287C);
  } else if (frame > 0x5F) {
    target_02008fac(target_021a0b34, 0, scene + 0x42868);
  } else {
    target_02008fac(target_021a0b34, 0, scene + 0x42854);
  }
  (*(signed char *)(target_021a0ad0 + 0x74)) = 1;
}
