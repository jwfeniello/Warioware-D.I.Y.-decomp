
typedef unsigned char u8;
struct Surface {
  unsigned words[10];
};
extern "C" {
extern int target_021a2c88, target_021a2bc0, target_021a2bc4, target_021a2b8c,
    target_021a2c84;
extern u8 target_02205520[];
void target_0200136c(u8 *), target_0200274c(u8 *), target_0202e7c0(u8 *),
    target_02001304(u8 *, u8 *), target_0202d79c(u8 *, int, int),
    target_01ff8364(u8 *), target_01ff81c4(Surface *),
    target_01ff82f0(Surface *, int, int), target_01ff8bc4(Surface *, u8 *),
    target_02012c1c(u8 *, u8 *),
    target_01ff84c8(u8 *, int, int, int, int, Surface *, int, int),
    target_01ff81fc(Surface *);
u8 *target_02002730(int, int);
}
extern "C" void ov017_021f54bc_usa_LoadGraphicsSelectionRegion(u8 *editor,
                                                               u8 *source) {
  target_0200136c(target_02205520);
  if (*(u8 **)(editor + 0x23e58)) {
    target_0200274c(*(u8 **)(editor + 0x23e58));
    *(u8 **)(editor + 0x23e58) = 0;
  }
  *(u8 **)(editor + 0x23e58) = target_02002730(65536, 1);
  target_0202e7c0(*(u8 **)(editor + 0x23e58));
  target_02001304(source, *(u8 **)(editor + 0x23e58));
  target_0202d79c(*(u8 **)(editor + 0x23e58), 0, 0);
  for (int i = 0; i < 4; ++i)
    target_01ff8364(editor + 0x1d940 + i * 128);
  Surface image;
  target_01ff81c4(&image);
  target_01ff82f0(&image, 24, 16);
  target_01ff8bc4(&image, *(u8 **)(editor + 0x23e58) + 256);
  target_02012c1c(editor + 0x1d940, editor + 0x1ce40 + target_021a2c88 * 256);
  target_01ff84c8(editor + 0x1d940, 0, 0, target_021a2c84 * 8,
                  target_021a2bc0 * 8, &image, target_021a2bc4 * 8,
                  target_021a2b8c * 8);
  target_01ff81fc(&image);
}
