/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBackgroundLayerIndex main_02009c9c_usa_GetBackgroundLayerIndex
/* NAMES END */
extern "C" int GetBackgroundLayerIndex(unsigned flags) {
  switch (flags & 48) {
  case 16: {
    if ((flags & 12) == 4) {
      switch (flags & 3) {
      case 0:
        return 0;
      case 1:
        return 1;
      case 2:
        return 2;
      case 3:
        return 3;
      }
    }
    break;
  }
  case 32: {
    if ((flags & 12) == 4) {
      switch (flags & 3) {
      case 0:
        return 4;
      case 1:
        return 5;
      case 2:
        return 6;
      case 3:
        return 7;
      }
    }
    break;
  }
  }
  return 0;
}
