/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionGraphicsToolCursor_021f36b8 ov017_021f36b8_usa_PositionGraphicsToolCursor
#define SetControlVisibility target_0200ea20
/* NAMES END */

typedef unsigned char u8;
extern "C" {
void SetControlVisibility(u8 *, int);
extern short target_02200a6a[], target_02200a6c[];
}
struct XY {
  short x, y;
};
extern "C" void PositionGraphicsToolCursor_021f36b8(u8 *editor) {
  int index = *(short *)(editor + 0x1de20);
  short x = target_02200a6a[index * 32] + 128;
  short y = target_02200a6c[index * 32] + 16;
  XY p = {x, y};
  *(XY *)(editor + 0x8cf4) = p;
  SetControlVisibility(editor + 0x8ce0,
                  *(int *)(editor + 0x1de28) == *(int *)(editor + 0x1de24));
}
