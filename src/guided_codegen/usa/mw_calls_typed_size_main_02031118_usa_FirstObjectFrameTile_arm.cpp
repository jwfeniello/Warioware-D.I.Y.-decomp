/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FirstObjectFrameTile main_02031118_usa_FirstObjectFrameTile
/* NAMES END */
typedef unsigned char u8;
extern "C" int FirstObjectFrameTile(u8 *game, int index) {
  if (index < 0 || index >= 15)
    return -1;
  for (int i = 0; i < 4; i++) {
    if ((game + index * 136 + i * 28)[0xb11a])
      return (game + index * 136 + i * 28)[0xb11b];
  }
  return -1;
}
