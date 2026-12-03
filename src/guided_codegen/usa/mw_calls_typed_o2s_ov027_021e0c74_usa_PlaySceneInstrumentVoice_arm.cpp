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

struct ChannelState {
  u8 padding[0xd170];
  int level;
};
struct AudioState {
  u8 padding[0xd12c];
  u8 handles[4][8];
};

extern "C" void ov027_021e0c74_usa_PlaySceneInstrumentVoice(u8 *s, int track,
                                                            int sequence,
                                                            int channel,
                                                            int note) {
  u8 strength;
  u8 pan;
  u8 **record = &target_021cb850;
  u8 *voice = *record + 0x107 + track * 0x114;
  strength = (voice + channel)[0x100];
  u8 level = (target_021e1454[strength] * (*(int *)(s + 0xd1c0))) >> 12;
  pan = (voice + channel)[0x105];
  if (level) {
    if (pan <= 2)
      target_02011960(s + 0xa4f0, 0, 1);
    if (pan >= 2)
      target_02011960(s + 0xa660, 0, 1);
  }
  if (strength)
    ((int *)(s + 0xd170))[channel] = strength << 12;
  if (((int *)(s + 0xd170))[channel] > 16384)
    ((int *)(s + 0xd170))[channel] = 16384;
  if (target_0219f010[208]) {
    int instrument = (voice + channel)[0x10a];
    target_0208e9f8(((AudioState *)s)->handles[channel], sequence, -1, -1,
                    instrument / 8, note + (instrument % 8) * 25);
    target_0208c368(((AudioState *)s)->handles[channel], level);
    target_0208c3d0(((AudioState *)s)->handles[channel], 65535,
                    target_021e145c[pan]);
    int tempo;
    int speed;
    int pitch;
    u8 *output;
    tempo = (*record)[257];
    tempo = tempo == -1 ? 120 : tempo * 10 + 60;
    speed = target_020346b8(tempo, *(int *)(s + 0xd1d0));
    pitch = target_02034698(tempo, *(int *)(s + 0xd1d0));
    output = s + 0xd12c + channel * 8;
    target_0208c3f0(output, pitch);
    target_0208c3b0(output, 65535, speed);
  }
}
