typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0a6c[], target_021a0ad0[],
    target_021a0ae4[], target_021a0af8[], target_021a0b34[], target_021a0b48[];
extern void *target_021ed798[], *target_021ed7b0[], *target_021ed7c8[],
    *target_021ed810[];
int target_02007eb0(int), target_020b3f68(int, int);
void target_02007bac(void *, void *, int, int, int),
    target_02008a28(int, void *, int, int),
    target_02008fac(void *, int, void *), target_0200ea20(void *, int);
}

extern "C" void ov021_021e9464_usa_UpdateOpeningBackgroundFrames(u8 *scene,
                                                                 int timer) {
  int frame;
  int offset;
  int bottom;
  int i;
  int phase;

  frame = timer >> 0xC;
  if (frame >= 0x1E) {
    phase = 5;
  } else {
    phase = target_020b3f68(frame, 5);
  }
  if (phase == 5) {
    i = 0;
    do {
      target_0200ea20((void *)((i * 0x170) + (scene + 0x43138)), 1);
      i += 1;
    } while (i < 3);
  }
  target_02007bac((void *)((0xC * target_02007eb0(0x14)) + target_021a0a6c),
                  target_021ed798[phase], 0, 0, 0x40U);
  target_02007bac((void *)((0xC * target_02007eb0(0x24)) + target_021a0a6c),
                  target_021ed810[phase], 0, 0, 0x40U);
  target_02008a28(0x16, target_021ed7b0[phase], 0, 1);
  offset = phase * 0x14;
  target_02008fac(target_021a0af8, 0, scene + 0x42444 + offset);
  target_02008a28(0x26, target_021ed7c8[phase], 0, 1);
  target_02008fac(target_021a0b48, 0, scene + 0x424BC + offset);
  if (frame < 0x1E) {
    phase = target_020b3f68(frame, 5);
  } else if (frame >= 0x71) {
    (*(int *)(target_020c94f4 + 0x10)) =
        (int)((*(int *)(target_020c94f4 + 0x10)) & ~2);
  } else {
    phase = 0;
  }
  target_02008fac(target_021a0ae4, 0,
                  (void *)((phase * 0x14) + (scene + 0x427DC)));
  bottom = 1;
  (*(signed char *)(target_021a0ad0 + 0x24)) = 1;
  if (frame < 0x71) {
    bottom = 2;
  } else if (frame >= 0x74) {
    bottom = 0;
  }
  target_02008fac(target_021a0b34, 0,
                  (void *)((bottom * 0x14) + (scene + 0x42854)));
  (*(signed char *)(target_021a0ad0 + 0x74)) = 1;
}
