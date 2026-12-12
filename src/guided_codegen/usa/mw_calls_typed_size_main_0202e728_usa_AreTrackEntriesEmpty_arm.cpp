/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreTrackEntriesEmpty main_0202e728_usa_AreTrackEntriesEmpty
/* NAMES END */
typedef signed char s8;
struct Tracks {
  s8 first[4][32];
  s8 second[4][32];
};

extern "C" int AreTrackEntriesEmpty(Tracks *data) {
  int i, j;
  for (i = 0; i < 4; i++)
    for (j = 0; j < 32; j++)
      if (data->first[i][j] != -1)
        return 0;
  for (i = 0; i < 4; i++)
    for (j = 0; j < 32; j++)
      if (data->second[i][j] != -1)
        return 0;
  return 1;
}
