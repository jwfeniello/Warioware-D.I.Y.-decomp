typedef unsigned char u8;
extern "C" {
extern int target_021a2c24;
extern u8 target_021cad24[];
int target_0202d690(u8 *, int, int), target_021e389c(int, int, int);
}

extern "C" int ov019_02206698_usa_IsEditorModeAvailable() {
  if (target_021a2c24 == 1)
    return 1;
  return target_021a2c24 == 4 && !(*(u8 **)(target_021cad24 + 0xb2c))[0xe619];
}
