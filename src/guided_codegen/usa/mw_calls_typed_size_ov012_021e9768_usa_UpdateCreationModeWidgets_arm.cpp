/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCreationModeWidgets ov012_021e9768_usa_UpdateCreationModeWidgets
#define SetControlVisibility target_0200ea20
#define gEditLock target_021a2c24
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gEditLock, target_021a2ca4;
void SetControlVisibility(u8 *, int);
}

extern "C" void UpdateCreationModeWidgets(u8 *scene) {
  switch (gEditLock) {
  case 1:
    SetControlVisibility(scene + 12692, 0);
    SetControlVisibility(scene + 13060, 0);
    SetControlVisibility(scene + 13428, 0);
    SetControlVisibility(scene + 14012, 0);
    SetControlVisibility(scene + 14380, 0);
    SetControlVisibility(scene + 15332, 0);
    SetControlVisibility(scene + 16284, 0);
    SetControlVisibility(scene + 16652, 0);
    SetControlVisibility(scene + 17020, 0);
    SetControlVisibility(scene + 0x3a74, 1);
    switch (*(short *)(scene + 0x296a)) {
    case 2:
      if (target_021a2ca4)
        SetControlVisibility(scene + 0x3a74, 0);
      break;
    case 3:
      SetControlVisibility(scene + 0x3a74, 0);
      break;
    }
    break;
  case 2:
  default:
    return;
  }
}
