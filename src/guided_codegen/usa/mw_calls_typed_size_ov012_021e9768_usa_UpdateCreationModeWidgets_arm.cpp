typedef unsigned char u8;
extern "C" {
extern int target_021a2c24, target_021a2ca4;
void target_0200ea20(u8 *, int);
}

extern "C" void ov012_021e9768_usa_UpdateCreationModeWidgets(u8 *scene) {
  switch (target_021a2c24) {
  case 1:
    target_0200ea20(scene + 12692, 0);
    target_0200ea20(scene + 13060, 0);
    target_0200ea20(scene + 13428, 0);
    target_0200ea20(scene + 14012, 0);
    target_0200ea20(scene + 14380, 0);
    target_0200ea20(scene + 15332, 0);
    target_0200ea20(scene + 16284, 0);
    target_0200ea20(scene + 16652, 0);
    target_0200ea20(scene + 17020, 0);
    target_0200ea20(scene + 0x3a74, 1);
    switch (*(short *)(scene + 0x296a)) {
    case 2:
      if (target_021a2ca4)
        target_0200ea20(scene + 0x3a74, 0);
      break;
    case 3:
      target_0200ea20(scene + 0x3a74, 0);
      break;
    }
    break;
  case 2:
  default:
    return;
  }
}
