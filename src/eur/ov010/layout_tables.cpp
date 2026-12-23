/* The layout tables of overlay 10 whose handlers its static initializer
 * (__sinit_ov010_021e18a0) fills in: each record places one sprite and names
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
  void method_021e01a0();
  void method_021e0364();
  void method_021e03cc();
  void method_021e0420();
  void method_021e0524();
  void method_021e0628();
  void method_021e073c();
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
static const SceneHandler callback_021e2660 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2668 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a48 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a40 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a38 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a30 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a28 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a20 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a18 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a10 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a08 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2a00 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29f8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29f0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29e8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29e0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29d8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29d0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29c8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29c0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29b8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29b0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29a8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e29a0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2998 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2990 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2988 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2980 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2978 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2970 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2968 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2960 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2958 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2950 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2948 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2940 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2938 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2930 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2928 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2920 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2918 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2910 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2908 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2900 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28f8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28f0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28e8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28e0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28d8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28d0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28c8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28c0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28b8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28b0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28a8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e28a0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2898 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2890 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2888 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2880 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2878 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2870 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2868 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2860 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2858 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2850 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2848 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2840 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2838 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2830 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2828 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2820 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2818 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2810 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2808 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2800 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27f8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27f0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27e8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27e0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27d8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27d0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27c8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27c0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27b8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27b0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27a8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e27a0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2798 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2790 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2788 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2780 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2778 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2770 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2768 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2760 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2758 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2750 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2748 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2740 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2738 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2730 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2728 = &Scene::method_021e0524;
static const SceneHandler callback_021e2720 = &Scene::method_021e0420;
static const SceneHandler callback_021e2718 = &Scene::method_021e0364;
static const SceneHandler callback_021e2710 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2708 = &Scene::method_021e0628;
static const SceneHandler callback_021e2700 = &Scene::method_021e073c;
static const SceneHandler callback_021e26f8 = &Scene::method_021e03cc;
static const SceneHandler callback_021e26f0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26e8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26e0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26d8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26d0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26c8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26c0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26b8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26b0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26a8 = &Scene::method_021e01a0;
static const SceneHandler callback_021e26a0 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2698 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2690 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2688 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2680 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2678 = &Scene::method_021e01a0;
static const SceneHandler callback_021e2670 = &Scene::method_021e01a0;
#pragma force_active reset

#pragma define_section TABLE_021e2ed0 ".wwdata.021e2ed0" abs32 RW
#pragma section TABLE_021e2ed0 begin
extern "C" { const LayoutRecord data_ov010_021e2ed0[] = {
  {0x10, 27, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2890)},
  {0x10, 55, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2710)},
  {0x10, 83, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2698)},
  {0x10, 111, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26d8)},
  {0x10, 139, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26a0)},
  {0x10, 167, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2690)},
  {0x10, 195, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26b8)},
  {0x10, 223, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26d0)},
  {0x10, 41, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2688)},
  {0x10, 69, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26c0)},
  {0x10, 97, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26a8)},
  {0x10, 125, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26c8)},
  {0x10, 153, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2730)},
  {0x10, 181, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26b0)},
  {0x10, 209, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2680)},
  {0x10, 27, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2670)},
  {0x10, 55, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2830)},
  {0x10, 83, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2678)},
  {0x10, 111, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2660)},
  {0x10, 139, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28a8)},
  {0x10, 167, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a48)},
  {0x10, 195, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a40)},
  {0x10, 223, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a38)},
  {0x10, 41, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a30)},
  {0x10, 69, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a28)},
  {0x10, 97, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a20)},
  {0x10, 125, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a18)},
  {0x10, 153, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a10)},
  {0x10, 181, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a08)},
  {0x10, 209, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2a00)},
  {0x10, 283, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29f8)},
  {0x10, 311, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29f0)},
  {0x10, 339, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29e8)},
  {0x10, 367, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29e0)},
  {0x10, 395, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29d8)},
  {0x10, 423, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29d0)},
  {0x10, 451, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29c8)},
  {0x10, 479, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29c0)},
  {0x10, 297, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29b8)},
  {0x10, 325, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29b0)},
  {0x10, 353, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29a8)},
  {0x10, 381, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e29a0)},
  {0x10, 409, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2998)},
  {0x10, 437, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2990)},
  {0x10, 465, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2988)},
  {0x10, 283, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2980)},
  {0x10, 311, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2978)},
  {0x10, 339, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2970)},
  {0x10, 367, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2968)},
  {0x10, 395, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2960)},
  {0x10, 423, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2958)},
  {0x10, 451, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2950)},
  {0x10, 479, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2948)},
  {0x10, 297, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2940)},
  {0x10, 325, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2938)},
  {0x10, 353, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2930)},
  {0x10, 381, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2928)},
  {0x10, 409, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2920)},
  {0x10, 437, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2918)},
  {0x10, 465, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2910)},
  {0x10, 539, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2908)},
  {0x10, 567, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2900)},
  {0x10, 595, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28f8)},
  {0x10, 623, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28f0)},
  {0x10, 651, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28e8)},
  {0x10, 679, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28e0)},
  {0x10, 707, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28d8)},
  {0x10, 735, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28d0)},
  {0x10, 553, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28c8)},
  {0x10, 581, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28c0)},
  {0x10, 609, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28b8)},
  {0x10, 637, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28b0)},
  {0x10, 665, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2770)},
  {0x10, 693, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e28a0)},
  {0x10, 721, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2898)},
  {0x10, 539, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26f0)},
  {0x10, 567, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26e8)},
  {0x10, 595, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2888)},
  {0x10, 623, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2880)},
  {0x10, 651, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2878)},
  {0x10, 679, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2870)},
  {0x10, 707, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2868)},
  {0x10, 735, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2860)},
  {0x10, 553, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2858)},
  {0x10, 581, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2850)},
  {0x10, 609, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2848)},
  {0x10, 637, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2840)},
  {0x10, 665, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2838)},
  {0x10, 693, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2668)},
  {0x10, 721, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2828)},
  {0x10, 795, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2820)},
  {0x10, 823, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2818)},
  {0x10, 851, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2810)},
  {0x10, 879, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2808)},
  {0x10, 907, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2800)},
  {0x10, 935, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27f8)},
  {0x10, 963, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27f0)},
  {0x10, 991, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27e8)},
  {0x10, 809, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27e0)},
  {0x10, 837, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27d8)},
  {0x10, 865, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27d0)},
  {0x10, 893, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27c8)},
  {0x10, 921, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27c0)},
  {0x10, 949, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27b8)},
  {0x10, 977, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27b0)},
  {0x10, 795, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27a8)},
  {0x10, 823, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e27a0)},
  {0x10, 851, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2798)},
  {0x10, 879, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2790)},
  {0x10, 907, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2788)},
  {0x10, 935, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2780)},
  {0x10, 963, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2778)},
  {0x10, 991, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e26e0)},
  {0x10, 809, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2768)},
  {0x10, 837, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2760)},
  {0x10, 865, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2758)},
  {0x10, 893, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2750)},
  {0x10, 921, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2748)},
  {0x10, 949, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2740)},
  {0x10, 977, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2738)},
  {0x10, 27, 26, 0, 0, {34, 0, 0, 0}, -1, -1, 0},
  {0x10, 27, 27, 0, 0, {38, 0, 0, 0}, -1, -1, 0},
  {0x10, 55, 27, 0, 0, {39, 0, 0, 0}, -1, -1, 0},
  {0x10, 83, 27, 0, 0, {40, 0, 0, 0}, -1, -1, 0},
  {0x10, 112, 27, 0, 0, {41, 0, 0, 0}, -1, -1, 0},
  {0x10, 139, 27, 0, 0, {42, 0, 0, 0}, -1, -1, 0},
  {0x10, 167, 27, 0, 0, {43, 0, 0, 0}, -1, -1, 0},
  {0x10, 196, 27, 0, 0, {44, 0, 0, 0}, -1, -1, 0},
  {0x10, 222, 27, 0, 0, {45, 0, 0, 0}, -1, -1, 0},
  {0x10, 42, 58, 0, 0, {46, 0, 0, 0}, -1, -1, 0},
  {0x10, 69, 58, 0, 0, {47, 0, 0, 0}, -1, -1, 0},
  {0x10, 97, 58, 0, 0, {48, 0, 0, 0}, -1, -1, 0},
  {0x10, 125, 58, 0, 0, {49, 0, 0, 0}, -1, -1, 0},
  {0x10, 153, 58, 0, 0, {50, 0, 0, 0}, -1, -1, 0},
  {0x10, 181, 58, 0, 0, {51, 0, 0, 0}, -1, -1, 0},
  {0x10, 209, 58, 0, 0, {52, 0, 0, 0}, -1, -1, 0},
  {0x10, 27, 89, 0, 0, {53, 0, 0, 0}, -1, -1, 0},
  {0x10, 55, 89, 0, 0, {54, 0, 0, 0}, -1, -1, 0},
  {0x10, 83, 89, 0, 0, {55, 0, 0, 0}, -1, -1, 0},
  {0x10, 111, 89, 0, 0, {56, 0, 0, 0}, -1, -1, 0},
  {0x10, 140, 89, 0, 0, {57, 0, 0, 0}, -1, -1, 0},
  {0x10, 168, 89, 0, 0, {58, 0, 0, 0}, -1, -1, 0},
  {0x10, 196, 89, 0, 0, {59, 0, 0, 0}, -1, -1, 0},
  {0x10, 224, 89, 0, 0, {60, 0, 0, 0}, -1, -1, 0},
  {0x10, 42, 120, 0, 0, {61, 0, 0, 0}, -1, -1, 0},
  {0x10, 70, 120, 0, 0, {62, 0, 0, 0}, -1, -1, 0},
  {0x10, 98, 120, 0, 0, {63, 0, 0, 0}, -1, -1, 0},
  {0x10, 126, 120, 0, 0, {64, 0, 0, 0}, -1, -1, 0},
  {0x10, 154, 120, 0, 0, {65, 0, 0, 0}, -1, -1, 0},
  {0x10, 182, 120, 0, 0, {66, 0, 0, 0}, -1, -1, 0},
  {0x10, 210, 120, 0, 0, {67, 0, 0, 0}, -1, -1, 0},
  {0x10, 283, 27, 0, 0, {68, 0, 0, 0}, -1, -1, 0},
  {0x10, 311, 27, 0, 0, {69, 0, 0, 0}, -1, -1, 0},
  {0x10, 339, 27, 0, 0, {70, 0, 0, 0}, -1, -1, 0},
  {0x10, 368, 27, 0, 0, {71, 0, 0, 0}, -1, -1, 0},
  {0x10, 395, 27, 0, 0, {72, 0, 0, 0}, -1, -1, 0},
  {0x10, 423, 27, 0, 0, {73, 0, 0, 0}, -1, -1, 0},
  {0x10, 452, 27, 0, 0, {74, 0, 0, 0}, -1, -1, 0},
  {0x10, 478, 27, 0, 0, {75, 0, 0, 0}, -1, -1, 0},
  {0x10, 298, 58, 0, 0, {76, 0, 0, 0}, -1, -1, 0},
  {0x10, 325, 58, 0, 0, {77, 0, 0, 0}, -1, -1, 0},
  {0x10, 353, 58, 0, 0, {78, 0, 0, 0}, -1, -1, 0},
  {0x10, 381, 58, 0, 0, {79, 0, 0, 0}, -1, -1, 0},
  {0x10, 409, 58, 0, 0, {80, 0, 0, 0}, -1, -1, 0},
  {0x10, 437, 58, 0, 0, {81, 0, 0, 0}, -1, -1, 0},
  {0x10, 465, 58, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 283, 89, 0, 0, {83, 0, 0, 0}, -1, -1, 0},
  {0x10, 311, 89, 0, 0, {84, 0, 0, 0}, -1, -1, 0},
  {0x10, 339, 89, 0, 0, {85, 0, 0, 0}, -1, -1, 0},
  {0x10, 367, 89, 0, 0, {86, 0, 0, 0}, -1, -1, 0},
  {0x10, 396, 89, 0, 0, {87, 0, 0, 0}, -1, -1, 0},
  {0x10, 424, 89, 0, 0, {88, 0, 0, 0}, -1, -1, 0},
  {0x10, 452, 89, 0, 0, {89, 0, 0, 0}, -1, -1, 0},
  {0x10, 480, 89, 0, 0, {90, 0, 0, 0}, -1, -1, 0},
  {0x10, 298, 120, 0, 0, {91, 0, 0, 0}, -1, -1, 0},
  {0x10, 326, 120, 0, 0, {92, 0, 0, 0}, -1, -1, 0},
  {0x10, 354, 120, 0, 0, {93, 0, 0, 0}, -1, -1, 0},
  {0x10, 382, 120, 0, 0, {94, 0, 0, 0}, -1, -1, 0},
  {0x10, 410, 120, 0, 0, {95, 0, 0, 0}, -1, -1, 0},
  {0x10, 438, 120, 0, 0, {96, 0, 0, 0}, -1, -1, 0},
  {0x10, 466, 120, 0, 0, {97, 0, 0, 0}, -1, -1, 0},
  {0x10, 539, 27, 0, 0, {98, 0, 0, 0}, -1, -1, 0},
  {0x10, 567, 27, 0, 0, {99, 0, 0, 0}, -1, -1, 0},
  {0x10, 595, 27, 0, 0, {100, 0, 0, 0}, -1, -1, 0},
  {0x10, 624, 27, 0, 0, {101, 0, 0, 0}, -1, -1, 0},
  {0x10, 651, 27, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 679, 27, 0, 0, {103, 0, 0, 0}, -1, -1, 0},
  {0x10, 708, 27, 0, 0, {104, 0, 0, 0}, -1, -1, 0},
  {0x10, 734, 27, 0, 0, {105, 0, 0, 0}, -1, -1, 0},
  {0x10, 554, 58, 0, 0, {106, 0, 0, 0}, -1, -1, 0},
  {0x10, 581, 58, 0, 0, {107, 0, 0, 0}, -1, -1, 0},
  {0x10, 609, 58, 0, 0, {108, 0, 0, 0}, -1, -1, 0},
  {0x10, 637, 58, 0, 0, {109, 0, 0, 0}, -1, -1, 0},
  {0x10, 665, 58, 0, 0, {110, 0, 0, 0}, -1, -1, 0},
  {0x10, 693, 58, 0, 0, {111, 0, 0, 0}, -1, -1, 0},
  {0x10, 721, 58, 0, 0, {112, 0, 0, 0}, -1, -1, 0},
  {0x10, 539, 89, 0, 0, {113, 0, 0, 0}, -1, -1, 0},
  {0x10, 567, 89, 0, 0, {114, 0, 0, 0}, -1, -1, 0},
  {0x10, 595, 89, 0, 0, {115, 0, 0, 0}, -1, -1, 0},
  {0x10, 623, 89, 0, 0, {116, 0, 0, 0}, -1, -1, 0},
  {0x10, 652, 89, 0, 0, {117, 0, 0, 0}, -1, -1, 0},
  {0x10, 680, 89, 0, 0, {118, 0, 0, 0}, -1, -1, 0},
  {0x10, 708, 89, 0, 0, {119, 0, 0, 0}, -1, -1, 0},
  {0x10, 736, 89, 0, 0, {120, 0, 0, 0}, -1, -1, 0},
  {0x10, 554, 120, 0, 0, {121, 0, 0, 0}, -1, -1, 0},
  {0x10, 582, 120, 0, 0, {122, 0, 0, 0}, -1, -1, 0},
  {0x10, 610, 120, 0, 0, {123, 0, 0, 0}, -1, -1, 0},
  {0x10, 638, 120, 0, 0, {124, 0, 0, 0}, -1, -1, 0},
  {0x10, 666, 120, 0, 0, {125, 0, 0, 0}, -1, -1, 0},
  {0x10, 694, 120, 0, 0, {126, 0, 0, 0}, -1, -1, 0},
  {0x10, 722, 120, 0, 0, {127, 0, 0, 0}, -1, -1, 0},
  {0x10, 795, 27, 0, 0, {128, 0, 0, 0}, -1, -1, 0},
  {0x10, 823, 27, 0, 0, {129, 0, 0, 0}, -1, -1, 0},
  {0x10, 851, 27, 0, 0, {130, 0, 0, 0}, -1, -1, 0},
  {0x10, 880, 27, 0, 0, {131, 0, 0, 0}, -1, -1, 0},
  {0x10, 907, 27, 0, 0, {132, 0, 0, 0}, -1, -1, 0},
  {0x10, 935, 27, 0, 0, {133, 0, 0, 0}, -1, -1, 0},
  {0x10, 964, 27, 0, 0, {134, 0, 0, 0}, -1, -1, 0},
  {0x10, 990, 27, 0, 0, {135, 0, 0, 0}, -1, -1, 0},
  {0x10, 810, 58, 0, 0, {136, 0, 0, 0}, -1, -1, 0},
  {0x10, 837, 58, 0, 0, {137, 0, 0, 0}, -1, -1, 0},
  {0x10, 865, 58, 0, 0, {138, 0, 0, 0}, -1, -1, 0},
  {0x10, 893, 58, 0, 0, {139, 0, 0, 0}, -1, -1, 0},
  {0x10, 921, 58, 0, 0, {140, 0, 0, 0}, -1, -1, 0},
  {0x10, 949, 58, 0, 0, {141, 0, 0, 0}, -1, -1, 0},
  {0x10, 977, 58, 0, 0, {142, 0, 0, 0}, -1, -1, 0},
  {0x10, 795, 89, 0, 0, {143, 0, 0, 0}, -1, -1, 0},
  {0x10, 823, 89, 0, 0, {144, 0, 0, 0}, -1, -1, 0},
  {0x10, 851, 89, 0, 0, {145, 0, 0, 0}, -1, -1, 0},
  {0x10, 879, 89, 0, 0, {146, 0, 0, 0}, -1, -1, 0},
  {0x10, 908, 89, 0, 0, {147, 0, 0, 0}, -1, -1, 0},
  {0x10, 936, 89, 0, 0, {148, 0, 0, 0}, -1, -1, 0},
  {0x10, 964, 89, 0, 0, {149, 0, 0, 0}, -1, -1, 0},
  {0x10, 992, 89, 0, 0, {150, 0, 0, 0}, -1, -1, 0},
  {0x10, 810, 120, 0, 0, {151, 0, 0, 0}, -1, -1, 0},
  {0x10, 838, 120, 0, 0, {152, 0, 0, 0}, -1, -1, 0},
  {0x10, 866, 120, 0, 0, {153, 0, 0, 0}, -1, -1, 0},
  {0x10, 894, 120, 0, 0, {154, 0, 0, 0}, -1, -1, 0},
  {0x10, 922, 120, 0, 0, {155, 0, 0, 0}, -1, -1, 0},
  {0x10, 950, 120, 0, 0, {156, 0, 0, 0}, -1, -1, 0},
  {0x10, 978, 120, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 27, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 55, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 83, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 111, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 139, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 167, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 195, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 223, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 69, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 97, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 125, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 153, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 181, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 209, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 27, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 55, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 83, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 111, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 139, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 167, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 195, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 223, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 41, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 69, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 97, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 125, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 153, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 181, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 209, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 283, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 311, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 339, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 367, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 395, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 423, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 451, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 479, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 297, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 325, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 353, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 381, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 409, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 437, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 465, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 283, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 311, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 339, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 367, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 395, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 423, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 451, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 479, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 297, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 325, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 353, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 381, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 409, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 437, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 465, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 539, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 567, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 595, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 623, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 651, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 679, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 707, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 735, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 553, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 581, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 609, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 637, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 665, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 693, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 721, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 539, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 567, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 595, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 623, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 651, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 679, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 707, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 735, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 553, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 581, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 609, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 637, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 665, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 693, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 721, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 795, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 823, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 851, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 879, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 907, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 935, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 963, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 991, 12, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 809, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 837, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 865, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 893, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 921, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 949, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 977, 43, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 795, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 823, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 851, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 879, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 907, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 935, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 963, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 991, 74, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 809, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 837, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 865, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 893, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 921, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 949, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
  {0x10, 977, 105, 0, 0, {186, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e2ed0 end

#pragma define_section TABLE_021e2c18 ".wwdata.021e2c18" abs32 RW
#pragma section TABLE_021e2c18 begin
extern "C" { const LayoutRecord data_ov010_021e2c18[] = {
  {0x10, 147, 172, 0, 0, {168, 0, 0, 0}, -1, -1, 0},
  {0x10, 104, 174, 8, 16, {32, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2728)},
  {0x10, 208, 174, 8, 16, {30, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e2720)},
}; }
#pragma section TABLE_021e2c18 end

#pragma define_section TABLE_021e2a90 ".wwdata.021e2a90" abs32 RW
#pragma section TABLE_021e2a90 begin
extern "C" { const LayoutRecord data_ov010_021e2a90[] = {
  {0x10, 32, 177, 32, 16, {6, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_021e2718)},
  {0x10, 128, 96, 0, 0, {172, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e2a90 end
