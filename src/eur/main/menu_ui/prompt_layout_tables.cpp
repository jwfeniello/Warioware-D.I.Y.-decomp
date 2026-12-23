/* The layout tables of main whose handlers its static initializer
 * (__sinit_020b7de8) fills in: each record places one sprite and names
 * what runs when it is pressed. Rebuilt from the game's data by
 * scripts/layout_tables.py, which describes how the compiler treats them.
 *
 * The handlers are members of the scene; the sprites call them on the
 * scene's control, 0x38 bytes into it. The compiler converts them at
 * start-up, and that code is the function this file has to match. */
struct Control {
  int state;
  void method_0200fae8();
  void method_0200fb3c();
};
struct SceneBase { char reserved[0x38]; };
struct Scene : SceneBase, Control {
  int state;
  void method_0200fc80();
  void method_0200fcb4();
  void method_0200fce8();
  void method_02036968();
  void method_02036a74();
  void method_02036b80();
  void method_02036bdc();
  void method_02036c38();
  void method_02036c94();
  void method_02036da8();
  void method_02036f0c();
  void method_02036fd8();
  void method_020370a4();
  void method_02037208();
  void method_0203739c();
  void method_02037478();
  void method_02037544();
  void method_02037620();
  void method_020376ec();
  void method_020377c8();
  void method_02037894();
  void method_020379c4();
  void method_02037a90();
  void method_02037bc0();
  void method_02037cb0();
  void method_02037d7c();
  void method_02037f1c();
  void method_02037f64();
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
static const SceneHandler callback_020c2198 = &Scene::method_02037f64;
static const SceneHandler callback_020c21a0 = &Scene::method_02036c38;
static const ControlHandler callback_020c2188 = &Control::method_0200fae8;
static const ControlHandler callback_020c21a8 = &Control::method_0200fae8;
static const ControlHandler callback_020c21b0 = &Control::method_0200fb3c;
static const ControlHandler callback_020c2190 = &Control::method_0200fae8;
static const SceneHandler callback_020c2328 = &Scene::method_02036c94;
static const SceneHandler callback_020c2320 = &Scene::method_02037f64;
static const ControlHandler callback_020c2318 = &Control::method_0200fae8;
static const ControlHandler callback_020c2310 = &Control::method_0200fb3c;
static const ControlHandler callback_020c2308 = &Control::method_0200fae8;
static const SceneHandler callback_020c2300 = &Scene::method_02036c94;
static const ControlHandler callback_020c22f8 = &Control::method_0200fb3c;
static const ControlHandler callback_020c22f0 = &Control::method_0200fae8;
static const SceneHandler callback_020c22e8 = &Scene::method_02036f0c;
static const SceneHandler callback_020c22e0 = &Scene::method_02036fd8;
static const SceneHandler callback_020c22d8 = &Scene::method_0203739c;
static const SceneHandler callback_020c22d0 = &Scene::method_02037544;
static const SceneHandler callback_020c22c8 = &Scene::method_020376ec;
static const SceneHandler callback_020c22c0 = &Scene::method_020379c4;
static const SceneHandler callback_020c22b8 = &Scene::method_02037478;
static const SceneHandler callback_020c22b0 = &Scene::method_020377c8;
static const SceneHandler callback_020c22a8 = &Scene::method_02037f1c;
static const SceneHandler callback_020c22a0 = &Scene::method_02037620;
static const SceneHandler callback_020c2298 = &Scene::method_02036da8;
static const SceneHandler callback_020c2290 = &Scene::method_02036968;
static const SceneHandler callback_020c2288 = &Scene::method_02037208;
static const SceneHandler callback_020c2280 = &Scene::method_02037894;
static const ControlHandler callback_020c2278 = &Control::method_0200fae8;
static const SceneHandler callback_020c2270 = &Scene::method_02037bc0;
static const ControlHandler callback_020c2268 = &Control::method_0200fb3c;
static const ControlHandler callback_020c2260 = &Control::method_0200fae8;
static const SceneHandler callback_020c2258 = &Scene::method_02037a90;
static const SceneHandler callback_020c2250 = &Scene::method_020370a4;
static const SceneHandler callback_020c2248 = &Scene::method_0200fce8;
static const SceneHandler callback_020c2240 = &Scene::method_02037d7c;
static const SceneHandler callback_020c2238 = &Scene::method_02037f64;
static const SceneHandler callback_020c2230 = &Scene::method_0200fc80;
static const SceneHandler callback_020c2228 = &Scene::method_02036b80;
static const ControlHandler callback_020c2220 = &Control::method_0200fb3c;
static const ControlHandler callback_020c2218 = &Control::method_0200fae8;
static const ControlHandler callback_020c2210 = &Control::method_0200fae8;
static const ControlHandler callback_020c2208 = &Control::method_0200fae8;
static const SceneHandler callback_020c2200 = &Scene::method_02036a74;
static const ControlHandler callback_020c21f8 = &Control::method_0200fae8;
static const SceneHandler callback_020c21f0 = &Scene::method_02037d7c;
static const SceneHandler callback_020c21e8 = &Scene::method_0200fcb4;
static const ControlHandler callback_020c21e0 = &Control::method_0200fb3c;
static const ControlHandler callback_020c21d8 = &Control::method_0200fae8;
static const SceneHandler callback_020c21d0 = &Scene::method_02036bdc;
static const ControlHandler callback_020c21c8 = &Control::method_0200fb3c;
static const SceneHandler callback_020c21c0 = &Scene::method_02037cb0;
static const ControlHandler callback_020c21b8 = &Control::method_0200fae8;
#pragma force_active reset

#pragma define_section TABLE_020c244c ".wwdata.020c244c" abs32 RW
#pragma section TABLE_020c244c begin
extern "C" { const LayoutRecord data_020c244c[] = {
  {0x10, 156, 108, 18, 8, {15, 0, 0, 0}, -1, 5, 0, callback_020c2208, 0, callback_020c2268, callback_020c21b8, static_cast<ControlHandler>(callback_020c2290)},
}; }
#pragma section TABLE_020c244c end

#pragma define_section TABLE_020c248c ".wwdata.020c248c" abs32 RW
#pragma section TABLE_020c248c begin
extern "C" { const LayoutRecord data_020c248c[] = {
  {0x10, 100, 108, 18, 8, {17, 19, 0, 0}, -1, 5, 0, callback_020c2278, 0, callback_020c21b0, callback_020c2210, static_cast<ControlHandler>(callback_020c2200)},
}; }
#pragma section TABLE_020c248c end

#pragma define_section TABLE_020c24cc ".wwdata.020c24cc" abs32 RW
#pragma section TABLE_020c24cc begin
extern "C" { const LayoutRecord data_020c24cc[] = {
  {0x10, 156, 108, 18, 8, {23, 0, 0, 0}, -1, 5, 0, callback_020c21d8, 0, callback_020c21e0, callback_020c21f8, static_cast<ControlHandler>(callback_020c2228)},
}; }
#pragma section TABLE_020c24cc end

#pragma define_section TABLE_020c250c ".wwdata.020c250c" abs32 RW
#pragma section TABLE_020c250c begin
extern "C" { const LayoutRecord data_020c250c[] = {
  {0x10, 100, 108, 18, 8, {25, 0, 0, 0}, -1, 5, 0, callback_020c2218, 0, callback_020c2220, callback_020c21a8, static_cast<ControlHandler>(callback_020c21d0)},
}; }
#pragma section TABLE_020c250c end

#pragma define_section TABLE_020c238c ".wwdata.020c238c" abs32 RW
#pragma section TABLE_020c238c begin
extern "C" { const LayoutRecord data_020c238c[] = {
  {0x10, 128, 108, 18, 8, {27, 0, 0, 0}, -1, 5, 0, callback_020c2190, 0, callback_020c21c8, callback_020c2260, static_cast<ControlHandler>(callback_020c21a0)},
}; }
#pragma section TABLE_020c238c end

#pragma define_section TABLE_020c23cc ".wwdata.020c23cc" abs32 RW
#pragma section TABLE_020c23cc begin
extern "C" { const LayoutRecord data_020c23cc[] = {
  {0x10, 128, 108, 24, 8, {21, 0, 0, 0}, -1, 5, 0, callback_020c22f0, 0, callback_020c22f8, callback_020c2188, static_cast<ControlHandler>(callback_020c2328)},
}; }
#pragma section TABLE_020c23cc end

#pragma define_section TABLE_020c240c ".wwdata.020c240c" abs32 RW
#pragma section TABLE_020c240c begin
extern "C" { const LayoutRecord data_020c240c[] = {
  {0x10, 128, 108, 18, 8, {17, 0, 0, 0}, -1, 5, 0, callback_020c2318, 0, callback_020c2310, callback_020c2308, static_cast<ControlHandler>(callback_020c2300)},
}; }
#pragma section TABLE_020c240c end
