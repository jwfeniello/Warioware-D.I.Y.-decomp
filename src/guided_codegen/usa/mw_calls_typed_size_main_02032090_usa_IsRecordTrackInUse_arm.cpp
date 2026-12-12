/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordTrackInUse main_02032090_usa_IsRecordTrackInUse
#define AreTrackEntriesEmpty target_0202e728
/* NAMES END */
typedef unsigned char u8;
struct Track {
  u8 data[0x110], enabled, pad[3];
};
struct Music {
  u8 header[0x107];
};
extern "C" int AreTrackEntriesEmpty(Track *);

extern "C" int IsRecordTrackInUse(Music *music, int index) {
  int empty = 0;
  Track *track = ((Track *)(music + 1)) + index;
  if (AreTrackEntriesEmpty(track) && track->enabled)
    empty = 1;
  return !empty;
}
