typedef unsigned char u8;
struct Range {
  unsigned offset, length;
};
struct File {
  u8 before[0x24];
  unsigned top;
  u8 rest[0x20];
};
extern "C" u8 *target_022557d0;
extern "C" u8 target_02251e2c[], target_0224efe8[], target_02241ec8[],
    target_02241f2c[], target_02241f7c[], target_02251e44[];
extern "C" u8 *target_022438b4(unsigned, int);
extern "C" void target_02098a98(void *), target_02094ec0(),
    target_02098dc0(void *), target_0209843c(void *),
    target_020989cc(void *, void *, int),
    target_02092cbc(void *, void *, void *), target_02098f90(void *);
extern "C" int target_02098d78(void *, void *), target_02092c0c(),
    target_02098f14(void *, void *, int), target_020984a8(void *, void *, int),
    target_020985e0(void *, unsigned, unsigned, unsigned, unsigned, unsigned,
                    void *, void *),
    target_02098710(void *, void *, int), target_02242854(int, void *, int);
extern "C" void ov030_02241c8c_usa_DWCi_ARClInit() {
  File file;
  u8 path[0x80];
  Range first, second;
  target_022557d0 = target_022438b4(0xe8, 4);
  target_02098a98(&file);
  if (!target_02098d78(&file, target_02251e2c))
    target_02094ec0();
  *(short *)(target_022557d0 + 0xe4) = target_02092c0c();
  unsigned top = file.top;
  target_02098f14(&file, &first, 8);
  target_02098f14(&file, &second, 8);
  target_02098dc0(&file);
  target_0209843c(target_022557d0 + 0x88);
  if (!target_020984a8(target_022557d0 + 0x88, target_0224efe8, 3))
    target_02094ec0();
  target_020989cc(target_022557d0 + 0x88, target_02241ec8, 0x602);
  if (!target_020985e0(target_022557d0 + 0x88, top, second.offset,
                       second.length, first.offset, first.length,
                       target_02241f2c, target_02241f7c))
    target_02094ec0();
  int size = target_02098710(target_022557d0 + 0x88, 0, 0);
  *(void **)target_022557d0 = target_022438b4(size, 4);
  target_02098710(target_022557d0 + 0x88, *(void **)target_022557d0, size);
  *(int *)(target_022557d0 + 0x84) =
      target_02242854(32, target_022557d0 + 4, 4);
  target_02092cbc(path, target_02251e44, target_0224efe8);
  target_02098f90(path);
}
