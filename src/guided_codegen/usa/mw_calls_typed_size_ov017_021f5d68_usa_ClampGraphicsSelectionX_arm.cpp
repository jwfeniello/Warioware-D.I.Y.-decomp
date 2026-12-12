/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampGraphicsSelectionX ov017_021f5d68_usa_ClampGraphicsSelectionX
#define ClampInt_021e4664 target_021e4664
/* NAMES END */

typedef unsigned char u8;
extern "C" void ClampInt_021e4664(int *, int, int);
extern "C" int ClampGraphicsSelectionX(u8 *editor,
                                                          int value) {
  int total = *(int *)(editor + 0x1dd54);
  int margin = (total - *(int *)(editor + 0x1dd5c)) / 2;
  ClampInt_021e4664(&value, margin, total - margin - 1);
  return value;
}
