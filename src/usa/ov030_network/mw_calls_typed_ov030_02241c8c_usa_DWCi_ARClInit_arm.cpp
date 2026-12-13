/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HaltForever target_02094ec0
#define FileRead target_02098f14
#define InitFileHandle target_02098a98
#define FileResetSeekState target_02098dc0
#define InitFileStruct target_0209843c
#define FS_ChangeDir target_02098f90
#define FS_OpenFile target_02098d78
#define AllocLowestFreeLockId target_02092c0c
/* NAMES END */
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
extern "C" void InitFileHandle(void *), HaltForever(),
    FileResetSeekState(void *), InitFileStruct(void *),
    target_020989cc(void *, void *, int),
    target_02092cbc(void *, void *, void *), FS_ChangeDir(void *);
extern "C" int FS_OpenFile(void *, void *), AllocLowestFreeLockId(),
    FileRead(void *, void *, int), target_020984a8(void *, void *, int),
    target_020985e0(void *, unsigned, unsigned, unsigned, unsigned, unsigned,
                    void *, void *),
    target_02098710(void *, void *, int), target_02242854(int, void *, int);
extern "C" void ov030_02241c8c_usa_DWCi_ARClInit() {
  File file;
  u8 path[0x80];
  Range first, second;
  target_022557d0 = target_022438b4(0xe8, 4);
  InitFileHandle(&file);
  if (!FS_OpenFile(&file, target_02251e2c))
    HaltForever();
  *(short *)(target_022557d0 + 0xe4) = AllocLowestFreeLockId();
  unsigned top = file.top;
  FileRead(&file, &first, 8);
  FileRead(&file, &second, 8);
  FileResetSeekState(&file);
  InitFileStruct(target_022557d0 + 0x88);
  if (!target_020984a8(target_022557d0 + 0x88, target_0224efe8, 3))
    HaltForever();
  target_020989cc(target_022557d0 + 0x88, target_02241ec8, 0x602);
  if (!target_020985e0(target_022557d0 + 0x88, top, second.offset,
                       second.length, first.offset, first.length,
                       target_02241f2c, target_02241f7c))
    HaltForever();
  int size = target_02098710(target_022557d0 + 0x88, 0, 0);
  *(void **)target_022557d0 = target_022438b4(size, 4);
  target_02098710(target_022557d0 + 0x88, *(void **)target_022557d0, size);
  *(int *)(target_022557d0 + 0x84) =
      target_02242854(32, target_022557d0 + 4, 4);
  target_02092cbc(path, target_02251e44, target_0224efe8);
  FS_ChangeDir(path);
}
