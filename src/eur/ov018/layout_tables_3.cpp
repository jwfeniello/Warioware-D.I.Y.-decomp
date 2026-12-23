/* The layout tables of overlay 18 whose handlers its static initializer
 * (__sinit_ov018_02208400) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
  void method_021f98e8();
  void method_021f9c2c();
  void method_021f9ef8();
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void method_0200fae8();
  void method_0200fb3c();
  void method_021f9794();
  void method_021f996c();
  void method_021f99dc();
  void method_021f9cb8();
  void method_021f9cd0();
  void method_021f9f8c();
  void method_021f9fa8();
  void method_021f9fb4();
  void method_021fa18c();
  void method_021fa20c();
  void method_021fa258();
  void method_021fa2c8();
  void method_021fa50c();
  void method_021fa5fc();
  void method_021fa698();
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
static const ControlHandler callback_0220d0e4 = &Control::method_021f9ef8;
static const ControlHandler callback_0220d0ec = &Control::method_021f9c2c;
static const SceneHandler callback_0220d0dc = &Scene::method_021fa18c;
static const ControlHandler callback_0220d1dc = &Control::method_021f98e8;
static const SceneHandler callback_0220d1d4 = &Scene::method_0200fb3c;
static const SceneHandler callback_0220d1cc = &Scene::method_021f9cb8;
static const SceneHandler callback_0220d1c4 = &Scene::method_021f9794;
static const SceneHandler callback_0220d1bc = &Scene::method_021fa50c;
static const SceneHandler callback_0220d1b4 = &Scene::method_021f996c;
static const SceneHandler callback_0220d1ac = &Scene::method_021f9794;
static const SceneHandler callback_0220d1a4 = &Scene::method_0200fae8;
static const ControlHandler callback_0220d19c = &Control::method_021f9ef8;
static const SceneHandler callback_0220d194 = &Scene::method_021f99dc;
static const ControlHandler callback_0220d18c = &Control::method_021f98e8;
static const ControlHandler callback_0220d184 = &Control::method_021f9ef8;
static const SceneHandler callback_0220d17c = &Scene::method_021f9794;
static const SceneHandler callback_0220d174 = &Scene::method_021f9f8c;
static const SceneHandler callback_0220d16c = &Scene::method_021f9fa8;
static const SceneHandler callback_0220d164 = &Scene::method_021f9794;
static const SceneHandler callback_0220d15c = &Scene::method_021fa2c8;
static const SceneHandler callback_0220d154 = &Scene::method_0200fae8;
static const SceneHandler callback_0220d14c = &Scene::method_021fa20c;
static const ControlHandler callback_0220d144 = &Control::method_021f9c2c;
static const SceneHandler callback_0220d13c = &Scene::method_021f9cd0;
static const SceneHandler callback_0220d134 = &Scene::method_021fa5fc;
static const SceneHandler callback_0220d12c = &Scene::method_021fa698;
static const SceneHandler callback_0220d124 = &Scene::method_021fa18c;
static const ControlHandler callback_0220d11c = &Control::method_021f9ef8;
static const SceneHandler callback_0220d114 = &Scene::method_021fa258;
static const ControlHandler callback_0220d10c = &Control::method_021f9ef8;
static const ControlHandler callback_0220d104 = &Control::method_021f9c2c;
static const SceneHandler callback_0220d0fc = &Scene::method_021f9fb4;
static const ControlHandler callback_0220d0f4 = &Control::method_021f9ef8;
#pragma force_active reset

#pragma define_section TABLE_0220d334 ".wwdata.0220d334" abs32 RW
#pragma section TABLE_0220d334 begin
extern "C" { const LayoutRecord data_ov018_0220d334[] = {
  {0x10, 113, 108, 8, 8, {321, 0, 0, 0}, -1, 14, 0, callback_0220d18c},
  {0x10, 143, 108, 8, 8, {323, 0, 0, 0}, -1, 14, 0, callback_0220d1dc},
  {0x10, 113, 108, 0, 0, {320, 0, 0, 0}, -1, -1, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220d334 end

#pragma define_section TABLE_0220d474 ".wwdata.0220d474" abs32 RW
#pragma section TABLE_0220d474 begin
extern "C" { const LayoutRecord data_ov018_0220d474[] = {
  {0x10, 98, 108, 8, 8, {325, 0, 0, 0}, -1, 14, 0, callback_0220d104},
  {0x10, 128, 108, 8, 8, {327, 0, 0, 0}, -1, 14, 0, callback_0220d0ec},
  {0x10, 158, 108, 8, 8, {329, 0, 0, 0}, -1, 14, 0, callback_0220d144},
  {0x10, 98, 108, 0, 0, {320, 0, 0, 0}, -1, -1, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220d474 end

#pragma define_section TABLE_0220d5f4 ".wwdata.0220d5f4" abs32 RW
#pragma section TABLE_0220d5f4 begin
extern "C" { const LayoutRecord data_ov018_0220d5f4[] = {
  {0x10, 53, 108, 8, 8, {331, 0, 0, 0}, -1, 14, 0, callback_0220d0f4},
  {0x10, 83, 108, 8, 8, {333, 0, 0, 0}, -1, 14, 0, callback_0220d10c},
  {0x10, 113, 108, 8, 8, {335, 0, 0, 0}, -1, 14, 0, callback_0220d0e4},
  {0x10, 143, 108, 8, 8, {337, 0, 0, 0}, -1, 14, 0, callback_0220d184},
  {0x10, 173, 108, 8, 8, {339, 0, 0, 0}, -1, 14, 0, callback_0220d11c},
  {0x10, 203, 108, 8, 8, {341, 0, 0, 0}, -1, 14, 0, callback_0220d19c},
  {0x10, 53, 108, 0, 0, {320, 0, 0, 0}, -1, -1, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220d5f4 end

#pragma define_section TABLE_0220d274 ".wwdata.0220d274" abs32 RW
#pragma section TABLE_0220d274 begin
extern "C" { const LayoutRecord data_ov018_0220d274[] = {
  {0x10, 128, 113, 32, 8, {343, 0, 0, 0}, -1, 7, 0, 0},
  {0x10, 132, 64, 0, 0, {318, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 68, 0, 0, {319, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220d274 end
