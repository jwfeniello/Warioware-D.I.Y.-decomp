/* The layout tables of overlay 12 whose handlers its static initializer
 * (__sinit_ov012_021ed29c) fills in: each record places one sprite and names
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
  void method_021e2778();
  void method_021e27bc();
  void method_021e27e8();
  void method_021e28dc();
  void method_021e2984();
  void method_021e2a58();
  void method_021e2f90();
  void method_021e3388();
  void method_021e34f4();
  void method_021e3694();
  void method_021e3704();
  void method_021e37cc();
  void method_021e38c4();
  void method_021e3954();
  void method_021e39dc();
  void method_021e3a40();
  void method_021e3aa4();
  void method_021e3c94();
  void method_021e3d00();
  void method_021e3dac();
  void method_021e3e14();
  void method_021e3e98();
  void method_021e402c();
  void method_021e41b8();
  void method_021e4420();
  void method_021e44ac();
  void method_021e45e0();
  void method_021e4960();
  void method_021e4b90();
  void method_021e4c20();
  void method_021e4c2c();
  void method_021e4d84();
  void method_021e4e08();
  void method_021e4f38();
  void method_021e5014();
  void method_021e50a8();
  void method_021e51dc();
  void method_021e51e8();
  void method_021e5554();
  void method_021e5600();
  void method_021e58d0();
  void method_021e5bcc();
  void method_021e5bd8();
  void method_021e5c68();
  void method_021e5df0();
  void method_021e5eb4();
  void method_021e5ef4();
  void method_021e6070();
  void method_021e6180();
  void method_021e6488();
  void method_021e673c();
  void method_021e67fc();
  void method_021e6944();
  void method_021e6954();
  void method_021e6964();
  void method_021e6a9c();
  void method_021e6c20();
  void method_021e6d1c();
  void method_021e6e60();
  void method_021e6eb4();
  void method_021e6f04();
  void method_021e6fe0();
  void method_021e7104();
  void method_021e723c();
  void method_021e7278();
  void method_021e7350();
  void method_021e73ec();
  void method_021e7524();
  void method_021e7554();
  void method_021e75c8();
  void method_021e75fc();
  void method_021e7630();
  void method_021e7808();
  void method_021e7828();
  void method_021e787c();
  void method_021e78a8();
  void method_021e7a90();
  void method_021e7b70();
  void method_021e7c48();
  void method_021e7cec();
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
static const SceneHandler callback_021eda68 = &Scene::method_021e5bd8;
static const SceneHandler callback_021eda90 = &Scene::method_021e402c;
static const SceneHandler callback_021eda78 = &Scene::method_021e5554;
static const SceneHandler callback_021eda70 = &Scene::method_021e5c68;
static const SceneHandler callback_021eda80 = &Scene::method_021e7104;
static const SceneHandler callback_021eda60 = &Scene::method_021e58d0;
static const SceneHandler callback_021eda50 = &Scene::method_021e5554;
static const SceneHandler callback_021eda48 = &Scene::method_021e5bd8;
static const SceneHandler callback_021eda88 = &Scene::method_021e5554;
static const SceneHandler callback_021eda58 = &Scene::method_021e3d00;
static const SceneHandler callback_021eda40 = &Scene::method_021e5bd8;
static const SceneHandler callback_021edea8 = &Scene::method_021e5df0;
static const SceneHandler callback_021edea0 = &Scene::method_021e6eb4;
static const SceneHandler callback_021ede98 = &Scene::method_021e5bd8;
static const SceneHandler callback_021ede90 = &Scene::method_021e41b8;
static const SceneHandler callback_021ede88 = &Scene::method_021e3704;
static const SceneHandler callback_021ede80 = &Scene::method_021e3704;
static const SceneHandler callback_021ede78 = &Scene::method_021e3704;
static const SceneHandler callback_021ede70 = &Scene::method_021e3704;
static const SceneHandler callback_021ede68 = &Scene::method_021e3704;
static const SceneHandler callback_021ede60 = &Scene::method_021e3704;
static const SceneHandler callback_021ede58 = &Scene::method_021e3704;
static const SceneHandler callback_021ede50 = &Scene::method_021e3704;
static const SceneHandler callback_021ede48 = &Scene::method_021e3704;
static const SceneHandler callback_021ede40 = &Scene::method_021e3704;
static const SceneHandler callback_021ede38 = &Scene::method_021e3704;
static const SceneHandler callback_021ede30 = &Scene::method_021e3704;
static const SceneHandler callback_021ede28 = &Scene::method_021e3704;
static const SceneHandler callback_021ede20 = &Scene::method_021e3704;
static const SceneHandler callback_021ede18 = &Scene::method_021e3704;
static const SceneHandler callback_021ede10 = &Scene::method_021e3704;
static const SceneHandler callback_021ede08 = &Scene::method_021e5554;
static const SceneHandler callback_021ede00 = &Scene::method_021e73ec;
static const SceneHandler callback_021eddf8 = &Scene::method_021e50a8;
static const SceneHandler callback_021eddf0 = &Scene::method_021e51dc;
static const SceneHandler callback_021edde8 = &Scene::method_021e37cc;
static const SceneHandler callback_021edde0 = &Scene::method_021e38c4;
static const SceneHandler callback_021eddd8 = &Scene::method_021e2a58;
static const SceneHandler callback_021eddd0 = &Scene::method_021e78a8;
static const SceneHandler callback_021eddc8 = &Scene::method_021e6944;
static const SceneHandler callback_021eddc0 = &Scene::method_021e5bcc;
static const SceneHandler callback_021eddb8 = &Scene::method_021e39dc;
static const SceneHandler callback_021eddb0 = &Scene::method_021e7554;
static const SceneHandler callback_021edda8 = &Scene::method_021e3e14;
static const SceneHandler callback_021edda0 = &Scene::method_021e3a40;
static const SceneHandler callback_021edd98 = &Scene::method_021e3a40;
static const SceneHandler callback_021edd90 = &Scene::method_021e7b70;
static const SceneHandler callback_021edd88 = &Scene::method_021e4f38;
static const SceneHandler callback_021edd80 = &Scene::method_021e4f38;
static const SceneHandler callback_021edd78 = &Scene::method_021e4f38;
static const SceneHandler callback_021edd70 = &Scene::method_021e5014;
static const SceneHandler callback_021edd68 = &Scene::method_021e51e8;
static const SceneHandler callback_021edd60 = &Scene::method_021e51dc;
static const SceneHandler callback_021edd58 = &Scene::method_021e6070;
static const SceneHandler callback_021edd50 = &Scene::method_021e27e8;
static const SceneHandler callback_021edd48 = &Scene::method_021e6488;
static const SceneHandler callback_021edd40 = &Scene::method_021e7630;
static const SceneHandler callback_021edd38 = &Scene::method_021e2778;
static const SceneHandler callback_021edd30 = &Scene::method_021e7808;
static const SceneHandler callback_021edd28 = &Scene::method_021e75c8;
static const SceneHandler callback_021edd20 = &Scene::method_021e75fc;
static const SceneHandler callback_021edd18 = &Scene::method_021e7350;
static const SceneHandler callback_021edd10 = &Scene::method_021e6180;
static const SceneHandler callback_021edd08 = &Scene::method_021e75c8;
static const SceneHandler callback_021edd00 = &Scene::method_021e7c48;
static const SceneHandler callback_021edcf8 = &Scene::method_021e5554;
static const SceneHandler callback_021edcf0 = &Scene::method_021e5554;
static const SceneHandler callback_021edce8 = &Scene::method_021e673c;
static const SceneHandler callback_021edce0 = &Scene::method_021e4e08;
static const SceneHandler callback_021edcd8 = &Scene::method_021e67fc;
static const SceneHandler callback_021edcd0 = &Scene::method_021e3388;
static const SceneHandler callback_021edcc8 = &Scene::method_021e27bc;
static const SceneHandler callback_021edcc0 = &Scene::method_021e6180;
static const SceneHandler callback_021edcb8 = &Scene::method_021e6a9c;
static const SceneHandler callback_021edcb0 = &Scene::method_021e6964;
static const SceneHandler callback_021edca8 = &Scene::method_021e41b8;
static const SceneHandler callback_021edca0 = &Scene::method_021e6944;
static const SceneHandler callback_021edc98 = &Scene::method_021e7a90;
static const SceneHandler callback_021edc90 = &Scene::method_021e6944;
static const SceneHandler callback_021edc88 = &Scene::method_021e3e98;
static const SceneHandler callback_021edc80 = &Scene::method_021e45e0;
static const SceneHandler callback_021edc78 = &Scene::method_021e38c4;
static const SceneHandler callback_021edc70 = &Scene::method_021e5554;
static const SceneHandler callback_021edc68 = &Scene::method_021e38c4;
static const SceneHandler callback_021edc60 = &Scene::method_021e3c94;
static const SceneHandler callback_021edc58 = &Scene::method_021e723c;
static const SceneHandler callback_021edc50 = &Scene::method_021e3dac;
static const SceneHandler callback_021edc48 = &Scene::method_021e3aa4;
static const SceneHandler callback_021edc40 = &Scene::method_021e6e60;
static const SceneHandler callback_021edc38 = &Scene::method_021e6f04;
static const SceneHandler callback_021edc30 = &Scene::method_021e7828;
static const SceneHandler callback_021edc28 = &Scene::method_021e44ac;
static const SceneHandler callback_021edc20 = &Scene::method_021e4960;
static const SceneHandler callback_021edc18 = &Scene::method_021e4b90;
static const SceneHandler callback_021edc10 = &Scene::method_021e4d84;
static const SceneHandler callback_021edc08 = &Scene::method_021e4c20;
static const SceneHandler callback_021edc00 = &Scene::method_021e45e0;
static const SceneHandler callback_021edbf8 = &Scene::method_021e7cec;
static const SceneHandler callback_021edbf0 = &Scene::method_021e3e14;
static const SceneHandler callback_021edbe8 = &Scene::method_021e4c2c;
static const SceneHandler callback_021edbe0 = &Scene::method_021e7524;
static const SceneHandler callback_021edbd8 = &Scene::method_021e3694;
static const SceneHandler callback_021edbd0 = &Scene::method_021e2984;
static const SceneHandler callback_021edbc8 = &Scene::method_021e39dc;
static const SceneHandler callback_021edbc0 = &Scene::method_021e6c20;
static const SceneHandler callback_021edbb8 = &Scene::method_021e2a58;
static const SceneHandler callback_021edbb0 = &Scene::method_021e5ef4;
static const SceneHandler callback_021edba8 = &Scene::method_021e6c20;
static const SceneHandler callback_021edba0 = &Scene::method_021e5eb4;
static const SceneHandler callback_021edb98 = &Scene::method_021e6964;
static const SceneHandler callback_021edb90 = &Scene::method_021e7808;
static const SceneHandler callback_021edb88 = &Scene::method_021e6c20;
static const SceneHandler callback_021edb80 = &Scene::method_021e6d1c;
static const SceneHandler callback_021edb78 = &Scene::method_021e28dc;
static const SceneHandler callback_021edb70 = &Scene::method_021e6964;
static const SceneHandler callback_021edb68 = &Scene::method_021e5554;
static const SceneHandler callback_021edb60 = &Scene::method_021e45e0;
static const SceneHandler callback_021edb58 = &Scene::method_021e6964;
static const SceneHandler callback_021edb50 = &Scene::method_021e2a58;
static const SceneHandler callback_021edb48 = &Scene::method_021e7b70;
static const SceneHandler callback_021edb40 = &Scene::method_021e34f4;
static const SceneHandler callback_021edb38 = &Scene::method_021e41b8;
static const SceneHandler callback_021edb30 = &Scene::method_021e6fe0;
static const SceneHandler callback_021edb28 = &Scene::method_021e3954;
static const SceneHandler callback_021edb20 = &Scene::method_021e7278;
static const SceneHandler callback_021edb18 = &Scene::method_021e2f90;
static const SceneHandler callback_021edb10 = &Scene::method_021e7350;
static const SceneHandler callback_021edb08 = &Scene::method_021e75fc;
static const SceneHandler callback_021edb00 = &Scene::method_021e787c;
static const SceneHandler callback_021edaf8 = &Scene::method_021e787c;
static const SceneHandler callback_021edaf0 = &Scene::method_021e6954;
static const SceneHandler callback_021edae8 = &Scene::method_021e5554;
static const SceneHandler callback_021edae0 = &Scene::method_021e5554;
static const SceneHandler callback_021edad8 = &Scene::method_021e5ef4;
static const SceneHandler callback_021edad0 = &Scene::method_021e5554;
static const SceneHandler callback_021edac8 = &Scene::method_021e4420;
static const SceneHandler callback_021edac0 = &Scene::method_021e2f90;
static const SceneHandler callback_021edab8 = &Scene::method_021e5554;
static const SceneHandler callback_021edab0 = &Scene::method_021e5554;
static const SceneHandler callback_021edaa8 = &Scene::method_021e5600;
static const SceneHandler callback_021edaa0 = &Scene::method_021e5554;
static const SceneHandler callback_021eda98 = &Scene::method_021e5554;
#pragma force_active reset

#pragma define_section TABLE_021ee510 ".wwdata.021ee510" abs32 RW
#pragma section TABLE_021ee510 begin
extern "C" { const LayoutRecord data_ov012_021ee510[] = {
  {0x10, 32, 180, 32, 13, {42, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edcc8)},
  {0x10, 96, 180, 32, 13, {45, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edd50)},
  {0x10, 160, 180, 32, 13, {48, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edb78)},
  {0x10, 224, 180, 32, 13, {51, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edbd0)},
}; }
#pragma section TABLE_021ee510 end

#pragma define_section TABLE_021edf90 ".wwdata.021edf90" abs32 RW
#pragma section TABLE_021edf90 begin
extern "C" { const LayoutRecord data_ov012_021edf90[] = {
  {0x10, 218, 150, 24, 8, {54, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edbb8)},
  {0x10, 95, 150, 24, 8, {57, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edcd0)},
}; }
#pragma section TABLE_021edf90 end

#pragma define_section TABLE_021ee010 ".wwdata.021ee010" abs32 RW
#pragma section TABLE_021ee010 begin
extern "C" { const LayoutRecord data_ov012_021ee010[] = {
  {0x10, 218, 150, 24, 8, {63, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021eddd8)},
  {0x10, 95, 150, 24, 8, {69, 0, 0, 0}, -1, 11, 0, static_cast<ControlHandler>(callback_021edac0)},
}; }
#pragma section TABLE_021ee010 end

#pragma define_section TABLE_021ee610 ".wwdata.021ee610" abs32 RW
#pragma section TABLE_021ee610 begin
extern "C" { const LayoutRecord data_ov012_021ee610[] = {
  {0x10, 218, 150, 24, 8, {63, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edb50)},
  {0x10, 41, 150, 24, 8, {60, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edb40)},
  {0x10, 95, 150, 24, 8, {69, 0, 0, 0}, -1, 11, 0, static_cast<ControlHandler>(callback_021edb18)},
  {0x10, 151, 150, 24, 8, {67, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edbd8)},
}; }
#pragma section TABLE_021ee610 end

#pragma define_section TABLE_021ee090 ".wwdata.021ee090" abs32 RW
#pragma section TABLE_021ee090 begin
extern "C" { const LayoutRecord data_ov012_021ee090[] = {
  {0x10, 221, 150, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021eda90)},
  {0x10, 35, 150, 18, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021edac8)},
}; }
#pragma section TABLE_021ee090 end

#pragma define_section TABLE_021eea10 ".wwdata.021eea10" abs32 RW
#pragma section TABLE_021eea10 begin
extern "C" { const LayoutRecord data_ov012_021eea10[] = {
  {0x10, 80, 80, 9, 9, {89, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edad0)},
  {0x10, 104, 80, 9, 9, {90, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edab0)},
  {0x10, 128, 80, 9, 9, {91, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021eda88)},
  {0x10, 152, 80, 9, 9, {92, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede08)},
  {0x10, 176, 80, 9, 9, {93, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edab8)},
  {0x10, 80, 104, 9, 9, {94, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edaa0)},
  {0x10, 104, 104, 9, 9, {95, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edcf8)},
  {0x10, 128, 104, 9, 9, {96, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edae0)},
  {0x10, 152, 104, 9, 9, {97, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021eda50)},
  {0x10, 176, 104, 9, 9, {98, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edcf0)},
  {0x10, 80, 128, 9, 9, {99, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021eda98)},
  {0x10, 104, 128, 9, 9, {100, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edc70)},
  {0x10, 128, 128, 9, 9, {101, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021eda78)},
  {0x10, 152, 128, 9, 9, {102, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edae8)},
  {0x10, 176, 128, 9, 9, {103, 107, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edb68)},
  {0x10, 80, 80, 0, 0, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 94, 52, 0, 0, {181, 0, 0, 0}, -1, -1, 0},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021edaa8)},
  {0x10, 22, 181, 18, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021eda60)},
}; }
#pragma section TABLE_021eea10 end

#pragma define_section TABLE_021eeed0 ".wwdata.021eeed0" abs32 RW
#pragma section TABLE_021eeed0 begin
extern "C" { const LayoutRecord data_ov012_021eeed0[] = {
  {0x10, 79, 65, 32, 40, {372, 374, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021eda40)},
  {0x10, 160, 65, 32, 40, {372, 374, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021eda48)},
  {0x10, 79, 148, 32, 40, {372, 374, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021eda68)},
  {0x10, 160, 148, 32, 40, {372, 374, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021ede98)},
  {0x10, 79, 65, 0, 0, {380, 0, 0, 0}, -1, -1, 0},
  {0x10, 160, 65, 0, 0, {381, 0, 0, 0}, -1, -1, 0},
  {0x10, 79, 148, 0, 0, {382, 0, 0, 0}, -1, -1, 0},
  {0x10, 160, 148, 0, 0, {383, 0, 0, 0}, -1, -1, 0},
  {0x10, 79, 37, 0, 0, {121, 0, 0, 0}, -1, -1, 0},
  {0x10, 160, 37, 0, 0, {122, 0, 0, 0}, -1, -1, 0},
  {0x10, 79, 120, 0, 0, {123, 0, 0, 0}, -1, -1, 0},
  {0x10, 160, 120, 0, 0, {124, 0, 0, 0}, -1, -1, 0},
  {0x10, 23, 73, 0, 0, {376, 0, 0, 0}, -1, -1, 0},
  {0x10, 222, 73, 0, 0, {378, 0, 0, 0}, -1, -1, 0},
  {0x10, 23, 150, 0, 0, {376, 0, 0, 0}, -1, -1, 0},
  {0x10, 222, 150, 0, 0, {378, 0, 0, 0}, -1, -1, 0},
  {0x10, 57, 91, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 91, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 57, 174, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 174, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 91, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 91, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 174, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 174, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 101, 91, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 182, 91, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 101, 174, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 182, 174, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021eda70)},
  {0x10, 22, 181, 18, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021edea8)},
}; }
#pragma section TABLE_021eeed0 end

#pragma define_section TABLE_021ef650 ".wwdata.021ef650" abs32 RW
#pragma section TABLE_021ef650 begin
extern "C" { const LayoutRecord data_ov012_021ef650[] = {
  {0x10, 48, 96, 24, 16, {88, 104, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede88)},
  {0x10, 116, 72, 9, 9, {89, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede80)},
  {0x10, 140, 72, 9, 9, {90, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede78)},
  {0x10, 164, 72, 9, 9, {91, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede70)},
  {0x10, 188, 72, 9, 9, {92, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede68)},
  {0x10, 212, 72, 9, 9, {93, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede60)},
  {0x10, 116, 96, 9, 9, {94, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede58)},
  {0x10, 140, 96, 9, 9, {95, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede50)},
  {0x10, 164, 96, 9, 9, {96, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede48)},
  {0x10, 188, 96, 9, 9, {97, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede40)},
  {0x10, 212, 96, 9, 9, {98, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede38)},
  {0x10, 116, 120, 9, 9, {99, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede30)},
  {0x10, 140, 120, 9, 9, {100, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede28)},
  {0x10, 164, 120, 9, 9, {101, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede20)},
  {0x10, 188, 120, 9, 9, {102, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede18)},
  {0x10, 212, 120, 9, 9, {103, 105, 107, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021ede10)},
  {0x10, 0, 0, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {80, 81, 0, 0}, -1, -1, 0},
  {0x10, 122, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 170, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 194, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 78, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 122, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 170, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 194, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 102, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 122, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 170, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 194, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 126, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 48, 44, 0, 0, {180, 0, 0, 0}, -1, -1, 0},
  {0x10, 120, 44, 0, 0, {181, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021ef650 end

#pragma define_section TABLE_021ee890 ".wwdata.021ee890" abs32 RW
#pragma section TABLE_021ee890 begin
extern "C" { const LayoutRecord data_ov012_021ee890[] = {
  {0x10, 124, 92, 48, 32, {234, 0, 0, 0}, -1, -1, 0},
  {0x10, 124, 92, 0, 0, {83, 0, 0, 0}, -1, -1, 0},
  {0x10, 76, 92, 0, 0, {371, 0, 0, 0}, -1, -1, 0},
  {0x10, 204, 92, 0, 0, {236, 0, 0, 0}, -1, -1, 0},
  {0x10, 195, 92, 6, 6, {111, 0, 0, 0}, -1, 27, 0, static_cast<ControlHandler>(callback_021edde8)},
  {0x10, 212, 92, 6, 6, {109, 113, 0, 0}, -1, 26, 0, static_cast<ControlHandler>(callback_021edde0)},
}; }
#pragma section TABLE_021ee890 end

#pragma define_section TABLE_021ee198 ".wwdata.021ee198" abs32 RW
#pragma section TABLE_021ee198 begin
extern "C" { const LayoutRecord data_ov012_021ee198[] = {
  {0x10, 48, 96, 24, 16, {88, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021eddb8)},
  {0x10, 172, 96, 64, 8, {125, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edbc8)},
  {0x10, 48, 96, 0, 0, {80, 84, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021ee198 end

#pragma define_section TABLE_021ee258 ".wwdata.021ee258" abs32 RW
#pragma section TABLE_021ee258 begin
extern "C" { const LayoutRecord data_ov012_021ee258[] = {
  {0x10, 92, 96, 66, 8, {126, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edda0)},
  {0x10, 200, 96, 26, 8, {192, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021edd98)},
  {0x10, 88, 96, 0, 0, {85, 86, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021ee258 end

#pragma define_section TABLE_021ee710 ".wwdata.021ee710" abs32 RW
#pragma section TABLE_021ee710 begin
extern "C" { const LayoutRecord data_ov012_021ee710[] = {
  {0x10, 72, 119, 32, 32, {195, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021edd88)},
  {0x10, 184, 119, 32, 32, {196, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021edd80)},
  {0x10, 208, 119, 32, 32, {197, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021edd78)},
  {0x10, 72, 119, 32, 32, {87, 0, 0, 0}, -1, -1, 0},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 8, 0, static_cast<ControlHandler>(callback_021edd70)},
  {0x10, 22, 181, 18, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021edd68)},
}; }
#pragma section TABLE_021ee710 end
