/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSceneSelectionIndex_021ea560 ov004_021ea560_usa_GetSceneSelectionIndex
/* NAMES END */
extern "C" {
extern unsigned char target_021a2b71;
extern short target_020c0b5a, target_021a2b7a;
}

extern "C" short GetSceneSelectionIndex_021ea560(void *, int mode) {
  short value = 0;
  switch (mode) {
  case 1:
    value = target_020c0b5a;
    break;
  case 4:
    value = target_021a2b7a;
    switch (target_021a2b71) {
    case 0:
      if (value >= 6)
        value = 0;
      break;
    case 1:
      if (value < 6 || value >= 14)
        value = 6;
      value -= 6;
      break;
    case 2:
      if (value < 14)
        value = 14;
      value -= 14;
      break;
    }
    break;
  }
  return value;
}
