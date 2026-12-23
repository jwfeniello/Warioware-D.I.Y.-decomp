/* The layout tables of overlay 51 whose handlers its static initializer
 * (__sinit_ov051_021e28f4) fills in: each record places one sprite and names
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
  void method_021e05e0();
  void method_021e067c();
  void method_021e06f8();
  void method_021e07ac();
  void method_021e0858();
  void method_021e093c();
  void method_021e0994();
  void method_021e0a40();
  void method_021e0be8();
  void method_021e0c40();
  void method_021e0cec();
  void method_021e0de8();
  void method_021e0e40();
  void method_021e0f24();
  void method_021e107c();
  void method_021e11c4();
  void method_021e1298();
  void method_021e1384();
  void method_021e13e0();
  void method_021e1440();
  void method_021e1558();
  void method_021e15ec();
  void method_021e1628();
  void method_021e1d0c();
  void method_021e1ddc();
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
static const SceneHandler callback_021e2e90 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2e98 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2e80 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2ea0 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2e88 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3060 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3058 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3050 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3048 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3040 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3038 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3030 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3028 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3020 = &Scene::method_021e05e0;
static const SceneHandler callback_021e3018 = &Scene::method_021e13e0;
static const SceneHandler callback_021e3010 = &Scene::method_021e067c;
static const SceneHandler callback_021e3008 = &Scene::method_021e067c;
static const SceneHandler callback_021e3000 = &Scene::method_021e067c;
static const SceneHandler callback_021e2ff8 = &Scene::method_021e067c;
static const SceneHandler callback_021e2ff0 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2fe8 = &Scene::method_021e1558;
static const SceneHandler callback_021e2fe0 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2fd8 = &Scene::method_021e0e40;
static const SceneHandler callback_021e2fd0 = &Scene::method_021e0e40;
static const SceneHandler callback_021e2fc8 = &Scene::method_021e0e40;
static const SceneHandler callback_021e2fc0 = &Scene::method_021e0e40;
static const SceneHandler callback_021e2fb8 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2fb0 = &Scene::method_021e1628;
static const SceneHandler callback_021e2fa8 = &Scene::method_021e1298;
static const SceneHandler callback_021e2fa0 = &Scene::method_021e11c4;
static const SceneHandler callback_021e2f98 = &Scene::method_021e06f8;
static const SceneHandler callback_021e2f90 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2f88 = &Scene::method_021e0994;
static const SceneHandler callback_021e2f80 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2f78 = &Scene::method_021e093c;
static const SceneHandler callback_021e2f70 = &Scene::method_021e0858;
static const SceneHandler callback_021e2f68 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2f60 = &Scene::method_021e0a40;
static const SceneHandler callback_021e2f58 = &Scene::method_021e107c;
static const SceneHandler callback_021e2f50 = &Scene::method_021e0cec;
static const SceneHandler callback_021e2f48 = &Scene::method_021e11c4;
static const SceneHandler callback_021e2f40 = &Scene::method_021e1384;
static const SceneHandler callback_021e2f38 = &Scene::method_021e1384;
static const SceneHandler callback_021e2f30 = &Scene::method_021e067c;
static const SceneHandler callback_021e2f28 = &Scene::method_021e0c40;
static const SceneHandler callback_021e2f20 = &Scene::method_021e1d0c;
static const SceneHandler callback_021e2f18 = &Scene::method_021e1ddc;
static const SceneHandler callback_021e2f10 = &Scene::method_021e11c4;
static const SceneHandler callback_021e2f08 = &Scene::method_021e0f24;
static const SceneHandler callback_021e2f00 = &Scene::method_021e07ac;
static const SceneHandler callback_021e2ef8 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2ef0 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2ee8 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2ee0 = &Scene::method_021e0de8;
static const SceneHandler callback_021e2ed8 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2ed0 = &Scene::method_021e0be8;
static const SceneHandler callback_021e2ec8 = &Scene::method_021e1440;
static const SceneHandler callback_021e2ec0 = &Scene::method_021e15ec;
static const SceneHandler callback_021e2eb8 = &Scene::method_021e1384;
static const SceneHandler callback_021e2eb0 = &Scene::method_021e11c4;
static const SceneHandler callback_021e2ea8 = &Scene::method_021e0f24;
#pragma force_active reset

#pragma define_section TABLE_021e30a8 ".wwdata.021e30a8" abs32 RW
#pragma section TABLE_021e30a8 begin
extern "C" { const LayoutRecord data_ov051_021e30a8[] = {
  {0x10, 32, 179, 24, 8, {8, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e2fb0)},
}; }
#pragma section TABLE_021e30a8 end

#pragma define_section TABLE_021e4068 ".wwdata.021e4068" abs32 RW
#pragma section TABLE_021e4068 begin
extern "C" { const LayoutRecord data_ov051_021e4068[] = {
  {0x10, 40, 144, 10, 10, {10, 16, 10, 0}, -1, 26, 0, static_cast<ControlHandler>(callback_021e2eb8)},
  {0x10, 23, 144, 10, 10, {13, 0, 0, 0}, -1, 27, 0, static_cast<ControlHandler>(callback_021e2fa8)},
  {0x10, 31, 91, 0, 0, {169, 0, 0, 0}, -1, -1, 0},
  {0x10, 32, 92, 0, 0, {120, 0, 0, 0}, -1, -1, 0},
  {0x10, 96, 92, 0, 0, {120, 0, 0, 0}, -1, -1, 0},
  {0x10, 32, 92, 26, 26, {168, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ec8)},
  {0x10, 72, 100, 12, 16, {186, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f98)},
  {0x10, 238, 108, 10, 10, {271, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f00)},
  {0x10, 128, 108, 10, 10, {273, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f88)},
  {0x10, 92, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 95, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 98, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 101, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 104, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 107, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 110, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 113, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 116, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 119, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 122, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 125, 93, 10, 10, {281, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 93, 10, 10, {280, 0, 0, 0}, -1, -1, 0},
  {0x10, 131, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 134, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 137, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 140, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 143, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 149, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 152, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 155, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 158, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 161, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
  {0x10, 164, 93, 10, 10, {282, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e4068 end

#pragma define_section TABLE_021e3a68 ".wwdata.021e3a68" abs32 RW
#pragma section TABLE_021e3a68 begin
extern "C" { const LayoutRecord data_ov051_021e3a68[] = {
  {0x10, 18, 20, 8, 8, {48, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f90)},
  {0x10, 38, 20, 8, 8, {51, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ef8)},
  {0x10, 58, 20, 8, 8, {54, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ee8)},
  {0x10, 78, 20, 8, 8, {57, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2e98)},
  {0x10, 98, 20, 8, 8, {60, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f80)},
  {0x10, 118, 20, 8, 8, {63, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ef0)},
  {0x10, 138, 20, 8, 8, {66, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ea0)},
  {0x10, 158, 20, 8, 8, {69, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ed8)},
  {0x10, 178, 20, 8, 8, {72, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2e80)},
  {0x10, 198, 20, 8, 8, {75, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2e90)},
  {0x10, 218, 20, 8, 8, {78, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2fb8)},
  {0x10, 238, 20, 8, 8, {81, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2fe0)},
  {0x10, 18, 44, 8, 8, {84, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2e88)},
  {0x10, 38, 44, 8, 8, {87, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f68)},
  {0x10, 58, 44, 8, 8, {90, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ff0)},
  {0x10, 78, 44, 8, 8, {93, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3060)},
  {0x10, 98, 44, 8, 8, {96, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3058)},
  {0x10, 118, 44, 8, 8, {99, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3050)},
  {0x10, 138, 44, 8, 8, {102, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3048)},
  {0x10, 158, 44, 8, 8, {105, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3040)},
  {0x10, 178, 44, 8, 8, {108, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3038)},
  {0x10, 198, 44, 8, 8, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3030)},
  {0x10, 218, 44, 8, 8, {114, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3028)},
  {0x10, 238, 44, 8, 8, {117, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3020)},
}; }
#pragma section TABLE_021e3a68 end

#pragma define_section TABLE_021e33e8 ".wwdata.021e33e8" abs32 RW
#pragma section TABLE_021e33e8 begin
extern "C" { const LayoutRecord data_ov051_021e33e8[] = {
  {0x10, 80, 74, 24, 10, {171, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3010)},
  {0x10, 118, 74, 24, 10, {174, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3008)},
  {0x10, 156, 74, 24, 10, {177, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3000)},
  {0x10, 194, 74, 24, 10, {180, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ff8)},
  {0x10, 232, 74, 24, 10, {183, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f30)},
}; }
#pragma section TABLE_021e33e8 end

#pragma define_section TABLE_021e3528 ".wwdata.021e3528" abs32 RW
#pragma section TABLE_021e3528 begin
extern "C" { const LayoutRecord data_ov051_021e3528[] = {
  {0x10, 79, 142, 12, 6, {275, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f28)},
  {0x10, 114, 147, 12, 14, {189, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2fd8)},
  {0x10, 138, 147, 12, 14, {192, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2fd0)},
  {0x10, 114, 171, 12, 14, {195, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2fc8)},
  {0x10, 138, 171, 12, 14, {198, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2fc0)},
}; }
#pragma section TABLE_021e3528 end

#pragma define_section TABLE_021e3668 ".wwdata.021e3668" abs32 RW
#pragma section TABLE_021e3668 begin
extern "C" { const LayoutRecord data_ov051_021e3668[] = {
  {0x10, 192, 144, 10, 10, {252, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f10)},
  {0x10, 177, 159, 10, 10, {254, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f48)},
  {0x10, 207, 159, 10, 10, {258, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2eb0)},
  {0x10, 192, 174, 10, 10, {256, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2fa0)},
  {0x10, 192, 144, 0, 0, {212, 0, 0, 0}, -1, -1, 0},
  {0x10, 177, 159, 0, 0, {214, 0, 0, 0}, -1, -1, 0},
  {0x10, 207, 159, 0, 0, {218, 0, 0, 0}, -1, -1, 0},
  {0x10, 192, 174, 0, 0, {216, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 138, 8, 6, {264, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2ea8)},
  {0x10, 230, 181, 8, 6, {266, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2f08)},
  {0x10, 230, 160, 0, 0, {207, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 136, 0, 0, {208, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 112, 0, 0, {209, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 208, 0, 0, {210, 0, 0, 0}, -1, -1, 0},
  {0x10, 230, 184, 0, 0, {211, 0, 0, 0}, -1, -1, 0},
  {0x10, 246, 142, 0, 0, {268, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e3668 end
