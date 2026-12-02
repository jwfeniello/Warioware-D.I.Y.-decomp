typedef unsigned char u8;
typedef signed char s8;
struct Track {
  u8 data[276];
};
extern "C" {
extern u8 target_0219f010[], *target_021cb850, target_021e215c[];
extern s8 target_021e2164[];
void target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int), target_0208c3f0(u8 *, unsigned short);
int target_020b3f68(int, int);
}

extern "C" void ov013_021e177c_usa_PlayChannelPatternPreview(u8 *s, int track,
                                                             int bank,
                                                             int channel,
                                                             int note) {
  u8 *part;
  u8 *player;
  if (!target_0219f010[0xd0])
    return;
  u8 **const game = &target_021cb850;
  part = (u8 *)&((Track *)((*game) + 0x107))[track];
  player = s + 0x2550 + 8 * channel;
  int instrument = (part + channel)[0x10a];
  target_0208e9f8(player, bank, -1, -1, instrument / 8,
                  (instrument % 8) * 25 + note);
  target_0208c368(player, target_021e215c[(part + channel)[0x100]]);
  int pan = target_021e2164[(part + channel)[0x105]];
  target_0208c3d0(player, 65535, pan);
  int speed = (*game)[0x101];
  int tempo = speed == -1 ? 120 : speed * 10 + 60;
  target_0208c3f0(player, target_020b3f68(tempo * 256, 120));
}
