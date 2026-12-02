
typedef unsigned char u8;
extern "C" {
void target_0200ea20(u8 *, int);
extern short target_02200d2a[], target_02200d2c[];
extern short target_021a2b78;
extern int target_021a2bb4;
}
struct XY {
  short x, y;
};
extern "C" void ov017_021f35e0_usa_PositionGraphicsToolCursor(u8 *editor) {
  int index = target_021a2b78;
  short x = target_02200d2a[index * 32] + 128;
  short y = target_02200d2c[index * 32] + 16;
  XY p = {x, y};
  *(XY *)(editor + 0x7aa0) = p;
  target_0200ea20(editor + 0x7a8c,
                  *(int *)(editor + 0x1ddf4) == target_021a2bb4);
}
