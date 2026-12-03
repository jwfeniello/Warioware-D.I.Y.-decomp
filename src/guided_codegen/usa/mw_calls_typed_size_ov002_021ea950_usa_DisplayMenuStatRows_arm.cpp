typedef unsigned char u8;
extern "C" {
extern u8 target_021a2d24[], target_021cad24[];
extern short target_021ed268[];
int target_0202a610(u8 *, int, int, int), target_0202a64c(u8 *, int, int, int);
void target_021eaaec(int *, int, int), target_021e194c(u8 *, short, short),
    target_021eb0c8(u8 *, u8 *, int, int), target_02011960(u8 *, int, int);
}

extern "C" void ov002_021ea950_usa_DisplayMenuStatRows(u8 *scene, u8 *save) {
  int values[3];
  if (!save)
    save = target_021a2d24;
  int category = *(int *)(scene + 0x2dc48);
  switch (*(int *)(target_021cad24 + 0xb10)) {
  case 0:
    for (int i = 0; i < 3; i++) {
      values[i] = target_0202a610(save, 0, category, i);
      target_021eaaec(&values[i], 0, 999);
    }
    break;
  case 1:
    for (int i = 0; i < 3; i++) {
      values[i] = target_0202a64c(save, 0, category, i);
      target_021eaaec(&values[i], 0, 999);
    }
    break;
  default:
    for (int i = 0; i < 3; i++)
      values[i] = 0;
    break;
  }
  int first;
  int i;
  short y;
  for (int row = 0; row < 3; row++) {
    y = target_021ed268[row];
    first = row * 3 + 1;
    for (i = 0; i < 3; i++) {
      target_021e194c(scene + 0x11154 + (first + i) * 368,
                      (short)(40 - (3 - (i + 1)) * 8), y);
    }
    target_021eb0c8(scene, scene + 0x11154 + first * 368, 3, values[row]);
  }
  target_02011960(scene + 0x11154, 0, 0);
}
