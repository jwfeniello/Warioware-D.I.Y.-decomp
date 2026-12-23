/* The layout tables of overlay 9 whose handlers its static initializer
 * (__sinit_ov009_021e2498) fills in: each record places one sprite and names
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
  void method_021e035c();
  void method_021e049c();
  void method_021e0578();
  void method_021e05e0();
  void method_021e063c();
  void method_021e0724();
  void method_021e0798();
  void method_021e07f4();
  void method_021e0948();
  void method_021e0a54();
  void method_021e0a90();
  void method_021e0b80();
  void method_021e0c60();
  void method_021e0cdc();
  void method_021e0d44();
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
static const SceneHandler callback_021e2880 = &Scene::method_021e0a90;
static const SceneHandler callback_021e2888 = &Scene::method_021e07f4;
static const SceneHandler callback_021e29e0 = &Scene::method_021e0a90;
static const SceneHandler callback_021e29d8 = &Scene::method_021e0a90;
static const SceneHandler callback_021e29d0 = &Scene::method_021e0a90;
static const SceneHandler callback_021e29c8 = &Scene::method_021e0a90;
static const SceneHandler callback_021e29c0 = &Scene::method_021e0a90;
static const SceneHandler callback_021e29b8 = &Scene::method_021e0a90;
static const SceneHandler callback_021e29b0 = &Scene::method_021e0a90;
static const SceneHandler callback_021e29a8 = &Scene::method_021e0a90;
static const SceneHandler callback_021e29a0 = &Scene::method_021e049c;
static const SceneHandler callback_021e2998 = &Scene::method_021e063c;
static const SceneHandler callback_021e2990 = &Scene::method_021e035c;
static const SceneHandler callback_021e2988 = &Scene::method_021e035c;
static const SceneHandler callback_021e2980 = &Scene::method_021e035c;
static const SceneHandler callback_021e2978 = &Scene::method_021e035c;
static const SceneHandler callback_021e2970 = &Scene::method_021e035c;
static const SceneHandler callback_021e2968 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2960 = &Scene::method_021e05e0;
static const SceneHandler callback_021e2958 = &Scene::method_021e0578;
static const SceneHandler callback_021e2950 = &Scene::method_021e0798;
static const SceneHandler callback_021e2948 = &Scene::method_021e0798;
static const SceneHandler callback_021e2940 = &Scene::method_021e0724;
static const SceneHandler callback_021e2938 = &Scene::method_021e0a54;
static const SceneHandler callback_021e2930 = &Scene::method_021e0a54;
static const SceneHandler callback_021e2928 = &Scene::method_021e0c60;
static const SceneHandler callback_021e2920 = &Scene::method_021e0b80;
static const SceneHandler callback_021e2918 = &Scene::method_021e0d44;
static const SceneHandler callback_021e2910 = &Scene::method_021e0cdc;
static const SceneHandler callback_021e2908 = &Scene::method_021e035c;
static const SceneHandler callback_021e2900 = &Scene::method_021e035c;
static const SceneHandler callback_021e28f8 = &Scene::method_021e035c;
static const SceneHandler callback_021e28f0 = &Scene::method_021e035c;
static const SceneHandler callback_021e28e8 = &Scene::method_021e035c;
static const SceneHandler callback_021e28e0 = &Scene::method_021e035c;
static const SceneHandler callback_021e28d8 = &Scene::method_021e035c;
static const SceneHandler callback_021e28d0 = &Scene::method_021e035c;
static const SceneHandler callback_021e28c8 = &Scene::method_021e035c;
static const SceneHandler callback_021e28c0 = &Scene::method_021e035c;
static const SceneHandler callback_021e28b8 = &Scene::method_021e035c;
static const SceneHandler callback_021e28b0 = &Scene::method_021e035c;
static const SceneHandler callback_021e28a8 = &Scene::method_021e035c;
static const SceneHandler callback_021e28a0 = &Scene::method_021e035c;
static const SceneHandler callback_021e2898 = &Scene::method_021e035c;
static const SceneHandler callback_021e2890 = &Scene::method_021e0948;
#pragma force_active reset

#pragma define_section TABLE_021e2a2c ".wwdata.021e2a2c" abs32 RW
#pragma section TABLE_021e2a2c begin
extern "C" { const LayoutRecord data_ov009_021e2a2c[] = {
  {0x10, 32, 177, 32, 16, {238, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_021e2910)},
}; }
#pragma section TABLE_021e2a2c end

#pragma define_section TABLE_021e306c ".wwdata.021e306c" abs32 RW
#pragma section TABLE_021e306c begin
extern "C" { const LayoutRecord data_ov009_021e306c[] = {
  {0x10, 138, 24, 0, 0, {161, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 43, 0, 0, {162, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 62, 0, 0, {163, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 81, 0, 0, {164, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 100, 0, 0, {165, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 119, 0, 0, {166, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 138, 0, 0, {167, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 157, 0, 0, {168, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 176, 0, 0, {169, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 195, 0, 0, {170, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 214, 0, 0, {171, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 233, 0, 0, {172, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 252, 0, 0, {173, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 271, 0, 0, {174, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 290, 0, 0, {175, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 309, 0, 0, {176, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 328, 0, 0, {177, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 347, 0, 0, {178, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 366, 0, 0, {179, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 385, 0, 0, {180, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 24, 0, 0, {33, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 43, 0, 0, {34, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 62, 0, 0, {35, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 81, 0, 0, {36, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 100, 0, 0, {37, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 119, 0, 0, {38, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 138, 0, 0, {39, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 157, 0, 0, {40, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 176, 0, 0, {41, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 195, 0, 0, {42, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 214, 0, 0, {43, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 233, 0, 0, {44, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 252, 0, 0, {45, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 271, 0, 0, {46, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 290, 0, 0, {47, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 309, 0, 0, {48, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 328, 0, 0, {49, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 347, 0, 0, {50, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 366, 0, 0, {51, 0, 0, 0}, -1, -1, 0},
  {0x10, 34, 385, 0, 0, {52, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 24, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 43, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 62, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 81, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 100, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 119, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 138, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 157, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 176, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 195, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 214, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 233, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 252, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 271, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 290, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 309, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 328, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 347, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 366, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 50, 385, 0, 0, {240, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 24, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 43, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 62, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 81, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 100, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 119, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 138, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 157, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 176, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 195, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 214, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 233, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 252, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 271, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 290, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 309, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 328, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 347, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 366, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 22, 385, 0, 0, {30, 0, 0, 0}, -1, -1, 0},
  {0x10, 122, 24, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2908)},
  {0x10, 122, 43, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2970)},
  {0x10, 122, 62, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28d8)},
  {0x10, 122, 81, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28b8)},
  {0x10, 122, 100, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2988)},
  {0x10, 122, 119, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2980)},
  {0x10, 122, 138, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2978)},
  {0x10, 122, 157, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28f8)},
  {0x10, 122, 176, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28e8)},
  {0x10, 122, 195, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2990)},
  {0x10, 122, 214, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28d0)},
  {0x10, 122, 233, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28f0)},
  {0x10, 122, 252, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2900)},
  {0x10, 122, 271, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28c8)},
  {0x10, 122, 290, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28c0)},
  {0x10, 122, 309, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2898)},
  {0x10, 122, 328, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28e0)},
  {0x10, 122, 347, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28b0)},
  {0x10, 122, 366, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28a0)},
  {0x10, 122, 385, 100, 10, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28a8)},
}; }
#pragma section TABLE_021e306c end

#pragma define_section TABLE_021e2d6c ".wwdata.021e2d6c" abs32 RW
#pragma section TABLE_021e2d6c begin
extern "C" { const LayoutRecord data_ov009_021e2d6c[] = {
  {0x10, 234, 81, 8, 59, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2888)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2880)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29e0)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29d8)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29d0)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29c8)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29c0)},
  {0x10, 234, 33, 8, 8, {202, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29b8)},
  {0x10, 234, 25, 8, 4, {200, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29b0)},
  {0x10, 234, 41, 8, 4, {204, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29a8)},
  {0x10, 234, 16, 8, 8, {206, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29a0)},
  {0x10, 234, 144, 8, 8, {208, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2998)},
}; }
#pragma section TABLE_021e2d6c end
