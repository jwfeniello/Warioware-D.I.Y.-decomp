/* The layout tables of overlay 16 whose handlers its static initializer
 * (__sinit_ov016_021e5e30) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void method_021e1710();
  void method_021e1794();
  void method_021e1918();
  void method_021e1bd0();
  void method_021e1c70();
  void method_021e1d20();
  void method_021e1d60();
  void method_021e1da0();
  void method_021e1de0();
  void method_021e1e40();
  void method_021e1e88();
  void method_021e1eb4();
  void method_021e1f20();
  void method_021e1f58();
  void method_021e2004();
  void method_021e20c4();
  void method_021e2184();
  void method_021e232c();
  void method_021e2394();
  void method_021e2568();
  void method_021e25f0();
  void method_021e2858();
  void method_021e2a2c();
  void method_021e2a6c();
  void method_021e2c44();
  void method_021e2ccc();
  void method_021e2d18();
  void method_021e2d94();
  void method_021e2e40();
  void method_021e2ed0();
  void method_021e2f68();
  void method_021e3044();
  void method_021e312c();
  void method_021e32b4();
  void method_021e32f0();
  void method_021e3388();
  void method_021e34dc();
  void method_021e3534();
  void method_021e35bc();
  void method_021e3638();
  void method_021e3648();
};
typedef void (Control::*ControlHandler)();
typedef void (Scene::*SceneHandler)();

/* DisplayLayout (wwdiy/display.h), with typed handlers. */
struct LayoutRecord {
  short target, x, y;
  unsigned char touchWidth, touchHeight;
  short animations[4];
  int hint;
  short pressSound;
  unsigned short pad16;
  ControlHandler press, release, leave, callback84, callback64;
};

/* The overlay's member pointer constants, in the order that puts them at
 * their retail addresses. Those no table uses belong to the scene's code. */
#pragma force_active on
static const SceneHandler callback_021e6100 = &Scene::method_021e32b4;
static const SceneHandler callback_021e60f0 = &Scene::method_021e1de0;
static const SceneHandler callback_021e60f8 = &Scene::method_021e1de0;
static const SceneHandler callback_021e62f0 = &Scene::method_021e1de0;
static const SceneHandler callback_021e62e8 = &Scene::method_021e1e40;
static const SceneHandler callback_021e62e0 = &Scene::method_021e1de0;
static const SceneHandler callback_021e62d8 = &Scene::method_021e1eb4;
static const SceneHandler callback_021e62d0 = &Scene::method_021e3638;
static const SceneHandler callback_021e62c8 = &Scene::method_021e3648;
static const SceneHandler callback_021e62c0 = &Scene::method_021e3648;
static const SceneHandler callback_021e62b8 = &Scene::method_021e1794;
static const SceneHandler callback_021e62b0 = &Scene::method_021e1f20;
static const SceneHandler callback_021e62a8 = &Scene::method_021e1918;
static const SceneHandler callback_021e62a0 = &Scene::method_021e20c4;
static const SceneHandler callback_021e6298 = &Scene::method_021e2004;
static const SceneHandler callback_021e6290 = &Scene::method_021e2394;
static const SceneHandler callback_021e6288 = &Scene::method_021e232c;
static const SceneHandler callback_021e6280 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6278 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6270 = &Scene::method_021e2a2c;
static const SceneHandler callback_021e6268 = &Scene::method_021e25f0;
static const SceneHandler callback_021e6260 = &Scene::method_021e1e88;
static const SceneHandler callback_021e6258 = &Scene::method_021e1f58;
static const SceneHandler callback_021e6250 = &Scene::method_021e1c70;
static const SceneHandler callback_021e6248 = &Scene::method_021e35bc;
static const SceneHandler callback_021e6240 = &Scene::method_021e1918;
static const SceneHandler callback_021e6238 = &Scene::method_021e3534;
static const SceneHandler callback_021e6230 = &Scene::method_021e2a6c;
static const SceneHandler callback_021e6228 = &Scene::method_021e2c44;
static const SceneHandler callback_021e6220 = &Scene::method_021e2ccc;
static const SceneHandler callback_021e6218 = &Scene::method_021e2d18;
static const SceneHandler callback_021e6210 = &Scene::method_021e2d94;
static const SceneHandler callback_021e6208 = &Scene::method_021e2e40;
static const SceneHandler callback_021e6200 = &Scene::method_021e2ed0;
static const SceneHandler callback_021e61f8 = &Scene::method_021e2f68;
static const SceneHandler callback_021e61f0 = &Scene::method_021e3044;
static const SceneHandler callback_021e61e8 = &Scene::method_021e3638;
static const SceneHandler callback_021e61e0 = &Scene::method_021e312c;
static const SceneHandler callback_021e61d8 = &Scene::method_021e1e40;
static const SceneHandler callback_021e61d0 = &Scene::method_021e32f0;
static const SceneHandler callback_021e61c8 = &Scene::method_021e2184;
static const SceneHandler callback_021e61c0 = &Scene::method_021e1c70;
static const SceneHandler callback_021e61b8 = &Scene::method_021e2858;
static const SceneHandler callback_021e61b0 = &Scene::method_021e1794;
static const SceneHandler callback_021e61a8 = &Scene::method_021e2568;
static const SceneHandler callback_021e61a0 = &Scene::method_021e1da0;
static const SceneHandler callback_021e6198 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6190 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6188 = &Scene::method_021e1710;
static const SceneHandler callback_021e6180 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6178 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6170 = &Scene::method_021e1bd0;
static const SceneHandler callback_021e6168 = &Scene::method_021e1d20;
static const SceneHandler callback_021e6160 = &Scene::method_021e1bd0;
static const SceneHandler callback_021e6158 = &Scene::method_021e3388;
static const SceneHandler callback_021e6150 = &Scene::method_021e1de0;
static const SceneHandler callback_021e6148 = &Scene::method_021e34dc;
static const SceneHandler callback_021e6140 = &Scene::method_021e1de0;
static const SceneHandler callback_021e6138 = &Scene::method_021e3388;
static const SceneHandler callback_021e6130 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6128 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6120 = &Scene::method_021e1de0;
static const SceneHandler callback_021e6118 = &Scene::method_021e1d60;
static const SceneHandler callback_021e6110 = &Scene::method_021e3388;
static const SceneHandler callback_021e6108 = &Scene::method_021e1de0;
#pragma force_active reset

