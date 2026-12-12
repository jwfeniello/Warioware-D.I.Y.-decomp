/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSceneSelectionIndex_021ea4b8 ov004_021ea4b8_usa_GetSceneSelectionIndex
/* NAMES END */
extern "C" {
extern unsigned char target_021a2b71;
extern short target_021a2b7e, target_021a2b7c;
}

extern "C" short GetSceneSelectionIndex_021ea4b8(void *, int mode) {
  short value = 0;
  switch (mode) {
  case 1:
    value = target_021a2b7e;
    break;
  case 4:
    value = target_021a2b7c;
    switch (target_021a2b71) {
    case 0:
      if (value >= 3)
        value = 0;
      break;
    case 1:
      if (value < 3 || value >= 8)
        value = 3;
      value -= 3;
      break;
    case 2:
      if (value < 8)
        value = 8;
      value -= 8;
      break;
    }
    break;
  }
  return value;
}
