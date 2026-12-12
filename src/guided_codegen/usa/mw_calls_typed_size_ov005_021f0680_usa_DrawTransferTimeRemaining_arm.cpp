/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferTimeRemaining ov005_021f0680_usa_DrawTransferTimeRemaining
#define MemClear target_020b68d0
#define GetTransferTimeRemaining target_021efc98
#define FormatTransferNumber target_021debec
#define DrawSceneText_02201974 target_02201974
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
typedef void (*Draw)(u8 *, int, int, int, int, int);
struct Positions {
  int x[3];
};
extern "C" {
extern const Positions target_022039d8;
void MemClear(void *, int),
    GetTransferTimeRemaining(u8 *, int *, int *, int *, const char *),
    FormatTransferNumber(char *, unsigned, unsigned, unsigned, int, int),
    DrawSceneText_02201974(u8 *, const char *, int, int, int, int),
    CopyTilesWithDefault(u8 *, int, int);
}

extern "C" void
DrawTransferTimeRemaining(u8 *s, const char *entry) {
  (*(Draw **)(s + 0x28c14))[2](s + 0x28c00, 0, 0, 56, 256, 16);
  if (entry) {
    int values[3];
    MemClear(values, 12);
    GetTransferTimeRemaining(s, values, values + 1, values + 2, entry);
    Positions pos = target_022039d8;
    for (int i = 0; i < 3; i++) {
      char number[7];
      FormatTransferNumber(number, 7, values[i], 2, 1, 0);
      DrawSceneText_02201974(s, number, pos.x[i], 59, 0, 1);
    }
  }
  CopyTilesWithDefault(s + 0x28bd8, 22, 32);
}
