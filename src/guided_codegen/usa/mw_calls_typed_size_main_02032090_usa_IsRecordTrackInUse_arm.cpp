typedef unsigned char u8;
struct Track {
  u8 data[0x110], enabled, pad[3];
};
struct Music {
  u8 header[0x107];
};
extern "C" int target_0202e728(Track *);

extern "C" int main_02032090_usa_IsRecordTrackInUse(Music *music, int index) {
  int empty = 0;
  Track *track = ((Track *)(music + 1)) + index;
  if (target_0202e728(track) && track->enabled)
    empty = 1;
  return !empty;
}
