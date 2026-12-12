/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSceneWidgetExit ov016_021e2d30_usa_AnimateSceneWidgetExit
#define StartWidgetMotionDefault target_0200d75c
#define DynamicCast target_020b6384
#define UpdateAnimationTimer target_0200d814
#define PushAnimationKeyframe target_0200d7bc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
u8 *DynamicCast(u8 *, u8 *, u8 *, int);
void UpdateAnimationTimer(u8 *), StartWidgetMotionDefault(u8 *, int, int, int, int, int),
    PushAnimationKeyframe(u8 *, int, int, int, int, int, int, int);
}

extern "C" void AnimateSceneWidgetExit(u8 *, u8 *widget) {
  u8 *sprite = widget;
  if (sprite)
    sprite = DynamicCast(sprite, target_020c0544, target_020c0588, -1);
  bool upper = sprite && (*(short *)(sprite + 0x16c) & 16);
  short y = (upper ? -192 : 0) + 120;
  short end = y + 238;
  *(short *)(widget + 20) = 0;
  *(short *)(widget + 22) = 0;
  *(short *)(widget + 56) = 128;
  *(short *)(widget + 58) = y;
  UpdateAnimationTimer(widget + 36);
  StartWidgetMotionDefault(widget + 36, 0, -1, 128, y, 1);
  StartWidgetMotionDefault(widget + 36, 0, -1, 128, y, 1);
  StartWidgetMotionDefault(widget + 36, 30, -1, 128, end, 0);
  if (upper)
    PushAnimationKeyframe(widget + 36, 31, -1, 128, end, 0, 1, 244);
  else
    StartWidgetMotionDefault(widget + 36, 31, -1, 128, end, 0);
}
