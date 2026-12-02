typedef unsigned char u8;
struct Track {
  u8 data[0x110], enabled, pad[3];
};
struct Music {
  u8 header[0xb961];
  Track tracks[2];
};
extern "C" int target_0202e728(Track *);

extern "C" int main_020309f4_usa_IsGameTrackInUse(Music *music, int index) {
  int empty = 0;
  Track *track = &music->tracks[index];
  if (target_0202e728(track) && track->enabled)
    empty = 1;
  return !empty;
}
