
typedef unsigned char u8;
extern "C" {
extern u8 target_02205520[];
void target_0200136c(u8 *), target_0200274c(u8 *), target_0202e7c0(u8 *),
    target_02001304(u8 *, u8 *), target_0202d79c(u8 *, int, int),
    target_01ff8bc4(u8 *, u8 *);
u8 *target_02002730(int, int), *target_02031498(u8 *, int, int, int);
int target_02031458(u8 *, int, int);
void target_01ff82f0(u8 *, int, int);
}
extern "C" void
ov017_021f5b10_usa_LoadGraphicsSelectionFrame(u8 *editor, u8 *source, int group,
                                              int slot, int frame) {
  target_0200136c(target_02205520);
  if (*(u8 **)(editor + 0x23e58)) {
    target_0200274c(*(u8 **)(editor + 0x23e58));
    *(u8 **)(editor + 0x23e58) = 0;
  }
  *(u8 **)(editor + 0x23e58) = target_02002730(65536, 1);
  target_0202e7c0(*(u8 **)(editor + 0x23e58));
  target_02001304(source, *(u8 **)(editor + 0x23e58));
  target_0202d79c(*(u8 **)(editor + 0x23e58), 0, 0);
  target_02031458(*(u8 **)(editor + 0x23e58), group, slot);
  *(short *)(editor + 0x1d954) = 1;
  target_01ff82f0(editor + 0x1d940, 2, 2);
  target_01ff8bc4(editor + 0x1d940, target_02031498(*(u8 **)(editor + 0x23e58),
                                                    group, slot, frame));
}
