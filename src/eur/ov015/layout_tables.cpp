/* The layout tables of overlay 15 whose handlers its static initializer
 * (__sinit_ov015_021e3bf4) fills in: each record places one sprite and names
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
  void method_021e08a0();
  void method_021e0a58();
  void method_021e0b2c();
  void method_021e0c00();
  void method_021e0c78();
  void method_021e0d4c();
  void method_021e0e14();
  void method_021e0efc();
  void method_021e0fcc();
  void method_021e1058();
  void method_021e1200();
  void method_021e12c8();
  void method_021e1374();
  void method_021e13ec();
  void method_021e1498();
  void method_021e155c();
  void method_021e1660();
  void method_021e175c();
  void method_021e1798();
  void method_021e17f0();
  void method_021e18c8();
  void method_021e19c4();
  void method_021e1ab0();
  void method_021e1ac0();
  void method_021e1ad4();
  void method_021e1b04();
  void method_021e1b44();
  void method_021e1be8();
  void method_021e202c();
  void method_021e2094();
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
static const SceneHandler callback_021e3d68 = &Scene::method_021e0d4c;
static const SceneHandler callback_021e3d60 = &Scene::method_021e0d4c;
static const SceneHandler callback_021e3e80 = &Scene::method_021e0a58;
static const SceneHandler callback_021e3e78 = &Scene::method_021e0d4c;
static const SceneHandler callback_021e3e70 = &Scene::method_021e0d4c;
static const SceneHandler callback_021e3e68 = &Scene::method_021e17f0;
static const SceneHandler callback_021e3e60 = &Scene::method_021e0c78;
static const unsigned callback_021e3e58[2] = {0x21e3ec0, 0x21e3eb4};
static const SceneHandler callback_021e3e50 = &Scene::method_021e155c;
static const SceneHandler callback_021e3e48 = &Scene::method_021e1660;
static const SceneHandler callback_021e3e40 = &Scene::method_021e1498;
static const SceneHandler callback_021e3e38 = &Scene::method_021e1798;
static const SceneHandler callback_021e3e30 = &Scene::method_021e0efc;
static const SceneHandler callback_021e3e28 = &Scene::method_021e0e14;
static const SceneHandler callback_021e3e20 = &Scene::method_021e0d4c;
static const SceneHandler callback_021e3e18 = &Scene::method_021e1200;
static const SceneHandler callback_021e3e10 = &Scene::method_021e0c00;
static const SceneHandler callback_021e3e08 = &Scene::method_021e12c8;
static const SceneHandler callback_021e3e00 = &Scene::method_021e1be8;
static const SceneHandler callback_021e3df8 = &Scene::method_021e1b04;
static const SceneHandler callback_021e3df0 = &Scene::method_021e1ab0;
static const SceneHandler callback_021e3de8 = &Scene::method_021e0fcc;
static const SceneHandler callback_021e3de0 = &Scene::method_021e175c;
static const SceneHandler callback_021e3dd8 = &Scene::method_021e202c;
static const SceneHandler callback_021e3dd0 = &Scene::method_021e18c8;
static const SceneHandler callback_021e3dc8 = &Scene::method_021e0b2c;
static const SceneHandler callback_021e3dc0 = &Scene::method_021e1058;
static const SceneHandler callback_021e3db8 = &Scene::method_021e1ad4;
static const SceneHandler callback_021e3db0 = &Scene::method_021e1b44;
static const SceneHandler callback_021e3da8 = &Scene::method_021e1ac0;
static const SceneHandler callback_021e3da0 = &Scene::method_021e1798;
static const SceneHandler callback_021e3d98 = &Scene::method_021e155c;
static const SceneHandler callback_021e3d90 = &Scene::method_021e13ec;
static const SceneHandler callback_021e3d88 = &Scene::method_021e08a0;
static const SceneHandler callback_021e3d80 = &Scene::method_021e19c4;
static const SceneHandler callback_021e3d78 = &Scene::method_021e1374;
static const SceneHandler callback_021e3d70 = &Scene::method_021e2094;
#pragma force_active reset

#pragma define_section TABLE_021e42a4 ".wwdata.021e42a4" abs32 RW
#pragma section TABLE_021e42a4 begin
extern "C" { const LayoutRecord data_ov015_021e42a4[] = {
  {0x10, 32, 180, 32, 13, {35, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3e80)},
  {0x10, 96, 180, 32, 13, {38, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3dc8)},
  {0x10, 160, 180, 32, 13, {41, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3e10)},
  {0x10, 224, 180, 32, 13, {44, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3e60)},
}; }
#pragma section TABLE_021e42a4 end

#pragma define_section TABLE_021e43a4 ".wwdata.021e43a4" abs32 RW
#pragma section TABLE_021e43a4 begin
extern "C" { const LayoutRecord data_ov015_021e43a4[] = {
  {0x10, 56, 44, 0, 0, {99, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 48, 16, {60, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3d60)},
  {0x10, 0, 0, 16, 16, {59, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3e70)},
  {0x10, 0, 0, 16, 16, {59, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3d68)},
  {0x10, 0, 0, 16, 16, {59, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3e78)},
  {0x10, 0, 0, 16, 16, {59, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3e20)},
  {0x10, 0, 0, 0, 0, {79, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {80, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {83, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 74, 0, 0, {72, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e43a4 end

#pragma define_section TABLE_021e3f24 ".wwdata.021e3f24" abs32 RW
#pragma section TABLE_021e3f24 begin
extern "C" { const LayoutRecord data_ov015_021e3f24[] = {
  {0x10, 218, 150, 24, 8, {49, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3e28)},
  {0x10, 95, 150, 24, 8, {51, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3e30)},
}; }
#pragma section TABLE_021e3f24 end
