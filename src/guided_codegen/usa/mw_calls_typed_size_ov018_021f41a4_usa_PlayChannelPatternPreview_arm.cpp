typedef unsigned char u8;
typedef signed char s8;
struct Track {
  u8 data[276];
};
extern "C" {
extern u8 target_0219f010[], *target_021a2c1c, target_021fef80[];
extern s8 target_021fef78[];
void target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int), target_0208c3f0(u8 *, unsigned short);
int target_020b3f68(int, int);
}

extern "C" {
int target_021f78a0(u8 *);
void target_0200ea20(u8 *, int), target_0200aa2c(u8 *, int);
}

extern "C" void ov018_021f41a4_usa_PlayChannelPatternPreview(u8 *s, int track,
                                                             int bank,
                                                             int channel,
                                                             int note) {
  u8 *part;
  if (!target_0219f010[0xd0])
    return;
  u8 **const game = &target_021a2c1c;
  part = (u8 *)&((Track *)((*game) + 7))[track];
  u8 *player = s + 0x2578 + 8 * channel;
  int instrument = (part + channel)[0x10a];
  target_0208e9f8(player, bank, -1, -1, instrument / 8,
                  (instrument % 8) * 25 + note);
  target_0208c368(player, target_021fef80[(part + channel)[0x100]]);
  int pan = target_021fef78[(part + channel)[0x105]];
  target_0208c3d0(player, 65535, pan);
  int speed = target_021f78a0(s);
  int tempo = speed == -1 ? 120 : speed * 10 + 60;
  target_0208c3f0(player, target_020b3f68(tempo * 256, 120));
  u8 *widget = s + 0xce94 + (channel + 11) * 368;
  target_0200ea20(widget, 1);
  target_0200aa2c(widget + 0xc8, 334);
}
