/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTrackEntries main_0202e688_usa_InitTrackEntries
/* NAMES END */
typedef signed char s8;
struct Tracks {
  s8 first[4][32], second[4][32], volume[5], pan[5], instrument[5], padding,
      enabled;
};

extern "C" void InitTrackEntries(Tracks *data) {
  int i, j, k;
  for (i = 0; i < 4; i++)
    for (j = 0; j < 32; j++)
      data->first[i][j] = -1;
  for (k = 0; k < 4; k++)
    for (i = 0; i < 32; i++)
      data->second[k][i] = -1;
  for (j = 0; j < 5; j++) {
    data->volume[j] = 3;
    data->pan[j] = 2;
    data->instrument[j] = 0;
  }
  data->enabled = 1;
}
