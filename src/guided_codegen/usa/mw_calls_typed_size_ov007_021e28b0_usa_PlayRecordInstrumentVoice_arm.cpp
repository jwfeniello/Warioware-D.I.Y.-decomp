typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850, target_021e41f8[], target_0219f010[];
extern signed char target_021e41f0[];
void target_02011960(u8 *, int, int),
    target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int), target_0208c3f0(u8 *, int),
    target_0208c3b0(u8 *, int, int);
int target_020346b8(int, int), target_02034698(int, int);
}

struct ChannelState {
  u8 padding[0x11f40];
  int level;
};
struct AudioState {
  u8 padding[0xf328];
  u8 handles[4][8];
};

extern "C" void ov007_021e28b0_usa_PlayRecordInstrumentVoice(u8 *s, int track,
                                                             int sequence,
                                                             int channel,
                                                             int note) {
  u8 strength;
  u8 pan;

  u8 *voice = (*(u8 **)(s + 0x11fb0)) + 0x107 + track * 0x114;
  strength = (voice + channel)[0x100];
  u8 level = (target_021e41f8[strength] * (*(int *)(s + 0x11f34))) >> 12;
  pan = (voice + channel)[0x105];
  if (level) {
    if (pan <= 2)
      target_02011960(s + 0xaa84, 0, 1);
    if (pan >= 2)
      target_02011960(s + 0xabf4, 0, 1);
  }
  if (strength)
    ((int *)(s + 0x11f40))[channel] = strength << 12;
  if (((int *)(s + 0x11f40))[channel] > 16384)
    ((int *)(s + 0x11f40))[channel] = 16384;
  if (target_0219f010[208]) {
    int instrument = (voice + channel)[0x10a];
    target_0208e9f8(((AudioState *)s)->handles[channel], sequence, -1, -1,
                    instrument / 8, note + (instrument % 8) * 25);
    target_0208c368(((AudioState *)s)->handles[channel], level);
    target_0208c3d0(((AudioState *)s)->handles[channel], 65535,
                    target_021e41f0[pan]);
    int tempo;
    int speed;
    int pitch;
    u8 *output;
    tempo = ((*(u8 **)(s + 0x11fb0)))[257];
    tempo = tempo == -1 ? 120 : tempo * 10 + 60;
    target_0208c3f0(((AudioState *)s)->handles[channel],
                    (unsigned short)((tempo << 8) / 120));
  }
}
