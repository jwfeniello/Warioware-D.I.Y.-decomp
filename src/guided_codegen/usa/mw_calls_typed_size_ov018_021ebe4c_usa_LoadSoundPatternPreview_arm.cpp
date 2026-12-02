typedef unsigned char u8;
struct PatternPair {
  u8 patterns[552];
};
extern "C" {
u8 *target_02002730(int, int);
void target_0202e7c0(u8 *), target_02001304(int, u8 *),
    target_0202d79c(u8 *, int, int), target_0200274c(u8 *),
    target_021eaa44(u8 *);
}

extern "C" void ov018_021ebe4c_usa_LoadSoundPatternPreview(u8 *scene,
                                                           int item) {
  u8 *buffer = target_02002730(65536, 1);
  target_0202e7c0(buffer);
  target_02001304(item, buffer);
  target_0202d79c(buffer, 0, 0);
  u8 *song = buffer + 0xb95a;
  scene[0x2b77a] = song[0];
  scene[0x2b77b] = song[1];
  scene[0x2b77c] = song[2];
  scene[0x2b77d] = song[3];
  scene[0x2b77e] = song[4];
  scene[0x2b77f] = song[5];
  scene[0x2b780] = song[6];
  *(PatternPair *)(scene + 0x2b781) = *(PatternPair *)(song + 7);
  if (buffer)
    target_0200274c(buffer);
  target_021eaa44(scene);
}
