/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferGridWidget ov005_021ee064_usa_SelectTransferGridWidget
#define CopyTilesWithDefault target_01ff87cc
#define FocusTransferRecordEntry target_021ede64
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
typedef void (*Draw)(u8 *, int, int, int, int, int);
extern "C" {
extern int target_021a2b80, target_021a2bd0;
void CopyTilesWithDefault(u8 *, int, int), FocusTransferRecordEntry(u8 *, Widget *);
}

extern "C" void SelectTransferGridWidget(u8 *s,
                                                            Widget *selected,
                                                            int column) {
  int row = -1;
  int i = 0;
  int first = column + 14;
  for (; i < 2; i++) {
    if (selected == ((Widget *)(s + 0x6e74)) + (first + i * 3)) {
      row = i;
      break;
    }
  }
  if (row < 0 || row >= 2)
    return;
  if (target_021a2b80 == column && target_021a2bd0 == row)
    return;
  (*(Draw **)(s + 0x28c14))[2](s + 0x28c00, 0, 96, 0, 160, 16);
  CopyTilesWithDefault(s + 0x28bd8, 22, 32);
  target_021a2b80 = column;
  target_021a2bd0 = row;
  FocusTransferRecordEntry(s, selected);
}
