/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupMenuSlotSprite ov004_021e5a4c_usa_shared_context
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetupSpriteWithResource target_02007a40
#define gPalettes target_021a0a6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef s32 M2C_UNK;

extern M2C_UNK gPalettes;
s32 GetSpriteShapeSizeIndex(s32);
void SetupSpriteWithResource(void *, s32, void *, s32, s32);

void SetupMenuSlotSprite(void *arg0, s32 arg1, s16 arg2) {
  M2C_UNK *context = &gPalettes;

  s32 temp_r5;

  temp_r5 = (s32)((arg2 + ((u32)(arg2 >> 2) >> 0x1D)) << 0xD) >> 0x10;
  switch (temp_r5) {
  default:
    break;
  case 0:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) & (*context)), 0xA0,
        arg0 + 0x313C, temp_r5 << 5, 0x20);
    break;
  case 1:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) & (*context)), 0xA0,
        arg0 + 0x313C, temp_r5 << 5, 0x20);
    break;
  case 2:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) & (*context)), 0xA0,
        arg0 + 0x313C, temp_r5 << 5, 0x20);
    break;
  case 3:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) & (*context)), 0xA0,
        arg0 + 0x313C, temp_r5 << 5, 0x20);
    break;
  }
  if (arg1 != 6) {
    return;
  }
  switch (temp_r5) {
  case 0:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) & (*context)), 0x40,
        arg0 + 0x3148, temp_r5 << 5, 0x20);
    return;
  case 1:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) & (*context)), 0x40,
        arg0 + 0x3148, temp_r5 << 5, 0x20);
    return;
  case 2:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) & (*context)), 0x40,
        arg0 + 0x3148, temp_r5 << 5, 0x20);
    return;
  case 3:
    SetupSpriteWithResource(
        (void *)((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) & (*context)), 0x40,
        arg0 + 0x3148, temp_r5 << 5, 0x20);
    return;
  default:
    return;
  }
}
