/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareTrackPhrase ov018_021ebf30_usa_CompareTrackPhrase
/* NAMES END */
typedef unsigned char u8;
struct Bar {
  signed char tracks[8][32];
  u8 tail[276 - 256];
};
struct Song {
  u8 pad[0x2b781];
  Bar bars[1];
};
extern "C" {
extern u8 *target_021a2c50;
extern int target_021a2bac;
}

extern "C" int CompareTrackPhrase(Song *s, int track,
                                                     int first) {
  if (track != 4) {
    int lo = first ? 0 : 16, hi = first ? 16 : 32;
    for (int i = lo; i < hi; ++i) {
      int a = ((Bar *)((u8 *)s + 0x2b781))[target_021a2bac].tracks[track][i];
      if (a != -1 && a != ((Bar *)(target_021a2c50 + 7))[target_021a2bac].tracks[track][i])
        return 0;
    }
  }
  return 1;
}
