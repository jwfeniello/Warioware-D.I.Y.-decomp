/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShouldFinishRound ov020_021e4fc8_usa_ShouldFinishRound
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2c38, target_021a2c44;
}
extern "C" int ShouldFinishRound(u8 *self) {
  u8 *scene = *(u8 **)self;
  if (!scene)
    return 1;
  switch (target_021a2c38) {
  case 3:
    if (*(int *)(scene + 0x411f8) == 3)
      return 1;
    break;
  case 6:
    if (scene[0xd680])
      return 1;
    break;
  case 1:
  case 7:
  case 8:
  case 11:
    return 1;
  case 10:
    if (!*(int *)(scene + 0x411f4) || self[5])
      return 1;
    break;
  default:
    if (target_021a2c44 && !*(int *)(scene + 0x411f4))
      return 1;
    break;
  }
  return 0;
}
