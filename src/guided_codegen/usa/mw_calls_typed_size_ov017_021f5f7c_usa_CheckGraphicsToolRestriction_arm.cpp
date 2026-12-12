/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckGraphicsToolRestriction ov017_021f5f7c_usa_CheckGraphicsToolRestriction
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern int target_021a2c24, target_021a2c94, target_021a2bcc, target_021a2c8c,
    target_021a2c88;
extern u8 target_021cad24[];
}
extern "C" int CheckGraphicsToolRestriction(u8 *editor) {
  if (target_021a2c24 == 1)
    return 1;
  if (target_021a2c24 == 2) {
    switch (target_021a2c94) {
    case 0:
      if ((*(u8 **)(target_021cad24 + 0xb2c))[0x3100])
        return 1;
      break;
    case 1:
      if (((*(u8 **)(target_021cad24 + 0xb2c)) + target_021a2bcc * 4 +
           target_021a2c8c)[0xb90b])
        return 1;
      break;
    case 2:
      if (((*(u8 **)(target_021cad24 + 0xb2c)) + target_021a2c88)[0x3104])
        return 1;
      break;
    }
  }
  return 0;
}
