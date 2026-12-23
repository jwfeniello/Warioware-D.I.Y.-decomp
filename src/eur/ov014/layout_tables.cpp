/* The layout tables of overlay 14 whose handlers its static initializer
 * (__sinit_ov014_021e3664) fills in: each record places one sprite and names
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
  void method_021e0a54();
  void method_021e0aa0();
  void method_021e0ad4();
  void method_021e0b00();
  void method_021e0bf8();
  void method_021e0c70();
  void method_021e0d44();
  void method_021e0dac();
  void method_021e0f28();
  void method_021e1024();
  void method_021e10fc();
  void method_021e1260();
  void method_021e12e8();
  void method_021e13bc();
  void method_021e1478();
  void method_021e14b0();
  void method_021e15f8();
  void method_021e1664();
  void method_021e1700();
  void method_021e17d8();
  void method_021e180c();
  void method_021e1810();
  void method_021e19b8();
  void method_021e19e8();
  void method_021e1a50();
  void method_021e1acc();
  void method_021e1bd0();
  void method_021e1c94();
  void method_021e1d54();
  void method_021e1e38();
  void method_021e1f9c();
  void method_021e2014();
  void method_021e20b8();
  void method_021e2104();
  void method_021e21f4();
  void method_021e2228();
  void method_021e2250();
  void method_021e22d0();
  void method_021e230c();
  void method_021e23bc();
  void method_021e2440();
  void method_021e24c0();
  void method_021e24e4();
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
static const SceneHandler callback_021e3968 = &Scene::method_021e19b8;
static const SceneHandler callback_021e3960 = &Scene::method_021e19b8;
static const SceneHandler callback_021e3950 = &Scene::method_021e17d8;
static const SceneHandler callback_021e3958 = &Scene::method_021e19b8;
static const SceneHandler callback_021e3940 = &Scene::method_021e0c70;
static const SceneHandler callback_021e3948 = &Scene::method_021e17d8;
static const SceneHandler callback_021e3af8 = &Scene::method_021e1a50;
static const SceneHandler callback_021e3af0 = &Scene::method_021e2014;
static const SceneHandler callback_021e3ae8 = &Scene::method_021e13bc;
static const SceneHandler callback_021e3ae0 = &Scene::method_021e19e8;
static const SceneHandler callback_021e3ad8 = &Scene::method_021e19b8;
static const SceneHandler callback_021e3ad0 = &Scene::method_021e0a54;
static const SceneHandler callback_021e3ac8 = &Scene::method_021e0a54;
static const SceneHandler callback_021e3ac0 = &Scene::method_021e0aa0;
static const SceneHandler callback_021e3ab8 = &Scene::method_021e21f4;
static const SceneHandler callback_021e3ab0 = &Scene::method_021e2104;
static const SceneHandler callback_021e3aa8 = &Scene::method_021e24c0;
static const SceneHandler callback_021e3aa0 = &Scene::method_021e0d44;
static const SceneHandler callback_021e3a98 = &Scene::method_021e24e4;
static const SceneHandler callback_021e3a90 = &Scene::method_021e2250;
static const SceneHandler callback_021e3a88 = &Scene::method_021e0f28;
static const SceneHandler callback_021e3a80 = &Scene::method_021e2228;
static const SceneHandler callback_021e3a78 = &Scene::method_021e1acc;
static const SceneHandler callback_021e3a70 = &Scene::method_021e23bc;
static const SceneHandler callback_021e3a68 = &Scene::method_021e1700;
static const SceneHandler callback_021e3a60 = &Scene::method_021e0dac;
static const SceneHandler callback_021e3a58 = &Scene::method_021e230c;
static const SceneHandler callback_021e3a50 = &Scene::method_021e1664;
static const SceneHandler callback_021e3a48 = &Scene::method_021e1478;
static const SceneHandler callback_021e3a40 = &Scene::method_021e1700;
static const SceneHandler callback_021e3a38 = &Scene::method_021e17d8;
static const SceneHandler callback_021e3a30 = &Scene::method_021e2440;
static const SceneHandler callback_021e3a28 = &Scene::method_021e0b00;
static const SceneHandler callback_021e3a20 = &Scene::method_021e1bd0;
static const SceneHandler callback_021e3a18 = &Scene::method_021e1d54;
static const SceneHandler callback_021e3a10 = &Scene::method_021e1c94;
static const SceneHandler callback_021e3a08 = &Scene::method_021e10fc;
static const SceneHandler callback_021e3a00 = &Scene::method_021e12e8;
static const SceneHandler callback_021e39f8 = &Scene::method_021e1f9c;
static const SceneHandler callback_021e39f0 = &Scene::method_021e20b8;
static const SceneHandler callback_021e39e8 = &Scene::method_021e20b8;
static const SceneHandler callback_021e39e0 = &Scene::method_021e22d0;
static const unsigned callback_021e39d8[2] = {0x21e3b38, 0x21e3b2c};
static const SceneHandler callback_021e39d0 = &Scene::method_021e2250;
static const SceneHandler callback_021e39c8 = &Scene::method_021e2104;
static const SceneHandler callback_021e39c0 = &Scene::method_021e10fc;
static const SceneHandler callback_021e39b8 = &Scene::method_021e1260;
static const SceneHandler callback_021e39b0 = &Scene::method_021e17d8;
static const SceneHandler callback_021e39a8 = &Scene::method_021e1024;
static const SceneHandler callback_021e39a0 = &Scene::method_021e15f8;
static const SceneHandler callback_021e3998 = &Scene::method_021e1810;
static const SceneHandler callback_021e3990 = &Scene::method_021e180c;
static const SceneHandler callback_021e3988 = &Scene::method_021e1e38;
static const SceneHandler callback_021e3980 = &Scene::method_021e14b0;
static const SceneHandler callback_021e3978 = &Scene::method_021e0ad4;
static const SceneHandler callback_021e3970 = &Scene::method_021e0bf8;
#pragma force_active reset

#pragma define_section TABLE_021e409c ".wwdata.021e409c" abs32 RW
#pragma section TABLE_021e409c begin
extern "C" { const LayoutRecord data_ov014_021e409c[] = {
  {0x10, 32, 180, 32, 13, {54, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3978)},
  {0x10, 96, 180, 32, 13, {57, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3a28)},
  {0x10, 160, 180, 32, 13, {60, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3970)},
  {0x10, 224, 180, 32, 13, {63, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3940)},
}; }
#pragma section TABLE_021e409c end

#pragma define_section TABLE_021e3bdc ".wwdata.021e3bdc" abs32 RW
#pragma section TABLE_021e3bdc begin
extern "C" { const LayoutRecord data_ov014_021e3bdc[] = {
  {0x10, 217, 150, 24, 8, {41, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e39c0)},
  {0x10, 128, 150, 24, 8, {49, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e39b8)},
}; }
#pragma section TABLE_021e3bdc end

#pragma define_section TABLE_021e3de4 ".wwdata.021e3de4" abs32 RW
#pragma section TABLE_021e3de4 begin
extern "C" { const LayoutRecord data_ov014_021e3de4[] = {
  {0x10, 217, 150, 24, 8, {43, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3a08)},
  {0x10, 39, 150, 24, 8, {51, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3ae8)},
  {0x10, 128, 150, 24, 8, {47, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3a00)},
}; }
#pragma section TABLE_021e3de4 end

#pragma define_section TABLE_021e3c5c ".wwdata.021e3c5c" abs32 RW
#pragma section TABLE_021e3c5c begin
extern "C" { const LayoutRecord data_ov014_021e3c5c[] = {
  {0x10, 221, 150, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3a50)},
  {0x10, 35, 150, 18, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e39a0)},
}; }
#pragma section TABLE_021e3c5c end

#pragma define_section TABLE_021e419c ".wwdata.021e419c" abs32 RW
#pragma section TABLE_021e419c begin
extern "C" { const LayoutRecord data_ov014_021e419c[] = {
  {0x10, 88, 76, 24, 16, {89, 93, 94, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3a38)},
  {0x10, 184, 76, 24, 16, {90, 93, 94, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e39b0)},
  {0x10, 88, 117, 24, 16, {91, 93, 94, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3948)},
  {0x10, 184, 117, 24, 16, {92, 93, 94, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3950)},
  {0x10, 49, 73, 0, 0, {95, 99, 0, 0}, -1, -1, 0},
  {0x10, 145, 73, 0, 0, {96, 100, 0, 0}, -1, -1, 0},
  {0x10, 49, 114, 0, 0, {97, 101, 0, 0}, -1, -1, 0},
  {0x10, 145, 114, 0, 0, {98, 102, 0, 0}, -1, -1, 0},
  {0x10, 88, 76, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e419c end

#pragma define_section TABLE_021e3cdc ".wwdata.021e3cdc" abs32 RW
#pragma section TABLE_021e3cdc begin
extern "C" { const LayoutRecord data_ov014_021e3cdc[] = {
  {0x10, 95, 96, 64, 8, {74, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3990)},
  {0x10, 92, 96, 0, 0, {81, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e3cdc end

#pragma define_section TABLE_021e43dc ".wwdata.021e43dc" abs32 RW
#pragma section TABLE_021e43dc begin
extern "C" { const LayoutRecord data_ov014_021e43dc[] = {
  {0x10, 88, 84, 24, 16, {89, 94, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3ad8)},
  {0x10, 184, 84, 24, 16, {90, 94, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3968)},
  {0x10, 88, 125, 24, 16, {91, 94, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3958)},
  {0x10, 184, 125, 24, 16, {92, 94, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_021e3960)},
  {0x10, 49, 81, 0, 0, {95, 99, 0, 0}, -1, -1, 0},
  {0x10, 145, 81, 0, 0, {96, 100, 0, 0}, -1, -1, 0},
  {0x10, 49, 122, 0, 0, {97, 101, 0, 0}, -1, -1, 0},
  {0x10, 145, 122, 0, 0, {98, 102, 0, 0}, -1, -1, 0},
  {0x10, 88, 84, 0, 0, {82, 0, 0, 0}, -1, -1, 0},
  {0x10, 28, 180, 24, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021e3ae0)},
  {0x10, 228, 180, 24, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021e3af8)},
}; }
#pragma section TABLE_021e43dc end
