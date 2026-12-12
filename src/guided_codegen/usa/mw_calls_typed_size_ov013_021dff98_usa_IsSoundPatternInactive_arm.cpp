/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSoundPatternInactive_021dff98 ov013_021dff98_usa_IsSoundPatternInactive
#define AreTrackEntriesEmpty target_0202e728
/* NAMES END */
typedef unsigned char u8;
struct Track {
  u8 data[0x110], enabled, pad[3];
};
struct Music {
  u8 header[7];
  Track tracks[2];
};
extern "C" int AreTrackEntriesEmpty(Track *);

extern "C" int IsSoundPatternInactive_021dff98(Music *music,
                                                         int index) {
  int empty = 0;
  Track *track = &music->tracks[index];
  if (AreTrackEntriesEmpty(track) && track->enabled)
    empty = 1;
  return !empty;
}
