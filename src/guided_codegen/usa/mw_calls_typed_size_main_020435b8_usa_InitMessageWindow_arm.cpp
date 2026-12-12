/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMessageWindow main_020435b8_usa_InitMessageWindow
#define ConstructImageBuffer target_01ff81c4
#define ConstructSceneControlBase target_02008c18
#define InitTextStringBuffer target_0200c034
#define InitSoundHandle target_02005b54
/* NAMES END */
typedef unsigned char u8;
struct TextFlags {
  u8 a : 1, b : 1, c : 1, d : 1, e : 1, reserved : 3;
};
extern "C" void ConstructImageBuffer(u8 *), ConstructSceneControlBase(u8 *),
    InitTextStringBuffer(u8 *), InitSoundHandle(u8 *);

extern "C" u8 *InitMessageWindow(u8 *self) {
  ConstructImageBuffer(self);
  ConstructSceneControlBase(self + 0x28);
  InitTextStringBuffer(self + 0x64);
  InitSoundHandle(self + 0xd0);
  *(int *)(self + 0xbc) = 0;
  *(int *)(self + 0xc0) = 0;
  self[0xc4] = 0;
  self[0xc5] = 0;
  TextFlags &f = *(TextFlags *)(self + 0xcc);
  f.a = 0;
  f.b = 1;
  f.c = 0;
  f.d = 0;
  f.e = 0;
  self[0xcd] = 0;
  *(int *)(self + 0xb0) = -1;
  *(int *)(self + 0xb4) = -1;
  *(int *)(self + 0xb8) = 0;
  *(short *)(self + 0xc8) = 0;
  *(short *)(self + 0xca) = 0;
  self[0xc6] = 1;
  return self;
}
