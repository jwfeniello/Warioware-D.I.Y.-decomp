/* The layout tables of overlay 1 whose handlers its static initializer
 * (__sinit_ov001_021e1170) fills in: each record places one sprite and names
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
  void method_021e0334();
  void method_021e0568();
  void method_021e066c();
  void method_021e06f4();
  void method_021e0700();
  void method_021e0854();
  void method_021e08e4();
  void method_021e09e8();
  void method_021e0bc4();
  void method_021e0c7c();
  void method_021e0d80();
  void method_021e0e0c();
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
static const SceneHandler callback_021e1280 = &Scene::method_021e0c7c;
static const SceneHandler callback_021e1308 = &Scene::method_021e0334;
static const SceneHandler callback_021e1300 = &Scene::method_021e0334;
static const SceneHandler callback_021e12f8 = &Scene::method_021e0334;
static const SceneHandler callback_021e12f0 = &Scene::method_021e0c7c;
static const SceneHandler callback_021e12e8 = &Scene::method_021e0d80;
static const SceneHandler callback_021e12e0 = &Scene::method_021e0e0c;
static const SceneHandler callback_021e12d8 = &Scene::method_021e0854;
static const SceneHandler callback_021e12d0 = &Scene::method_021e0bc4;
static const SceneHandler callback_021e12c8 = &Scene::method_021e0334;
static const SceneHandler callback_021e12c0 = &Scene::method_021e09e8;
static const SceneHandler callback_021e12b8 = &Scene::method_021e09e8;
static const SceneHandler callback_021e12b0 = &Scene::method_021e06f4;
static const SceneHandler callback_021e12a8 = &Scene::method_021e066c;
static const SceneHandler callback_021e12a0 = &Scene::method_021e0700;
static const SceneHandler callback_021e1298 = &Scene::method_021e0334;
static const SceneHandler callback_021e1290 = &Scene::method_021e08e4;
static const SceneHandler callback_021e1288 = &Scene::method_021e0568;
#pragma force_active reset

#pragma define_section TABLE_021e1994 ".wwdata.021e1994" abs32 RW
#pragma section TABLE_021e1994 begin
extern "C" { const LayoutRecord data_ov001_021e1994[] = {
  {0x10, 128, 84, 32, 32, {32, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_021e12c8)},
  {0x10, 48, 35, 32, 32, {34, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_021e12f8)},
  {0x10, 208, 35, 32, 32, {36, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_021e1298)},
  {0x10, 48, 114, 32, 32, {38, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_021e1300)},
  {0x10, 208, 114, 32, 32, {41, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_021e1308)},
  {0x10, 128, 127, 0, 0, {57, 0, 0, 0}, -1, -1, 0},
  {0x10, 48, 78, 0, 0, {59, 0, 0, 0}, -1, -1, 0},
  {0x10, 208, 77, 0, 0, {61, 0, 0, 0}, -1, -1, 0},
  {0x10, 48, 156, 0, 0, {63, 0, 0, 0}, -1, -1, 0},
  {0x10, 208, 156, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 116, 0, 0, {43, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e1994 end

#pragma define_section TABLE_021e1694 ".wwdata.021e1694" abs32 RW
#pragma section TABLE_021e1694 begin
extern "C" { const LayoutRecord data_ov001_021e1694[] = {
  {0x10, 16, 177, 12, 12, {53, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e12a8)},
  {0x10, 224, 177, 29, 16, {55, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_021e1288)},
}; }
#pragma section TABLE_021e1694 end
