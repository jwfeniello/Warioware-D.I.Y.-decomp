/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundPanelSelectionFlag ov018_021eb4fc_usa_UpdateSoundPanelSelectionFlag
/* NAMES END */
typedef signed char s8;

extern "C" void UpdateSoundPanelSelectionFlag(s8 *scene) {
  int mode = *(int *)(scene + 0x2b744);
  if (mode == 1) {
    scene[0x2b769] = 1;
    return;
  }
  if (mode == 2) {
    scene[0x2b769] = 1;
    return;
  }
  if (mode == 3) {
    scene[0x2b769] = 1;
    return;
  }
  if (*(int *)(scene + 0x2b754) != -1)
    scene[0x2b769] = 1;
  else
    scene[0x2b769] = -1;
}