#pragma define_section TABLE_021e65d0 ".wwdata.021e65d0" abs32 RW
#pragma section TABLE_021e65d0 begin
extern "C" { const LayoutRecord data_ov016_021e65d0[] = {
  {0x10, 28, 181, 24, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e6188)},
  {0x10, 28, 181, 24, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e61b0)},
  {0x10, 228, 181, 24, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e62a8)},
}; }
#pragma section TABLE_021e65d0 end

#pragma define_section TABLE_021e6b88 ".wwdata.021e6b88" abs32 RW
#pragma section TABLE_021e6b88 begin
extern "C" { const LayoutRecord data_ov016_021e6b88[] = {
  {0x10, 100, 56, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6180)},
  {0x10, 140, 56, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6178)},
  {0x10, 180, 56, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6190)},
  {0x10, 220, 56, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6278)},
  {0x10, 100, 88, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6280)},
  {0x10, 140, 88, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6198)},
  {0x10, 180, 88, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6128)},
  {0x10, 220, 88, 16, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6130)},
  {0x10, 40, 88, 16, 16, {46, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6118)},
  {0x10, 0, 0, 0, 0, {59, 68, 59, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e6b88 end

#pragma define_section TABLE_021e6948 ".wwdata.021e6948" abs32 RW
#pragma section TABLE_021e6948 begin
extern "C" { const LayoutRecord data_ov016_021e6948[] = {
  {0x10, 100, 56, 12, 8, {75, 91, 125, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6150)},
  {0x10, 140, 56, 12, 8, {77, 93, 127, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6140)},
  {0x10, 180, 56, 12, 8, {79, 95, 129, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6108)},
  {0x10, 220, 56, 12, 8, {81, 97, 131, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e62e0)},
  {0x10, 100, 88, 12, 8, {83, 99, 133, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6120)},
  {0x10, 140, 88, 12, 8, {85, 101, 135, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e60f0)},
  {0x10, 180, 88, 12, 8, {87, 103, 137, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e60f8)},
  {0x10, 220, 88, 12, 8, {89, 105, 139, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e62f0)},
  {0x10, 0, 0, 0, 0, {70, 71, 72, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e6948 end

#pragma define_section TABLE_021e6690 ".wwdata.021e6690" abs32 RW
#pragma section TABLE_021e6690 begin
extern "C" { const LayoutRecord data_ov016_021e6690[] = {
  {0x10, 76, 92, 28, 28, {141, 143, 145, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e61d8)},
  {0x10, 180, 92, 28, 28, {142, 144, 146, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e62e8)},
  {0x10, 0, 0, 0, 0, {74, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e6690 end
