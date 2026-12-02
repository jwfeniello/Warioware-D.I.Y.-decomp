
typedef unsigned char u8;
extern "C" void target_021e4664(int *, int, int);
extern "C" int ov017_021f5da8_usa_ClampGraphicsSelectionY(u8 *editor,
                                                          int value) {
  int total = *(int *)(editor + 0x1dd58);
  int margin = (total - *(int *)(editor + 0x1dd60)) / 2;
  target_021e4664(&value, margin, total - margin - 1);
  return value;
}
