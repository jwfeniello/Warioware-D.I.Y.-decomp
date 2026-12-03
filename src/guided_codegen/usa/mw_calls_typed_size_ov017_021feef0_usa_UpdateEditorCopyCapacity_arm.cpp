typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4, target_021a2c64, target_021a2ba0;
int target_02030964(u8 *, int), target_02031458(u8 *, int, int),
    target_02031408(u8 *, int), target_02031200(u8 *, int, int);
unsigned short target_0203135c(u8 *);
void target_02011960(u8 *, int, int), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *);
}

extern "C" void ov017_021feef0_usa_UpdateEditorCopyCapacity(u8 *scene) {
  int frames;
  int space;
  u8 **owner;
  owner = (u8 **)(target_021cad24 + 0xb2c);
  frames = target_02031458(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0));
  space = target_0203135c(*owner);
  if (target_02031408(*owner, target_021a2c64) == 1)
    space += target_02031200(*owner, target_021a2c64, target_021a2ba0);
  if (space < *(int *)(scene + 0xfbcc) * frames)
    target_02011960(scene + 0x3160, 0, 2);
  else
    target_02011960(scene + 0x3160, 0, 0);
}
