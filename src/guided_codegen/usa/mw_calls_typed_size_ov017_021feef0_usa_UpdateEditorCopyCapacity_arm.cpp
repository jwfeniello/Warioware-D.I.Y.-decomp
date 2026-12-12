/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorCopyCapacity ov017_021feef0_usa_UpdateEditorCopyCapacity
#define SetEntryAnimation target_02011960
#define GetObjectAnimationByte16 target_02031458
#define CountObjectAnimations target_02031408
#define GetObjectAnimationCapacity target_02031200
#define GetFreeObjectTileCount target_0203135c
#define IsObjectSlotUsed target_02030964
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4, target_021a2c64, target_021a2ba0;
int IsObjectSlotUsed(u8 *, int), GetObjectAnimationByte16(u8 *, int, int),
    CountObjectAnimations(u8 *, int), GetObjectAnimationCapacity(u8 *, int, int);
unsigned short GetFreeObjectTileCount(u8 *);
void SetEntryAnimation(u8 *, int, int), SetControlVisibility(u8 *, int),
    MoveControlToControl(u8 *, u8 *);
}

extern "C" void UpdateEditorCopyCapacity(u8 *scene) {
  int frames;
  int space;
  u8 **owner;
  owner = (u8 **)(target_021cad24 + 0xb2c);
  frames = GetObjectAnimationByte16(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0));
  space = GetFreeObjectTileCount(*owner);
  if (CountObjectAnimations(*owner, target_021a2c64) == 1)
    space += GetObjectAnimationCapacity(*owner, target_021a2c64, target_021a2ba0);
  if (space < *(int *)(scene + 0xfbcc) * frames)
    SetEntryAnimation(scene + 0x3160, 0, 2);
  else
    SetEntryAnimation(scene + 0x3160, 0, 0);
}
