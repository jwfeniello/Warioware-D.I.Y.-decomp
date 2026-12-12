/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasBackgroundPixels main_02030914_usa_HasBackgroundPixels
/* NAMES END */
typedef unsigned char u8;

extern "C" int HasBackgroundPixels(u8 *game) {
  unsigned *pixel = (unsigned *)(game + 0x100);
  for (unsigned i = 0; i < 0xc00; i++, pixel++) {
    if (*pixel && *pixel != 0xeeeeeeee)
      return 1;
  }
  return game[0x3101] == 0;
}
