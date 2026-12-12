/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationFrameHighlight ov017_021f9e10_usa_UpdateAnimationFrameHighlight
#define SetSpriteAnimationIndex target_0200aa2c
#define GetObjectAnimationByte16 target_02031458
#define DynamicCast target_020b6384
#define DrawObjectFrameTilePreview target_021fe128
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2ba4;
extern u8 target_021cad24[], target_020c0544[], target_020c0588[];
int GetObjectAnimationByte16(void *, int, int);
u8 *DynamicCast(u8 *, void *, void *, int);
void DrawObjectFrameTilePreview(u8 *, u8 *, int, int, int), SetSpriteAnimationIndex(u8 *, short);
}

extern "C" void UpdateAnimationFrameHighlight(u8 *scene,
                                                                 u8 *widget) {
  unsigned anim = widget[0xbc];
  int frames = GetObjectAnimationByte16(*(void **)(target_021cad24 + 0xb2c),
                               target_021a2ba4, anim);
  int frame = (*(unsigned *)(widget + 0x24) >> 12) % frames;
  if (widget)
    widget = DynamicCast(widget, target_020c0544, target_020c0588, -1);
  DrawObjectFrameTilePreview(widget, scene + 0x2500 + 40 * anim, target_021a2ba4, anim,
                  frame);
  u8 *row = scene + 0xd930 + anim * 0x5c0;
  for (int i = 0; i < 4; ++i)
    SetSpriteAnimationIndex(row + 0x170 * i + 0xc8, i < frames ? i + 0x86 : i + 0x8e);
  SetSpriteAnimationIndex(row + 0x170 * frame + 0xc8, frame + 0x8a);
}
