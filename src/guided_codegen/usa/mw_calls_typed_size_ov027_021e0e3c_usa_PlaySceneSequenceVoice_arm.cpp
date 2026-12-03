typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850, target_021e1454[], target_0219f010[];
extern signed char target_021e145c[];
void target_02011960(u8 *, int, int),
    target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int), target_0208c3f0(u8 *, int),
    target_0208c3b0(u8 *, int, int);
int target_020346b8(int, int), target_02034698(int, int);
}

extern "C" void ov027_021e0e3c_usa_PlaySceneSequenceVoice(u8 *s, int track,
                                                          int sequence,
                                                          int note) {
  u8 strength;
  u8 pan;
  u8 **record = &target_021cb850;
  u8 *voice = *record + 0x107 + track * 0x114;
  strength = voice[0x104];
  u8 level = (target_021e1454[strength] * (*(int *)(s + 0xd1c0))) >> 12;
  pan = voice[0x109];
  if (level) {
    if (pan <= 2)
      target_02011960(s + 0xa4f0, 0, 1);
    if (pan >= 2)
      target_02011960(s + 0xa660, 0, 1);
  }
  if (strength)
    *(int *)(s + 0xd180) = strength << 12;
  if (*(int *)(s + 0xd180) > 16384)
    *(int *)(s + 0xd180) = 16384;
  if (target_0219f010[208]) {
    target_0208e9f8(s + 0xd14c, sequence, -1, -1, 6, note + voice[0x10e] * 14);
    target_0208c368(s + 0xd14c, level);
    target_0208c3d0(s + 0xd14c, 65535, target_021e145c[pan]);
    int tempo = (*record)[257];
    tempo = tempo == -1 ? 120 : tempo * 10 + 60;
    int speed = target_020346b8(tempo, *(int *)(s + 0xd1d0));
    target_0208c3f0(s + 0xd14c, target_02034698(tempo, *(int *)(s + 0xd1d0)));
    target_0208c3b0(s + 0xd14c, 65535, speed);
  }
}
