/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGraphicsTileBase main_02008ac0_usa_GetGraphicsTileBase
/* NAMES END */
typedef unsigned char u8;
extern "C" unsigned target_020c94f4[];

extern "C" u8 *GetGraphicsTileBase(unsigned flags) {
  switch (flags & 48) {
  case 16:
    switch (flags & 12) {
    case 4: {
      unsigned offset =
          (((*(volatile unsigned *)0x04000000) & 0x07000000) >> 24) << 16;
      switch (flags & 3) {
      case 0:
        return (u8 *)(0x06000000 + offset + (target_020c94f4[8] << 14));
      case 1:
        return (u8 *)(0x06000000 + offset + (target_020c94f4[12] << 14));
      case 2:
        return (u8 *)(0x06000000 + offset + (target_020c94f4[18] << 14));
      case 3:
        return (u8 *)(0x06000000 + offset + (target_020c94f4[24] << 14));
      }
      break;
    }
    case 8:
      return (u8 *)0x06400000;
    }
    break;
  case 32:
    switch (flags & 12) {
    case 4: {
      switch (flags & 3) {
      case 0:
        return (u8 *)(0x06200000 + (target_020c94f4[82] << 14));
      case 1:
        return (u8 *)(0x06200000 + (target_020c94f4[86] << 14));
      case 2:
        return (u8 *)(0x06200000 + (target_020c94f4[92] << 14));
      case 3:
        return (u8 *)(0x06200000 + (target_020c94f4[98] << 14));
      }
      break;
    }
    case 8:
      return (u8 *)0x06600000;
    }
    break;
  }
  return 0;
}
