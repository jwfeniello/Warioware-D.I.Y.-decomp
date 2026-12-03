typedef unsigned char u8;
typedef signed char s8;
struct Track {
  u8 data[276];
};
extern "C" {
extern u8 target_021fb128[];
extern s8 target_021fb120[];
void target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int), target_0208c3f0(u8 *, unsigned short);
int target_020b3f68(int, int);
}

extern "C" void ov018_021de4fc_usa_PlayInstrumentPatternPreview(
    u8 *song, int track, int channel, int speed, int note, u8 *player, int bank,
    u8 fixedVolume, u8 quiet) {
  u8 *part = ((Track *)(song + 7))[track].data;
  int instrument = (part + channel)[0x10a];
  target_0208e9f8(player, bank, -1, -1, instrument / 8,
                  (instrument % 8) * 25 + note);
  if (fixedVolume) {
    target_0208c368(player, 127);
    target_0208c3d0(player, 65535, 0);
  } else {
    unsigned volume;
    int index = (part + channel)[0x100];
    if (quiet)
      volume = (unsigned)target_021fb128[index] >> 1;
    else
      volume = target_021fb128[index];
    target_0208c368(player, volume);
    target_0208c3d0(player, 65535, target_021fb120[(part + channel)[0x105]]);
  }
  target_0208c3f0(player, target_020b3f68((speed * 10 + 60) * 256, 120));
}
