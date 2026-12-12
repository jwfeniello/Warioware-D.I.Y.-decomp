/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEditorModeAvailable ov019_02206698_usa_IsEditorModeAvailable
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2c24;
extern u8 target_021cad24[];
int ReadRuleBits(u8 *, int, int), ClampUnsigned_021e389c(int, int, int);
}

extern "C" int IsEditorModeAvailable() {
  if (target_021a2c24 == 1)
    return 1;
  return target_021a2c24 == 4 && !(*(u8 **)(target_021cad24 + 0xb2c))[0xe619];
}
