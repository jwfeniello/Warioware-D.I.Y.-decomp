typedef unsigned char u8;
extern "C" {
extern int target_021a2ba4;
extern u8 target_021cad24[], target_020c0544[], target_020c0588[];
int target_02031458(void *, int, int);
u8 *target_020b6384(u8 *, void *, void *, int);
void target_021fe128(u8 *, u8 *, int, int, int), target_0200aa2c(u8 *, short);
}

extern "C" void ov017_021f9e10_usa_UpdateAnimationFrameHighlight(u8 *scene,
                                                                 u8 *widget) {
  unsigned anim = widget[0xbc];
  int frames = target_02031458(*(void **)(target_021cad24 + 0xb2c),
                               target_021a2ba4, anim);
  int frame = (*(unsigned *)(widget + 0x24) >> 12) % frames;
  if (widget)
    widget = target_020b6384(widget, target_020c0544, target_020c0588, -1);
  target_021fe128(widget, scene + 0x2500 + 40 * anim, target_021a2ba4, anim,
                  frame);
  u8 *row = scene + 0xd930 + anim * 0x5c0;
  for (int i = 0; i < 4; ++i)
    target_0200aa2c(row + 0x170 * i + 0xc8, i < frames ? i + 0x86 : i + 0x8e);
  target_0200aa2c(row + 0x170 * frame + 0xc8, frame + 0x8a);
}
