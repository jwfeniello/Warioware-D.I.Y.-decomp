/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSongPreviewCursor ov012_021e904c_usa_PositionSongPreviewCursor
#define _s32_div_f target_020b3f68
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned char u8;
struct Layout {
  u8 pad[130];
  short x;
};
struct Owner {
  u8 pad[0xb2c];
  u8 *save;
};
extern "C" {
extern Layout target_021edb50;
extern Owner gSaveManagerHigh;
int _s32_div_f(int, int);
}

extern "C" void PositionSongPreviewCursor(u8 *scene) {
  short x = _s32_div_f(*(int *)(scene + 0x1e84c) * 192, 240) / 4096 + 32;
  *(short *)(scene + 0x11540) = x;
  *(short *)(scene + 0x15bb0) = x;
  *(short *)(scene + 0x10ea8) =
      target_021edb50.x +
      _s32_div_f(*(int *)(scene + 0x1e84c) * 96, 240) / 4096;
  int mode = gSaveManagerHigh.save[0xe605];
  *(short *)(scene + 0x11542) = 59;
  if (mode == 1 && !*(int *)(scene + 0x1e820)) {
    *(short *)(scene + 0x11542) -= 16;
    *(short *)(scene + 0x116d6) = -16;
    *(short *)(scene + 0x11846) = -16;
  } else {
    *(short *)(scene + 0x116d6) = 0;
    *(short *)(scene + 0x11846) = 0;
  }
}
