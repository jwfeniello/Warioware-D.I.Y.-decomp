typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[], target_020b7d50[];
extern signed char target_020b7d58[];
int target_02031538(u8 *, int, int), target_0203154c(u8 *, int, int),
    target_02031580(u8 *, int), target_02031560(u8 *, int);
u8 target_02031570(u8 *, int);
void target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int), target_0208c3f0(u8 *, int),
    target_0208c3b0(u8 *, int, int);
}

extern "C" void main_02033c84_usa_PlayMicrogameMusicStep(u8 *scene, int beat,
                                                         int tempo,
                                                         int mirror) {
  if (!scene[0x1184] || !(*(u8 **)(scene + 4)) || !target_0219f010[0xd0])
    return;
  beat %= 32;
  unsigned short speed = (tempo << 8) / 120;
  for (int i = 0; i < 4; i++) {
    int note = target_02031538((*(u8 **)(scene + 4)), i, beat);
    if (note != -1) {
      int instrument = target_02031580((*(u8 **)(scene + 4)), i);
      target_0208e9f8(scene + 0x1098 + i * 8, i + 11, -1, -1, instrument / 8,
                      (instrument % 8) * 25 + note);
      target_0208c368(
          scene + 0x1098 + i * 8,
          target_020b7d50[target_02031560((*(u8 **)(scene + 4)), i)]);
      u8 pan = target_02031570((*(u8 **)(scene + 4)), i);
      if (mirror)
        pan = 4 - pan;
      if (pan > 5)
        pan = 5;
      target_0208c3d0(scene + 0x1098 + i * 8, 65535, target_020b7d58[pan]);
      int pitch = ((tempo * 384) / 120 - 384) & ~63;
      target_0208c3f0(scene + 0x1098 + i * 8, speed);
      target_0208c3b0(scene + 0x1098 + i * 8, 65535, pitch);
    }
  }
  for (int i = 0; i < 4; i++) {
    int note = target_0203154c((*(u8 **)(scene + 4)), i, beat);
    if (note != -1) {
      int instrument = target_02031580((*(u8 **)(scene + 4)), 4);
      u8 *handle = scene + 0x10b8;
      target_0208e9f8(handle, 15, -1, -1, 6, instrument * 14 + note);
      target_0208c368(
          handle, target_020b7d50[target_02031560((*(u8 **)(scene + 4)), 4)]);
      u8 pan = target_02031570((*(u8 **)(scene + 4)), 4);
      if (mirror)
        pan = 4 - pan;
      if (pan > 5)
        pan = 5;
      target_0208c3d0(handle, 65535, target_020b7d58[pan]);
      int pitch = ((tempo * 384) / 120 - 384) & ~63;
      target_0208c3f0(handle, speed);
      target_0208c3b0(handle, 65535, pitch);
    }
  }
}
