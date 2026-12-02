
typedef unsigned char u8;
extern "C" {
extern u8 target_02205520[];
void target_0200136c(u8 *), target_0200274c(u8 *), target_0202e7c0(u8 *),
    target_02001304(u8 *, u8 *), target_0202d79c(u8 *, int, int),
    target_01ff8bc4(u8 *, u8 *);
u8 *target_02002730(int, int), *target_02031498(u8 *, int, int, int);
int target_02031458(u8 *, int, int);
void target_01ff8364(u8 *), target_02012c1c(u8 *, u8 *);
}
extern "C" void ov017_021f5a00_usa_LoadGraphicsSelectionFrames(u8 *editor,
                                                               u8 *source,
                                                               int group,
                                                               int slot) {
  target_0200136c(target_02205520);
  if (*(u8 **)(editor + 0x23e58)) {
    target_0200274c(*(u8 **)(editor + 0x23e58));
    *(u8 **)(editor + 0x23e58) = 0;
  }
  *(u8 **)(editor + 0x23e58) = target_02002730(65536, 1);
  target_0202e7c0(*(u8 **)(editor + 0x23e58));
  target_02001304(source, *(u8 **)(editor + 0x23e58));
  target_0202d79c(*(u8 **)(editor + 0x23e58), 0, 0);
  int count = target_02031458(*(u8 **)(editor + 0x23e58), group, slot);
  for (int i = 0; i < 4; ++i)
    target_01ff8364(editor + 0x1d940 + i * 128);
  for (int i = 0; i < count; ++i) {
    u8 *frame = editor + 0x1d940 + i * 128;
    target_02012c1c(frame, editor + 0x1ce40 + i * 128);
    target_01ff8bc4(
        frame, target_02031498(*(u8 **)(editor + 0x23e58), group, slot, i));
  }
}
