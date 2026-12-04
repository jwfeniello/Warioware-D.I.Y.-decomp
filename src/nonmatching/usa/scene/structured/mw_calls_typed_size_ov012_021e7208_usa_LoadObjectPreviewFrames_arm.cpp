typedef unsigned char u8;
struct Image {
  int type;
  u8 *data;
  int size;
  u8 rest[28];
};
struct Widget {
  u8 pad[200], image[168];
};
extern "C" {
u8 target_02030fec(u8 *, int);
extern u8 target_021cad24[];
extern int target_021a2c98;
extern u8 *target_021cb850;
int target_02030964(u8 *, int), target_02031458(u8 *, int, int);
u8 *target_02031498(u8 *, int, int, int);
int target_0200aa84(u8 *);
void target_02035d60(Image *, int), target_01ff8bc4(Image *, u8 *),
    target_020087c8(int, u8 *, int, int, int);
}

extern "C" void ov012_021e7208_usa_LoadObjectPreviewFrames(u8 *scene) {
  int dest;
  int frame;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  if (!target_02030964(*owner, target_021a2c98))
    return;
  int size = (u8)(target_02030fec(*owner, target_021a2c98));
  for (int i = 0; i < 4; i++)
    target_02035d60(&((Image *)(scene + 0x24d8))[i], size);
  dest = 0;
  for (frame = 0; frame < 4; frame++) {
    if (target_02031458(*owner, target_021a2c98, frame)) {
      int off = dest * 40;
      target_01ff8bc4((Image *)((scene + 0x24d8) + off),
                      target_02031498(*owner, target_021a2c98, frame, 0));
      target_020087c8(40, *(u8 **)((scene + (dest * 40)) + 0x24dc),
                      (unsigned short)target_0200aa84(
                          ((Widget *)(scene + 0xed44))[frame].image)
                          << 7,
                      *(int *)((scene + off) + 0x24e0), 0);
      dest++;
    }
  }
}