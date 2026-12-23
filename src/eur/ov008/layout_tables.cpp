/* The layout tables of overlay 8 whose handlers its static initializer
 * (__sinit_ov008_021e5fc8) fills in: each record places one sprite and names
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
  void method_021e0a6c();
  void method_021e0e74();
  void method_021e0e90();
  void method_021e0f38();
  void method_021e100c();
  void method_021e1174();
  void method_021e1410();
  void method_021e1444();
  void method_021e1b6c();
  void method_021e1c7c();
  void method_021e1d40();
  void method_021e1db8();
  void method_021e21d4();
  void method_021e2234();
  void method_021e2314();
  void method_021e23d0();
  void method_021e2448();
  void method_021e24f8();
  void method_021e25d0();
  void method_021e26e8();
  void method_021e2778();
  void method_021e29c4();
  void method_021e2a04();
  void method_021e2c98();
  void method_021e2d9c();
  void method_021e2f10();
  void method_021e3084();
  void method_021e3164();
  void method_021e3310();
  void method_021e3424();
  void method_021e34e4();
  void method_021e35dc();
  void method_021e3610();
  void method_021e3674();
  void method_021e36ac();
  void method_021e3710();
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
static const SceneHandler callback_021e6250 = &Scene::method_021e26e8;
static const SceneHandler callback_021e6240 = &Scene::method_021e3084;
static const SceneHandler callback_021e6248 = &Scene::method_021e2448;
static const SceneHandler callback_021e63a8 = &Scene::method_021e1db8;
static const SceneHandler callback_021e63a0 = &Scene::method_021e1d40;
static const SceneHandler callback_021e6398 = &Scene::method_021e3610;
static const SceneHandler callback_021e6390 = &Scene::method_021e3424;
static const SceneHandler callback_021e6388 = &Scene::method_021e0e90;
static const SceneHandler callback_021e6380 = &Scene::method_021e3674;
static const SceneHandler callback_021e6378 = &Scene::method_021e29c4;
static const SceneHandler callback_021e6370 = &Scene::method_021e1410;
static const SceneHandler callback_021e6368 = &Scene::method_021e0f38;
static const SceneHandler callback_021e6360 = &Scene::method_021e0e90;
static const SceneHandler callback_021e6358 = &Scene::method_021e100c;
static const SceneHandler callback_021e6350 = &Scene::method_021e0a6c;
static const SceneHandler callback_021e6348 = &Scene::method_021e34e4;
static const SceneHandler callback_021e6340 = &Scene::method_021e24f8;
static const SceneHandler callback_021e6338 = &Scene::method_021e1c7c;
static const SceneHandler callback_021e6330 = &Scene::method_021e1c7c;
static const SceneHandler callback_021e6328 = &Scene::method_021e2a04;
static const SceneHandler callback_021e6320 = &Scene::method_021e2c98;
static const SceneHandler callback_021e6318 = &Scene::method_021e3674;
static const SceneHandler callback_021e6310 = &Scene::method_021e35dc;
static const SceneHandler callback_021e6308 = &Scene::method_021e2d9c;
static const SceneHandler callback_021e6300 = &Scene::method_021e1b6c;
static const SceneHandler callback_021e62f8 = &Scene::method_021e2314;
static const SceneHandler callback_021e62f0 = &Scene::method_021e3310;
static const SceneHandler callback_021e62e8 = &Scene::method_021e2234;
static const SceneHandler callback_021e62e0 = &Scene::method_021e2778;
static const SceneHandler callback_021e62d8 = &Scene::method_021e0e90;
static const SceneHandler callback_021e62d0 = &Scene::method_021e1174;
static const SceneHandler callback_021e62c8 = &Scene::method_021e2f10;
static const SceneHandler callback_021e62c0 = &Scene::method_021e21d4;
static const SceneHandler callback_021e62b8 = &Scene::method_021e1444;
static const SceneHandler callback_021e62b0 = &Scene::method_021e3610;
static const SceneHandler callback_021e62a8 = &Scene::method_021e0e74;
static const SceneHandler callback_021e62a0 = &Scene::method_021e23d0;
static const SceneHandler callback_021e6298 = &Scene::method_021e3164;
static const SceneHandler callback_021e6290 = &Scene::method_021e36ac;
static const SceneHandler callback_021e6288 = &Scene::method_021e25d0;
static const SceneHandler callback_021e6280 = &Scene::method_021e1db8;
static const SceneHandler callback_021e6278 = &Scene::method_021e1db8;
static const SceneHandler callback_021e6270 = &Scene::method_021e2448;
static const SceneHandler callback_021e6268 = &Scene::method_021e36ac;
static const SceneHandler callback_021e6260 = &Scene::method_021e3710;
static const SceneHandler callback_021e6258 = &Scene::method_021e3084;
#pragma force_active reset

#pragma define_section TABLE_021e6aa4 ".wwdata.021e6aa4" abs32 RW
#pragma section TABLE_021e6aa4 begin
extern "C" { const LayoutRecord data_ov008_021e6aa4[] = {
  {0x10, 128, 40, 95, 24, {54, 57, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6388)},
  {0x10, 128, 88, 95, 24, {56, 57, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e62d8)},
  {0x10, 128, 136, 95, 24, {55, 57, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6360)},
  {0x10, 128, 136, 0, 0, {79, 0, 0, 0}, -1, -1, 0},
  {0x20, 128, 26, 0, 0, {220, 0, 0, 0}, -1, -1, 0},
  {0x20, 100, 78, 0, 0, {221, 0, 0, 0}, -1, -1, 0},
  {0x20, 161, 80, 0, 0, {222, 0, 0, 0}, -1, -1, 0},
  {0x20, 128, 139, 0, 0, {223, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 168, 23, 10, {215, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e6368)},
  {0x10, 224, 177, 29, 16, {35, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e6358)},
  {0x10, 32, 177, 29, 16, {37, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e62d0)},
}; }
#pragma section TABLE_021e6aa4 end

#pragma define_section TABLE_021e6d64 ".wwdata.021e6d64" abs32 RW
#pragma section TABLE_021e6d64 begin
extern "C" { const LayoutRecord data_ov008_021e6d64[] = {
  {0x10, 16, 181, 24, 8, {49, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e63a0)},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e6278)},
  {0x10, 22, 181, 18, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e62c0)},
  {0x10, 228, 181, 24, 8, {39, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e63a8)},
  {0x10, 228, 181, 24, 8, {41, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e6280)},
  {0x10, 158, 181, 24, 8, {43, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e62e8)},
  {0x10, 98, 181, 24, 8, {45, 45, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e62f8)},
  {0x10, 98, 181, 24, 8, {47, 47, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e62a0)},
  {0x20, 12, 11, 0, 0, {219, 0, 0, 0}, -1, -1, 0},
  {0x20, 67, 17, 0, 0, {89, 0, 0, 0}, -1, -1, 0},
  {0x20, 32, 176, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 181, 18, 8, {3, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e6250)},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e6288)},
}; }
#pragma section TABLE_021e6d64 end

#pragma define_section TABLE_021e6964 ".wwdata.021e6964" abs32 RW
#pragma section TABLE_021e6964 begin
extern "C" { const LayoutRecord data_ov008_021e6964[] = {
  {0x10, 72, 119, 32, 32, {58, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6270)},
  {0x10, 184, 119, 32, 32, {61, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6248)},
  {0x10, 72, 119, 0, 0, {80, 0, 0, 0}, -1, -1, 0},
  {0x10, 72, 68, 0, 0, {98, 0, 0, 0}, -1, -1, 0},
  {0x10, 184, 68, 0, 0, {99, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e6964 end

#pragma define_section TABLE_021e6864 ".wwdata.021e6864" abs32 RW
#pragma section TABLE_021e6864 begin
extern "C" { const LayoutRecord data_ov008_021e6864[] = {
  {0x10, 72, 119, 32, 32, {76, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6240)},
  {0x10, 184, 119, 32, 32, {77, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021e6258)},
  {0x10, 72, 119, 0, 0, {80, 0, 0, 0}, -1, -1, 0},
  {0x20, 80, 104, 0, 0, {120, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e6864 end
