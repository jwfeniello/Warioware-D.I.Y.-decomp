/* The layout tables of overlay 18 whose handlers its static initializer
 * (__sinit_ov018_022072ac) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
  void method_021dfce8();
  void method_021e0154();
  void method_021e0170();
  void method_021e01f4();
  void method_021e0314();
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void method_021e0844();
  void method_021e088c();
  void method_021e091c();
  void method_021e0994();
  void method_021e55b0();
  void method_021e5b90();
  void method_021e5c78();
  void method_021e5c90();
  void method_021e5dc4();
  void method_021e5f40();
  void method_021e61a0();
  void method_021e6414();
  void method_021e6524();
  void method_021e6634();
  void method_021e66b0();
  void method_021e68e4();
  void method_021e6b10();
  void method_021e6d54();
  void method_021e6e70();
  void method_021e6f9c();
  void method_021e7058();
  void method_021e7114();
  void method_021e7424();
  void method_021e7520();
  void method_021e757c();
  void method_021e75f0();
  void method_021e79ac();
  void method_021e79e0();
  void method_021e7a0c();
  void method_021e7ab8();
  void method_021e7ba8();
  void method_021e7cd4();
  void method_021e7d60();
  void method_021e7d94();
  void method_021e7ea4();
  void method_021e7f60();
  void method_021e8034();
  void method_021e80b8();
  void method_021e8150();
  void method_021e8228();
  void method_021e82ac();
  void method_021e8370();
  void method_021e8414();
  void method_021e8468();
  void method_021e84bc();
  void method_021e84e4();
  void method_021e8568();
  void method_021e8598();
  void method_021e864c();
  void method_021e871c();
  void method_021e8784();
  void method_021e884c();
  void method_021e8ed0();
  void method_021e9190();
  void method_021e9454();
  void method_021e9c00();
  void method_021e9c04();
  void method_021e9c1c();
  void method_021e9c2c();
  void method_021e9d80();
  void method_021e9e9c();
  void method_021e9fbc();
  void method_021ea1b0();
  void method_021ea238();
  void method_021ea2b0();
  void method_021ea390();
  void method_021ea3cc();
  void method_021ea408();
  void method_021ea418();
  void method_021ecfe4();
  void method_021ed014();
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
static const ControlHandler callback_02208550 = &Control::method_021e01f4;
static const ControlHandler callback_02208540 = &Control::method_021e01f4;
static const ControlHandler callback_02208538 = &Control::method_021e01f4;
static const ControlHandler callback_02208548 = &Control::method_021e01f4;
static const ControlHandler callback_02208528 = &Control::method_021e0154;
static const ControlHandler callback_02208530 = &Control::method_021dfce8;
static const ControlHandler callback_02208520 = &Control::method_021e01f4;
static const ControlHandler callback_02208a80 = &Control::method_021dfce8;
static const ControlHandler callback_02208a78 = &Control::method_021dfce8;
static const ControlHandler callback_02208a70 = &Control::method_021dfce8;
static const ControlHandler callback_02208a68 = &Control::method_021dfce8;
static const ControlHandler callback_02208a60 = &Control::method_021dfce8;
static const ControlHandler callback_02208a58 = &Control::method_021dfce8;
static const ControlHandler callback_02208a50 = &Control::method_021e01f4;
static const ControlHandler callback_02208a48 = &Control::method_021e01f4;
static const ControlHandler callback_02208a40 = &Control::method_021e01f4;
static const ControlHandler callback_02208a38 = &Control::method_021e01f4;
static const ControlHandler callback_02208a30 = &Control::method_021e01f4;
static const ControlHandler callback_02208a28 = &Control::method_021e01f4;
static const ControlHandler callback_02208a20 = &Control::method_021e01f4;
static const ControlHandler callback_02208a18 = &Control::method_021e01f4;
static const ControlHandler callback_02208a10 = &Control::method_021e01f4;
static const ControlHandler callback_02208a08 = &Control::method_021e01f4;
static const ControlHandler callback_02208a00 = &Control::method_021e01f4;
static const ControlHandler callback_022089f8 = &Control::method_021e01f4;
static const ControlHandler callback_022089f0 = &Control::method_021e01f4;
static const ControlHandler callback_022089e8 = &Control::method_021e01f4;
static const ControlHandler callback_022089e0 = &Control::method_021e01f4;
static const ControlHandler callback_022089d8 = &Control::method_021e01f4;
static const ControlHandler callback_022089d0 = &Control::method_021e01f4;
static const ControlHandler callback_022089c8 = &Control::method_021e01f4;
static const ControlHandler callback_022089c0 = &Control::method_021e01f4;
static const ControlHandler callback_022089b8 = &Control::method_021e01f4;
static const ControlHandler callback_022089b0 = &Control::method_021e01f4;
static const ControlHandler callback_022089a8 = &Control::method_021e01f4;
static const ControlHandler callback_022089a0 = &Control::method_021e01f4;
static const ControlHandler callback_02208998 = &Control::method_021e01f4;
static const ControlHandler callback_02208990 = &Control::method_021e01f4;
static const ControlHandler callback_02208988 = &Control::method_021e01f4;
static const ControlHandler callback_02208980 = &Control::method_021e01f4;
static const ControlHandler callback_02208978 = &Control::method_021e01f4;
static const ControlHandler callback_02208970 = &Control::method_021e0314;
static const ControlHandler callback_02208968 = &Control::method_021e0154;
static const SceneHandler callback_02208960 = &Scene::method_021e9c1c;
static const SceneHandler callback_02208958 = &Scene::method_021ea408;
static const SceneHandler callback_02208950 = &Scene::method_021e9c2c;
static const SceneHandler callback_02208948 = &Scene::method_021e5c78;
static const SceneHandler callback_02208940 = &Scene::method_021e5c90;
static const SceneHandler callback_02208938 = &Scene::method_021e0844;
static const SceneHandler callback_02208930 = &Scene::method_021e66b0;
static const SceneHandler callback_02208928 = &Scene::method_021e68e4;
static const SceneHandler callback_02208920 = &Scene::method_021e6b10;
static const SceneHandler callback_02208918 = &Scene::method_021e6d54;
static const SceneHandler callback_02208910 = &Scene::method_021e6e70;
static const SceneHandler callback_02208908 = &Scene::method_021e6f9c;
static const SceneHandler callback_02208900 = &Scene::method_021e7114;
static const SceneHandler callback_022088f8 = &Scene::method_021e7424;
static const SceneHandler callback_022088f0 = &Scene::method_021e7520;
static const SceneHandler callback_022088e8 = &Scene::method_021e757c;
static const ControlHandler callback_022088e0 = &Control::method_021e0314;
static const SceneHandler callback_022088d8 = &Scene::method_021e61a0;
static const SceneHandler callback_022088d0 = &Scene::method_021e6634;
static const SceneHandler callback_022088c8 = &Scene::method_021e8370;
static const SceneHandler callback_022088c0 = &Scene::method_021e61a0;
static const SceneHandler callback_022088b8 = &Scene::method_021ea1b0;
static const SceneHandler callback_022088b0 = &Scene::method_021e79ac;
static const SceneHandler callback_022088a8 = &Scene::method_021e79e0;
static const SceneHandler callback_022088a0 = &Scene::method_021e75f0;
static const SceneHandler callback_02208898 = &Scene::method_021e75f0;
static const SceneHandler callback_02208890 = &Scene::method_021e8414;
static const SceneHandler callback_02208888 = &Scene::method_021e61a0;
static const ControlHandler callback_02208880 = &Control::method_021e0170;
static const SceneHandler callback_02208878 = &Scene::method_021e7058;
static const SceneHandler callback_02208870 = &Scene::method_021e6414;
static const ControlHandler callback_02208868 = &Control::method_021e0170;
static const ControlHandler callback_02208860 = &Control::method_021dfce8;
static const ControlHandler callback_02208858 = &Control::method_021e0170;
static const SceneHandler callback_02208850 = &Scene::method_021e6414;
static const SceneHandler callback_02208848 = &Scene::method_021e80b8;
static const SceneHandler callback_02208840 = &Scene::method_021e80b8;
static const SceneHandler callback_02208838 = &Scene::method_021e80b8;
static const SceneHandler callback_02208830 = &Scene::method_021e80b8;
static const SceneHandler callback_02208828 = &Scene::method_021e80b8;
static const SceneHandler callback_02208820 = &Scene::method_021e7cd4;
static const SceneHandler callback_02208818 = &Scene::method_021e82ac;
static const SceneHandler callback_02208810 = &Scene::method_021e82ac;
static const SceneHandler callback_02208808 = &Scene::method_021e82ac;
static const SceneHandler callback_02208800 = &Scene::method_021e82ac;
static const SceneHandler callback_022087f8 = &Scene::method_021e82ac;
static const SceneHandler callback_022087f0 = &Scene::method_021e8034;
static const SceneHandler callback_022087e8 = &Scene::method_021e8150;
static const ControlHandler callback_022087e0 = &Control::method_021e01f4;
static const SceneHandler callback_022087d8 = &Scene::method_021e8228;
static const SceneHandler callback_022087d0 = &Scene::method_021e0994;
static const SceneHandler callback_022087c8 = &Scene::method_021e84e4;
static const SceneHandler callback_022087c0 = &Scene::method_021e088c;
static const SceneHandler callback_022087b8 = &Scene::method_021e088c;
static const SceneHandler callback_022087b0 = &Scene::method_021e091c;
static const ControlHandler callback_022087a8 = &Control::method_021dfce8;
static const SceneHandler callback_022087a0 = &Scene::method_021e7ba8;
static const SceneHandler callback_02208798 = &Scene::method_021ea238;
static const SceneHandler callback_02208790 = &Scene::method_021e8414;
static const SceneHandler callback_02208788 = &Scene::method_021e55b0;
static const SceneHandler callback_02208780 = &Scene::method_021e5b90;
static const SceneHandler callback_02208778 = &Scene::method_021e7a0c;
static const SceneHandler callback_02208770 = &Scene::method_021e7a0c;
static const SceneHandler callback_02208768 = &Scene::method_021e884c;
static const SceneHandler callback_02208760 = &Scene::method_021e884c;
static const SceneHandler callback_02208758 = &Scene::method_021e8ed0;
static const SceneHandler callback_02208750 = &Scene::method_021e9190;
static const SceneHandler callback_02208748 = &Scene::method_021e9454;
static const SceneHandler callback_02208740 = &Scene::method_021e9c00;
static const SceneHandler callback_02208738 = &Scene::method_021e9c04;
static const SceneHandler callback_02208730 = &Scene::method_021e9c04;
static const SceneHandler callback_02208728 = &Scene::method_021ea418;
static const SceneHandler callback_02208720 = &Scene::method_021e5dc4;
static const SceneHandler callback_02208718 = &Scene::method_021ea3cc;
static const SceneHandler callback_02208710 = &Scene::method_021e8468;
static const SceneHandler callback_02208708 = &Scene::method_021e84bc;
static const SceneHandler callback_02208700 = &Scene::method_021e5f40;
static const SceneHandler callback_022086f8 = &Scene::method_021e871c;
static const SceneHandler callback_022086f0 = &Scene::method_021e864c;
static const SceneHandler callback_022086e8 = &Scene::method_021e8784;
static const SceneHandler callback_022086e0 = &Scene::method_021ecfe4;
static const SceneHandler callback_022086d8 = &Scene::method_021ed014;
static const SceneHandler callback_022086d0 = &Scene::method_021e8370;
static const ControlHandler callback_022086c8 = &Control::method_021e0170;
static const ControlHandler callback_022086c0 = &Control::method_021dfce8;
static const ControlHandler callback_022086b8 = &Control::method_021e01f4;
static const ControlHandler callback_022086b0 = &Control::method_021e01f4;
static const ControlHandler callback_022086a8 = &Control::method_021dfce8;
static const SceneHandler callback_022086a0 = &Scene::method_021e7d94;
static const SceneHandler callback_02208698 = &Scene::method_021e7ea4;
static const ControlHandler callback_02208690 = &Control::method_021e0170;
static const SceneHandler callback_02208688 = &Scene::method_021e7d60;
static const SceneHandler callback_02208680 = &Scene::method_021e7f60;
static const ControlHandler callback_02208678 = &Control::method_021e01f4;
static const SceneHandler callback_02208670 = &Scene::method_021e6524;
static const ControlHandler callback_02208668 = &Control::method_021e01f4;
static const ControlHandler callback_02208660 = &Control::method_021dfce8;
static const SceneHandler callback_02208658 = &Scene::method_021e8568;
static const SceneHandler callback_02208650 = &Scene::method_021e091c;
static const SceneHandler callback_02208648 = &Scene::method_021e9d80;
static const SceneHandler callback_02208640 = &Scene::method_021e6f9c;
static const SceneHandler callback_02208638 = &Scene::method_021e9e9c;
static const SceneHandler callback_02208630 = &Scene::method_021ea390;
static const SceneHandler callback_02208628 = &Scene::method_021ea2b0;
static const SceneHandler callback_02208620 = &Scene::method_021ea2b0;
static const SceneHandler callback_02208618 = &Scene::method_021e7ab8;
static const ControlHandler callback_02208610 = &Control::method_021dfce8;
static const SceneHandler callback_02208608 = &Scene::method_021e9fbc;
static const SceneHandler callback_02208600 = &Scene::method_021e6f9c;
static const SceneHandler callback_022085f8 = &Scene::method_021e8598;
static const ControlHandler callback_022085f0 = &Control::method_021e01f4;
static const ControlHandler callback_022085e8 = &Control::method_021e01f4;
static const ControlHandler callback_022085e0 = &Control::method_021e0170;
static const ControlHandler callback_022085d8 = &Control::method_021dfce8;
static const ControlHandler callback_022085d0 = &Control::method_021e01f4;
static const ControlHandler callback_022085c8 = &Control::method_021dfce8;
static const ControlHandler callback_022085c0 = &Control::method_021e01f4;
static const ControlHandler callback_022085b8 = &Control::method_021e01f4;
static const ControlHandler callback_022085b0 = &Control::method_021e01f4;
static const ControlHandler callback_022085a8 = &Control::method_021e01f4;
static const SceneHandler callback_022085a0 = &Scene::method_021e7058;
static const ControlHandler callback_02208598 = &Control::method_021dfce8;
static const ControlHandler callback_02208590 = &Control::method_021e01f4;
static const ControlHandler callback_02208588 = &Control::method_021e01f4;
static const SceneHandler callback_02208580 = &Scene::method_021ea390;
static const ControlHandler callback_02208578 = &Control::method_021e01f4;
static const ControlHandler callback_02208570 = &Control::method_021e01f4;
static const ControlHandler callback_02208568 = &Control::method_021e01f4;
static const ControlHandler callback_02208560 = &Control::method_021e01f4;
static const ControlHandler callback_02208558 = &Control::method_021e01f4;
#pragma force_active reset

#pragma define_section TABLE_022097d8 ".wwdata.022097d8" abs32 RW
#pragma section TABLE_022097d8 begin
extern "C" { const LayoutRecord data_ov018_022097d8[] = {
  {0x10, 41, 120, 8, 8, {150, 0, 0, 0}, -1, -1, 0},
  {0x10, 176, 36, 8, 8, {71, 0, 0, 0}, 1245259, -1, 0, callback_022086c8},
  {0x10, 160, 36, 8, 8, {70, 0, 0, 0}, 1245258, -1, 0, callback_02208858},
  {0x10, 144, 36, 8, 8, {69, 0, 0, 0}, 1245257, -1, 0, callback_02208690},
  {0x10, 128, 36, 8, 8, {68, 0, 0, 0}, 1245256, -1, 0, callback_02208880},
  {0x10, 112, 36, 8, 8, {67, 0, 0, 0}, 1245255, -1, 0, callback_02208868},
  {0x10, 96, 36, 8, 8, {66, 0, 0, 0}, 1245254, -1, 0, callback_022085e0},
  {0x10, 0, 17, 0, 0, {116, 0, 0, 0}, -1, -1, 0},
  {0x10, 80, 41, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 80, 52, 0, 0, {72, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 63, 8, 8, {73, 0, 0, 0}, 1245192, -1, 0, callback_022086c0},
  {0x10, 120, 63, 8, 8, {74, 0, 0, 0}, 1245192, -1, 0, callback_02208598},
  {0x10, 152, 63, 8, 8, {75, 0, 0, 0}, 1245192, -1, 0, callback_02208860},
  {0x10, 184, 63, 8, 8, {76, 0, 0, 0}, 1245192, -1, 0, callback_022085d8},
  {0x10, 88, 81, 8, 8, {77, 0, 0, 0}, 1245192, -1, 0, callback_022086a8},
  {0x10, 120, 81, 8, 8, {78, 0, 0, 0}, 1245192, -1, 0, callback_02208610},
  {0x10, 152, 81, 8, 8, {79, 0, 0, 0}, 1245192, -1, 0, callback_022085c8},
  {0x10, 184, 81, 8, 8, {80, 0, 0, 0}, 1245192, -1, 0, callback_02208660},
  {0x10, 41, 120, 8, 8, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 64, 72, 8, 8, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 64, 72, 0, 0, {99, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 120, 0, 0, {101, 0, 0, 0}, -1, -1, 0},
  {0x10, 212, 120, 0, 0, {103, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, callback_022087e0, 0, 0, callback_022085b8},
  {0x10, 104, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, callback_022086b8, 0, 0, callback_022085e8},
  {0x10, 120, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, callback_02208678, 0, 0, callback_02208570},
  {0x10, 136, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, callback_02208568, 0, 0, callback_022085b0},
  {0x10, 152, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, callback_02208668, 0, 0, callback_022086b0},
  {0x10, 168, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, callback_022085c0, 0, 0, callback_022085d0},
  {0x10, 184, 124, 8, 12, {109, 0, 0, 0}, -1, -1, 0, callback_022085a8, 0, 0, callback_02208590},
  {0x10, 96, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, callback_02208550, 0, 0, callback_02208588},
  {0x10, 112, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, callback_02208558, 0, 0, callback_02208538},
  {0x10, 144, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, callback_022085f0, 0, 0, callback_02208578},
  {0x10, 160, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, callback_02208520, 0, 0, callback_02208560},
  {0x10, 176, 120, 4, 8, {111, 0, 0, 0}, -1, -1, 0, callback_02208548, 0, 0, callback_02208540},
  {0x10, 0, 0, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
  {0x10, 226, 142, 8, 12, {113, 115, 0, 0}, 1245252, 7, 0, callback_022088e0},
  {0x10, 213, 148, 0, 0, {114, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {118, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 120, 8, 8, {-1, 0, 0, 0}, -1, -1, 0, callback_02208528},
}; }
#pragma section TABLE_022097d8 end

#pragma define_section TABLE_0220a1d8 ".wwdata.0220a1d8" abs32 RW
#pragma section TABLE_0220a1d8 begin
extern "C" { const LayoutRecord data_ov018_0220a1d8[] = {
  {0x10, 41, 104, 8, 8, {150, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 47, 8, 8, {73, 0, 0, 0}, 1245192, -1, 0, callback_02208530},
  {0x10, 120, 47, 8, 8, {74, 0, 0, 0}, 1245192, -1, 0, callback_02208a58},
  {0x10, 152, 47, 8, 8, {75, 0, 0, 0}, 1245192, -1, 0, callback_02208a80},
  {0x10, 184, 47, 8, 8, {76, 0, 0, 0}, 1245192, -1, 0, callback_02208a78},
  {0x10, 88, 65, 8, 8, {77, 0, 0, 0}, 1245192, -1, 0, callback_02208a70},
  {0x10, 120, 65, 8, 8, {78, 0, 0, 0}, 1245192, -1, 0, callback_02208a68},
  {0x10, 152, 65, 8, 8, {79, 0, 0, 0}, 1245192, -1, 0, callback_02208a60},
  {0x10, 184, 65, 8, 8, {80, 0, 0, 0}, 1245192, -1, 0, callback_022087a8},
  {0x10, 41, 104, 8, 8, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 64, 56, 8, 8, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 64, 56, 0, 0, {105, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 104, 0, 0, {107, 0, 0, 0}, -1, -1, 0},
  {0x10, 212, 104, 0, 0, {103, 0, 0, 0}, -1, -1, 0},
  {0x10, 81, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_02208a50, 0, 0, callback_02208a48},
  {0x10, 99, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_02208a40, 0, 0, callback_02208a38},
  {0x10, 117, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_02208a30, 0, 0, callback_02208a28},
  {0x10, 135, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_02208a20, 0, 0, callback_02208a18},
  {0x10, 153, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_02208a10, 0, 0, callback_02208a08},
  {0x10, 171, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_02208a00, 0, 0, callback_022089f8},
  {0x10, 189, 120, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_022089f0, 0, 0, callback_022089e8},
  {0x10, 81, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_022089e0, 0, 0, callback_022089d8},
  {0x10, 99, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_022089d0, 0, 0, callback_022089c8},
  {0x10, 117, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_022089c0, 0, 0, callback_022089b8},
  {0x10, 135, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_022089b0, 0, 0, callback_022089a8},
  {0x10, 153, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_022089a0, 0, 0, callback_02208998},
  {0x10, 171, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_02208990, 0, 0, callback_02208988},
  {0x10, 189, 102, 8, 8, {97, 0, 0, 0}, -1, -1, 0, callback_02208980, 0, 0, callback_02208978},
  {0x10, 82, 120, 8, 8, {83, 0, 0, 0}, -1, -1, 0},
  {0x10, 100, 120, 8, 8, {84, 0, 0, 0}, -1, -1, 0},
  {0x10, 118, 120, 8, 8, {85, 0, 0, 0}, -1, -1, 0},
  {0x10, 136, 120, 8, 8, {86, 0, 0, 0}, -1, -1, 0},
  {0x10, 154, 120, 8, 8, {87, 0, 0, 0}, -1, -1, 0},
  {0x10, 172, 120, 8, 8, {88, 0, 0, 0}, -1, -1, 0},
  {0x10, 190, 120, 8, 8, {89, 0, 0, 0}, -1, -1, 0},
  {0x10, 82, 102, 8, 8, {90, 0, 0, 0}, -1, -1, 0},
  {0x10, 100, 102, 8, 8, {91, 0, 0, 0}, -1, -1, 0},
  {0x10, 118, 102, 8, 8, {92, 0, 0, 0}, -1, -1, 0},
  {0x10, 136, 102, 8, 8, {93, 0, 0, 0}, -1, -1, 0},
  {0x10, 154, 102, 8, 8, {94, 0, 0, 0}, -1, -1, 0},
  {0x10, 172, 102, 8, 8, {95, 0, 0, 0}, -1, -1, 0},
  {0x10, 190, 102, 0, 0, {96, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
  {0x10, 226, 142, 8, 12, {113, 115, 0, 0}, 1245252, 7, 0, callback_02208970},
  {0x10, 213, 148, 0, 0, {114, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 0, 0, 0, {118, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 104, 8, 8, {-1, 0, 0, 0}, -1, -1, 0, callback_02208968},
}; }
#pragma section TABLE_0220a1d8 end

#pragma define_section TABLE_02209498 ".wwdata.02209498" abs32 RW
#pragma section TABLE_02209498 begin
extern "C" { const LayoutRecord data_ov018_02209498[] = {
  {0x10, 16, 177, 10, 10, {63, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02208948)},
  {0x10, 16, 177, 10, 10, {183, 63, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02208940)},
  {0x10, 16, 177, 10, 10, {181, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02208720)},
  {0x10, 237, 41, 10, 10, {218, 0, 0, 0}, 1245192, 5, 0, static_cast<ControlHandler>(callback_02208930)},
  {0x10, 237, 64, 10, 10, {198, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02208928)},
  {0x10, 237, 87, 10, 10, {208, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02208920)},
  {0x10, 237, 177, 14, 14, {345, 0, 0, 0}, 1245295, 5, 0, static_cast<ControlHandler>(callback_02208918)},
  {0x10, 232, 177, 19, 10, {347, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02208910)},
  {0x10, 234, 116, 10, 10, {168, 166, 0, 0}, 1245274, 81, 0, static_cast<ControlHandler>(callback_02208908)},
  {0x10, 237, 150, 10, 10, {174, 0, 0, 0}, 1245301, 5, 0, static_cast<ControlHandler>(callback_02208900)},
  {0x10, 234, 177, 10, 10, {192, 0, 0, 0}, 1245286, 87, 0, static_cast<ControlHandler>(callback_022088f8)},
  {0x10, 234, 177, 18, 10, {194, 0, 0, 0}, 1245285, -1, 0, static_cast<ControlHandler>(callback_022088f0)},
  {0x10, 196, 177, 18, 10, {196, 0, 0, 0}, 1245283, -1, 0, static_cast<ControlHandler>(callback_022088e8)},
}; }
#pragma section TABLE_02209498 end

#pragma define_section TABLE_02208e58 ".wwdata.02208e58" abs32 RW
#pragma section TABLE_02208e58 begin
extern "C" { const LayoutRecord data_ov018_02208e58[] = {
  {0x10, 48, 177, 10, 10, {223, 0, 0, 0}, 1245292, 27, 0, static_cast<ControlHandler>(callback_02208700)},
  {0x10, 66, 177, 10, 10, {221, 225, 221, 0}, 1245276, 26, 0, static_cast<ControlHandler>(callback_022088d8)},
  {0x10, 87, 177, 10, 10, {260, 262, 0, 0}, 1245289, 74, 0, static_cast<ControlHandler>(callback_022088d0)},
  {0x10, 69, 177, 0, 0, {313, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02208e58 end

#pragma define_section TABLE_02208ac4 ".wwdata.02208ac4" abs32 RW
#pragma section TABLE_02208ac4 begin
extern "C" { const LayoutRecord data_ov018_02208ac4[] = {
  {0x10, 66, 177, 10, 10, {227, 230, 229, 0}, 1245279, 26, 0, static_cast<ControlHandler>(callback_022088c0)},
}; }
#pragma section TABLE_02208ac4 end

#pragma define_section TABLE_02208f58 ".wwdata.02208f58" abs32 RW
#pragma section TABLE_02208f58 begin
extern "C" { const LayoutRecord data_ov018_02208f58[] = {
  {0x10, 237, -12, 12, 32, {267, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_022088b0), static_cast<ControlHandler>(callback_022088a8)},
  {0x10, 237, 27, 14, 4, {270, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022088a0)},
  {0x10, 237, -12, 0, 0, {272, 0, 0, 0}, -1, -1, 0},
  {0x10, 237, 16, 10, 10, {264, 0, 0, 0}, -1, 83, 0, static_cast<ControlHandler>(callback_02208898)},
  {0x10, 237, 16, 0, 0, {276, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02208f58 end

#pragma define_section TABLE_02209098 ".wwdata.02209098" abs32 RW
#pragma section TABLE_02209098 begin
extern "C" { const LayoutRecord data_ov018_02209098[] = {
  {0x10, 128, 81, 0, 0, {130, 0, 0, 0}, -1, -1, 0},
  {0x10, 145, 78, 0, 0, {135, 0, 0, 0}, -1, -1, 0},
  {0x10, 80, 108, 8, 8, {145, 0, 0, 0}, 1245262, 97, 0, static_cast<ControlHandler>(callback_02208848)},
  {0x10, 104, 108, 8, 8, {146, 0, 0, 0}, 1245263, 97, 0, static_cast<ControlHandler>(callback_02208840)},
  {0x10, 128, 108, 8, 8, {147, 0, 0, 0}, 1245264, 97, 0, static_cast<ControlHandler>(callback_02208838)},
  {0x10, 152, 108, 8, 8, {148, 0, 0, 0}, 1245265, 97, 0, static_cast<ControlHandler>(callback_02208830)},
  {0x10, 176, 108, 8, 8, {149, 0, 0, 0}, 1245266, 97, 0, static_cast<ControlHandler>(callback_02208828)},
  {0x10, 152, 108, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02209098 end

#pragma define_section TABLE_02209298 ".wwdata.02209298" abs32 RW
#pragma section TABLE_02209298 begin
extern "C" { const LayoutRecord data_ov018_02209298[] = {
  {0x10, 128, 84, 0, 0, {139, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 85, 0, 0, {129, 0, 0, 0}, -1, -1, 0},
  {0x10, 80, 108, 8, 8, {140, 0, 0, 0}, 1245185, 97, 0, static_cast<ControlHandler>(callback_02208818)},
  {0x10, 104, 108, 8, 8, {141, 0, 0, 0}, 1245186, 97, 0, static_cast<ControlHandler>(callback_02208810)},
  {0x10, 128, 108, 8, 8, {142, 0, 0, 0}, 1245187, 97, 0, static_cast<ControlHandler>(callback_02208808)},
  {0x10, 152, 108, 8, 8, {143, 0, 0, 0}, 1245188, 97, 0, static_cast<ControlHandler>(callback_02208800)},
  {0x10, 176, 108, 8, 8, {144, 0, 0, 0}, 1245189, 97, 0, static_cast<ControlHandler>(callback_022087f8)},
  {0x10, 152, 108, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02209298 end
