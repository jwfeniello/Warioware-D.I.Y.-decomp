/* The layout tables of overlay 6 whose handlers its static initializer
 * (__sinit_ov006_021e22f0) fills in: each record places one sprite and names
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
  void method_02036a74();
  void method_021e0364();
  void method_021e0390();
  void method_021e03c0();
  void method_021e059c();
  void method_021e073c();
  void method_021e08fc();
  void method_021e0c00();
  void method_021e0e74();
  void method_021e0fd8();
  void method_021e1034();
  void method_021e10f4();
  void method_021e1300();
  void method_021e1598();
  void method_021e1644();
  void method_021e17b8();
  void method_021e17c4();
  void method_021e1960();
  void method_021e1ac8();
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
static const SceneHandler callback_021e24b0 = &Scene::method_021e03c0;
static const SceneHandler callback_021e24a0 = &Scene::method_021e1ac8;
static const SceneHandler callback_021e24a8 = &Scene::method_021e0364;
static const SceneHandler callback_021e2570 = &Scene::method_021e0364;
static const SceneHandler callback_021e2568 = &Scene::method_021e1960;
static const SceneHandler callback_021e2560 = &Scene::method_021e0c00;
static const SceneHandler callback_021e2558 = &Scene::method_021e0364;
static const SceneHandler callback_021e2550 = &Scene::method_021e1598;
static const SceneHandler callback_021e2548 = &Scene::method_021e0390;
static const SceneHandler callback_021e2540 = &Scene::method_021e1034;
static const SceneHandler callback_021e2538 = &Scene::method_021e0364;
static const SceneHandler callback_021e2530 = &Scene::method_021e059c;
static const SceneHandler callback_021e2528 = &Scene::method_021e08fc;
static const SceneHandler callback_021e2520 = &Scene::method_021e0364;
static const SceneHandler callback_021e2518 = &Scene::method_021e17b8;
static const SceneHandler callback_021e2510 = &Scene::method_021e0c00;
static const SceneHandler callback_021e2508 = &Scene::method_021e0e74;
static const SceneHandler callback_021e2500 = &Scene::method_021e1300;
static const SceneHandler callback_021e24f8 = &Scene::method_021e17c4;
static const SceneHandler callback_021e24f0 = &Scene::method_021e0fd8;
static const SceneHandler callback_021e24e8 = &Scene::method_021e03c0;
static const SceneHandler callback_021e24e0 = &Scene::method_021e1644;
static const SceneHandler callback_021e24d8 = &Scene::method_021e0364;
static const SceneHandler callback_021e24d0 = &Scene::method_02036a74;
static const SceneHandler callback_021e24c8 = &Scene::method_021e10f4;
static const SceneHandler callback_021e24c0 = &Scene::method_02036a74;
static const SceneHandler callback_021e24b8 = &Scene::method_021e073c;
#pragma force_active reset

#pragma define_section TABLE_021e2ba4 ".wwdata.021e2ba4" abs32 RW
#pragma section TABLE_021e2ba4 begin
extern "C" { const LayoutRecord data_ov006_021e2ba4[] = {
  {0x10, 40, 48, 25, 32, {47, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e2520)},
  {0x10, 130, 60, 25, 32, {49, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e24d8)},
  {0x10, 49, 125, 28, 28, {51, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e2538)},
  {0x10, 139, 150, 28, 28, {53, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e24a8)},
  {0x10, 223, 37, 22, 28, {55, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e2570)},
  {0x10, 217, 110, 28, 28, {57, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e2558)},
  {0x10, -128, -96, 0, 0, {59, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e2ba4 end

#pragma define_section TABLE_021e272c ".wwdata.021e272c" abs32 RW
#pragma section TABLE_021e272c begin
extern "C" { const LayoutRecord data_ov006_021e272c[] = {
  {0x10, 181, 81, 40, 40, {71, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e2560)},
  {0x10, 76, 81, 40, 40, {69, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e2510)},
  {0x10, -128, -96, 0, 0, {73, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e272c end

#pragma define_section TABLE_021e27ec ".wwdata.021e27ec" abs32 RW
#pragma section TABLE_021e27ec begin
extern "C" { const LayoutRecord data_ov006_021e27ec[] = {
  {0x10, 128, 146, 18, 8, {84, 0, 0, 0}, -1, 328, 0, static_cast<ControlHandler>(callback_021e2550)},
  {0x10, 128, 119, 0, 0, {79, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 71, 0, 0, {80, 81, 82, 83}, -1, -1, 0},
}; }
#pragma section TABLE_021e27ec end

#pragma define_section TABLE_021e2aa4 ".wwdata.021e2aa4" abs32 RW
#pragma section TABLE_021e2aa4 begin
extern "C" { const LayoutRecord data_ov006_021e2aa4[] = {
  {0x10, 16, 177, 10, 10, {37, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e2548)},
  {0x10, 32, 177, 29, 16, {41, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e24c0)},
  {0x10, 32, 177, 29, 16, {43, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e24d0)},
  {0x10, 224, 177, 29, 16, {39, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e24e8)},
}; }
#pragma section TABLE_021e2aa4 end
