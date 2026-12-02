typedef unsigned char u8;
extern "C" {
extern u8 *target_022527f8;
int target_02093410(u8 *);
int target_02213e14();
void target_02211974(u8 *);
void target_02215b6c(int, int);
}
extern "C" int ov030_02213d40_usa_SvlProcess() {
  if (!target_022527f8)
    return 0;
  if (!*(int *)(target_022527f8 + 0x1bac))
    return 1;
  if (target_02093410(target_022527f8 + 0x1b40) == 1) {
    int status = *(int *)(target_022527f8 + 0x1028);
    switch (status) {
    case 8:
      if (!target_02213e14()) {
        target_02211974(target_022527f8 + 8);
        return 4;
      }
      target_02211974(target_022527f8 + 8);
      return 3;
    case 7:
      target_02211974(target_022527f8 + 8);
      return 5;
    default:
      target_02211974(target_022527f8 + 8);
      target_02215b6c(17, -24101);
      return 4;
    }
  }
  return 2;
}
