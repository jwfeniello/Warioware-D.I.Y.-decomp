/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScanlineWindowBounds main_02046298_usa_GetScanlineWindowBounds
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" u8 target_020c94f4[];
struct ScanlineBuffer {
  u16 rows[192];
};
struct WindowData {
  u8 prefix[0xd8];
  ScanlineBuffer buffers[2];
};

extern "C" void
GetScanlineWindowBounds(u8 *window, int *leftOut, int *topOut,
                                          int *rightOut, int *bottomOut) {
  int left = 0, right = 0, top = 0, bottom = 192;
  if (((unsigned)window[0xc8] << 29) >> 31) {
    int y;
    int buffer = window[0xcb];
    if (window[0xca] == 3) {
      int offset = buffer * 384;
      u8 *base = window + offset;
      for (y = 0; y < 192; y++) {
        if (((WindowData *)base)->buffers[0].rows[y]) {
          u16 packed = *(u16 *)(window + 0xd8 + offset + y * 2);
          left = (packed >> 8) & 255;
          right = packed & 255;
          top = y;
          break;
        }
      }
      for (++y; y < 192; y++) {
        if (!((WindowData *)base)->buffers[0].rows[y]) {
          bottom = y;
          break;
        }
      }
      if (y == 192)
        bottom = 192;
    } else {
      if (*(void **)(window + 0xd4)) {
        *(u16 **)(target_020c94f4 + 0x25c) =
            (u16 *)(window + 0xda + buffer * 384);
        *(void **)(target_020c94f4 + 0x260) = *(void **)(window + 0xd4);
        *(int *)(target_020c94f4 + 0x264) = 2;
        target_020c94f4[0x259] = 1;
        target_020c94f4[0x258] = 1;
      }
      y = *(u16 *)(window + buffer * 384 + 0xd8);
      left = (y >> 8) & 255;
      right = y & 255;
    }
  }
  *leftOut = left;
  *topOut = top;
  *rightOut = right;
  *bottomOut = bottom;
}
