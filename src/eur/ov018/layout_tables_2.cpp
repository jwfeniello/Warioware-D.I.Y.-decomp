/* The layout tables of overlay 18 whose handlers its static initializer
 * (__sinit_ov018_02207d00) fills in: each record places one sprite and names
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
  void method_021ef920();
  void method_021efa00();
  void method_021efaf4();
  void method_021efbb4();
  void method_021efc6c();
  void method_021efd88();
  void method_021efec8();
  void method_021eff48();
  void method_021f0084();
  void method_021f0160();
  void method_021f02b0();
  void method_021f03a8();
  void method_021f0438();
  void method_021f0500();
  void method_021f0588();
  void method_021f05f4();
  void method_021f0754();
  void method_021f07c8();
  void method_021f0848();
  void method_021f08f0();
  void method_021f0904();
  void method_021f0964();
  void method_021f0a98();
  void method_021f0c44();
  void method_021f0e50();
  void method_021f0fac();
  void method_021f102c();
  void method_021f1520();
  void method_021f172c();
  void method_021f1954();
  void method_021f1b2c();
  void method_021f1b64();
  void method_021f1f78();
  void method_021f248c();
  void method_021f25f4();
  void method_021f2634();
  void method_021f2964();
  void method_021f2c28();
  void method_021f2cd4();
  void method_021f3624();
  void method_021f36f4();
  void method_021f3758();
  void method_021f3850();
  void method_021f38dc();
  void method_021f3a54();
  void method_021f3bb0();
  void method_021f3c2c();
  void method_021f3d54();
  void method_021f3d98();
  void method_021f3ec0();
  void method_021f3f04();
  void method_021f3f5c();
  void method_021f3f6c();
  void method_021f3fd4();
  void method_021f3fe4();
  void method_021f3ff4();
  void method_021f4004();
  void method_021f4014();
  void method_021f4024();
  void method_021f4070();
  void method_021f4094();
  void method_021f40a8();
  void method_021f411c();
  void method_021f4130();
  void method_021f54d0();
  void method_021f55f0();
  void method_021f5710();
  void method_021f57b8();
  void method_021f8388();
  void method_021f8434();
  void method_021f84a8();
  void method_021f8520();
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
static const SceneHandler callback_0220af64 = &Scene::method_021f102c;
static const SceneHandler callback_0220af74 = &Scene::method_021f2634;
static const SceneHandler callback_0220af84 = &Scene::method_021f2964;
static const SceneHandler callback_0220af7c = &Scene::method_021f0a98;
static const SceneHandler callback_0220af6c = &Scene::method_021f102c;
static const SceneHandler callback_0220af8c = &Scene::method_021f03a8;
static const SceneHandler callback_0220af54 = &Scene::method_021f102c;
static const SceneHandler callback_0220af5c = &Scene::method_021f102c;
static const SceneHandler callback_0220af44 = &Scene::method_021f102c;
static const SceneHandler callback_0220af4c = &Scene::method_021f102c;
static const SceneHandler callback_0220b2f4 = &Scene::method_021f102c;
static const SceneHandler callback_0220b2ec = &Scene::method_021f102c;
static const SceneHandler callback_0220b2e4 = &Scene::method_021f102c;
static const SceneHandler callback_0220b2dc = &Scene::method_021f102c;
static const SceneHandler callback_0220b2d4 = &Scene::method_021f102c;
static const SceneHandler callback_0220b2cc = &Scene::method_021f102c;
static const SceneHandler callback_0220b2c4 = &Scene::method_021f102c;
static const SceneHandler callback_0220b2bc = &Scene::method_021f102c;
static const SceneHandler callback_0220b2b4 = &Scene::method_021f102c;
static const SceneHandler callback_0220b2ac = &Scene::method_021f102c;
static const SceneHandler callback_0220b2a4 = &Scene::method_021eff48;
static const SceneHandler callback_0220b29c = &Scene::method_021f248c;
static const SceneHandler callback_0220b294 = &Scene::method_021f25f4;
static const SceneHandler callback_0220b28c = &Scene::method_021f3624;
static const SceneHandler callback_0220b284 = &Scene::method_021f3624;
static const SceneHandler callback_0220b27c = &Scene::method_021f3624;
static const SceneHandler callback_0220b274 = &Scene::method_021f3624;
static const SceneHandler callback_0220b26c = &Scene::method_021f3624;
static const SceneHandler callback_0220b264 = &Scene::method_021f36f4;
static const SceneHandler callback_0220b25c = &Scene::method_021f36f4;
static const SceneHandler callback_0220b254 = &Scene::method_021f36f4;
static const SceneHandler callback_0220b24c = &Scene::method_021f2cd4;
static const SceneHandler callback_0220b244 = &Scene::method_021f3758;
static const SceneHandler callback_0220b23c = &Scene::method_021f3758;
static const SceneHandler callback_0220b234 = &Scene::method_021f3758;
static const SceneHandler callback_0220b22c = &Scene::method_021f3758;
static const SceneHandler callback_0220b224 = &Scene::method_021f3758;
static const SceneHandler callback_0220b21c = &Scene::method_021f102c;
static const SceneHandler callback_0220b214 = &Scene::method_021f3850;
static const SceneHandler callback_0220b20c = &Scene::method_021f3850;
static const SceneHandler callback_0220b204 = &Scene::method_021f3850;
static const SceneHandler callback_0220b1fc = &Scene::method_021f3850;
static const SceneHandler callback_0220b1f4 = &Scene::method_021f3850;
static const SceneHandler callback_0220b1ec = &Scene::method_021f3f6c;
static const SceneHandler callback_0220b1e4 = &Scene::method_021f3fd4;
static const SceneHandler callback_0220b1dc = &Scene::method_021f4094;
static const SceneHandler callback_0220b1d4 = &Scene::method_021f4024;
static const SceneHandler callback_0220b1cc = &Scene::method_021f4070;
static const SceneHandler callback_0220b1c4 = &Scene::method_021f38dc;
static const SceneHandler callback_0220b1bc = &Scene::method_021f40a8;
static const SceneHandler callback_0220b1b4 = &Scene::method_021f411c;
static const SceneHandler callback_0220b1ac = &Scene::method_021f102c;
static const SceneHandler callback_0220b1a4 = &Scene::method_021f3ff4;
static const SceneHandler callback_0220b19c = &Scene::method_021efaf4;
static const SceneHandler callback_0220b194 = &Scene::method_021f3d98;
static const SceneHandler callback_0220b18c = &Scene::method_021efd88;
static const SceneHandler callback_0220b184 = &Scene::method_021f3ec0;
static const SceneHandler callback_0220b17c = &Scene::method_021f0848;
static const SceneHandler callback_0220b174 = &Scene::method_021efc6c;
static const SceneHandler callback_0220b16c = &Scene::method_021f4004;
static const SceneHandler callback_0220b164 = &Scene::method_021f8434;
static const SceneHandler callback_0220b15c = &Scene::method_021f4014;
static const SceneHandler callback_0220b154 = &Scene::method_021f07c8;
static const SceneHandler callback_0220b14c = &Scene::method_021f4130;
static const SceneHandler callback_0220b144 = &Scene::method_021f0438;
static const SceneHandler callback_0220b13c = &Scene::method_021f8388;
static const SceneHandler callback_0220b134 = &Scene::method_021f84a8;
static const SceneHandler callback_0220b12c = &Scene::method_021f0c44;
static const SceneHandler callback_0220b124 = &Scene::method_021f0fac;
static const SceneHandler callback_0220b11c = &Scene::method_021f4130;
static const SceneHandler callback_0220b114 = &Scene::method_021f102c;
static const SceneHandler callback_0220b10c = &Scene::method_021f102c;
static const SceneHandler callback_0220b104 = &Scene::method_021f4094;
static const SceneHandler callback_0220b0fc = &Scene::method_021f1f78;
static const SceneHandler callback_0220b0f4 = &Scene::method_021f1b64;
static const SceneHandler callback_0220b0ec = &Scene::method_021f1954;
static const SceneHandler callback_0220b0e4 = &Scene::method_021f172c;
static const SceneHandler callback_0220b0dc = &Scene::method_021f1b2c;
static const SceneHandler callback_0220b0d4 = &Scene::method_021f8520;
static const SceneHandler callback_0220b0cc = &Scene::method_021f54d0;
static const SceneHandler callback_0220b0c4 = &Scene::method_021f55f0;
static const SceneHandler callback_0220b0bc = &Scene::method_021f57b8;
static const SceneHandler callback_0220b0b4 = &Scene::method_021efaf4;
static const SceneHandler callback_0220b0ac = &Scene::method_021f2c28;
static const SceneHandler callback_0220b0a4 = &Scene::method_021f3f04;
static const SceneHandler callback_0220b09c = &Scene::method_021f3f5c;
static const SceneHandler callback_0220b094 = &Scene::method_021f3a54;
static const SceneHandler callback_0220b08c = &Scene::method_021f3bb0;
static const SceneHandler callback_0220b084 = &Scene::method_021f0904;
static const SceneHandler callback_0220b07c = &Scene::method_021ef920;
static const SceneHandler callback_0220b074 = &Scene::method_021f3c2c;
static const SceneHandler callback_0220b06c = &Scene::method_021f3d54;
static const SceneHandler callback_0220b064 = &Scene::method_021efaf4;
static const SceneHandler callback_0220b05c = &Scene::method_021f03a8;
static const SceneHandler callback_0220b054 = &Scene::method_021f0588;
static const SceneHandler callback_0220b04c = &Scene::method_021f05f4;
static const SceneHandler callback_0220b044 = &Scene::method_021f02b0;
static const SceneHandler callback_0220b03c = &Scene::method_021f0500;
static const SceneHandler callback_0220b034 = &Scene::method_021efaf4;
static const SceneHandler callback_0220b02c = &Scene::method_021f5710;
static const SceneHandler callback_0220b024 = &Scene::method_021f08f0;
static const SceneHandler callback_0220b01c = &Scene::method_021f0e50;
static const SceneHandler callback_0220b014 = &Scene::method_021f102c;
static const SceneHandler callback_0220b00c = &Scene::method_021f1520;
static const SceneHandler callback_0220b004 = &Scene::method_021f0084;
static const SceneHandler callback_0220affc = &Scene::method_021f102c;
static const SceneHandler callback_0220aff4 = &Scene::method_021efec8;
static const SceneHandler callback_0220afec = &Scene::method_021efa00;
static const SceneHandler callback_0220afe4 = &Scene::method_021efbb4;
static const SceneHandler callback_0220afdc = &Scene::method_021efa00;
static const SceneHandler callback_0220afd4 = &Scene::method_021f0160;
static const SceneHandler callback_0220afcc = &Scene::method_021f3fe4;
static const SceneHandler callback_0220afc4 = &Scene::method_021f0964;
static const SceneHandler callback_0220afbc = &Scene::method_021f4130;
static const SceneHandler callback_0220afb4 = &Scene::method_021f0754;
static const SceneHandler callback_0220afac = &Scene::method_021f4130;
static const SceneHandler callback_0220afa4 = &Scene::method_021f5710;
static const SceneHandler callback_0220af9c = &Scene::method_021f102c;
static const SceneHandler callback_0220af94 = &Scene::method_021f102c;
#pragma force_active reset

#pragma define_section TABLE_0220ba1c ".wwdata.0220ba1c" abs32 RW
#pragma section TABLE_0220ba1c begin
extern "C" { const LayoutRecord data_ov018_0220ba1c[] = {
  {0x10, 16, 177, 10, 10, {140, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_0220b07c)},
  {0x10, 93, 176, 10, 10, {166, 167, 166, 0}, 1507334, 5, 0, static_cast<ControlHandler>(callback_0220b2a4)},
  {0x10, 138, 176, 10, 10, {390, 0, 0, 0}, -1, -1, 0},
  {0x10, 146, 176, 10, 10, {391, 0, 0, 0}, -1, -1, 0},
  {0x10, 154, 176, 10, 10, {389, 0, 0, 0}, -1, -1, 0},
  {0x10, 207, 179, 10, 10, {163, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_0220b174)},
}; }
#pragma section TABLE_0220ba1c end

#pragma define_section TABLE_0220b5a4 ".wwdata.0220b5a4" abs32 RW
#pragma section TABLE_0220b5a4 begin
extern "C" { const LayoutRecord data_ov018_0220b5a4[] = {
  {0x10, 106, 143, 24, 8, {134, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_0220afd4)},
  {0x10, 164, 143, 24, 8, {136, 0, 0, 0}, -1, 11, 0, static_cast<ControlHandler>(callback_0220b044)},
  {0x10, 223, 143, 24, 8, {130, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_0220af8c)},
}; }
#pragma section TABLE_0220b5a4 end

#pragma define_section TABLE_0220b39c ".wwdata.0220b39c" abs32 RW
#pragma section TABLE_0220b39c begin
extern "C" { const LayoutRecord data_ov018_0220b39c[] = {
  {0x10, 164, 143, 24, 8, {138, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_0220b144)},
  {0x10, 223, 143, 24, 8, {128, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_0220b05c)},
}; }
#pragma section TABLE_0220b39c end

#pragma define_section TABLE_0220b664 ".wwdata.0220b664" abs32 RW
#pragma section TABLE_0220b664 begin
extern "C" { const LayoutRecord data_ov018_0220b664[] = {
  {0x10, 218, 143, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_0220b054)},
  {0x10, 111, 143, 18, 8, {3, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_0220afb4)},
  {0x10, 18, 67, 10, 10, {173, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220b664 end

#pragma define_section TABLE_0220b41c ".wwdata.0220b41c" abs32 RW
#pragma section TABLE_0220b41c begin
extern "C" { const LayoutRecord data_ov018_0220b41c[] = {
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_0220b084)},
  {0x10, 22, 181, 18, 8, {6, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_0220afc4)},
}; }
#pragma section TABLE_0220b41c end

#pragma define_section TABLE_0220b91c ".wwdata.0220b91c" abs32 RW
#pragma section TABLE_0220b91c begin
extern "C" { const LayoutRecord data_ov018_0220b91c[] = {
  {0x10, 48, 177, 10, 10, {155, 0, 0, 0}, 1507342, 27, 0, static_cast<ControlHandler>(callback_0220afdc)},
  {0x10, 66, 177, 10, 10, {152, 158, 152, 0}, 1507342, 26, 0, static_cast<ControlHandler>(callback_0220b034)},
  {0x10, 93, 208, 10, 10, {148, 150, 0, 0}, 1245289, -1, 0, static_cast<ControlHandler>(callback_0220b004)},
  {0x10, 72, 177, 0, 0, {412, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220b91c end

#pragma define_section TABLE_0220b49c ".wwdata.0220b49c" abs32 RW
#pragma section TABLE_0220b49c begin
extern "C" { const LayoutRecord data_ov018_0220b49c[] = {
  {0x10, 22, 144, 16, 16, {401, 0, 0, 0}, 1507339, 27, 0, static_cast<ControlHandler>(callback_0220af74)},
  {0x10, 52, 144, 16, 16, {408, 0, 0, 0}, -1, 26, 0, static_cast<ControlHandler>(callback_0220af84)},
}; }
#pragma section TABLE_0220b49c end

#pragma define_section TABLE_0220c2dc ".wwdata.0220c2dc" abs32 RW
#pragma section TABLE_0220c2dc begin
extern "C" { const LayoutRecord data_ov018_0220c2dc[] = {
  {0x10, 18, 47, 0, 0, {177, 0, 0, 0}, -1, -1, 0},
  {0x10, 38, 47, 0, 0, {179, 0, 0, 0}, -1, -1, 0},
  {0x10, 58, 47, 0, 0, {181, 0, 0, 0}, -1, -1, 0},
  {0x10, 78, 47, 0, 0, {183, 0, 0, 0}, -1, -1, 0},
  {0x10, 98, 47, 0, 0, {185, 0, 0, 0}, -1, -1, 0},
  {0x10, 118, 47, 0, 0, {187, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 47, 0, 0, {189, 0, 0, 0}, -1, -1, 0},
  {0x10, 158, 47, 0, 0, {191, 0, 0, 0}, -1, -1, 0},
  {0x10, 178, 47, 0, 0, {193, 0, 0, 0}, -1, -1, 0},
  {0x10, 198, 47, 0, 0, {195, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 47, 0, 0, {197, 0, 0, 0}, -1, -1, 0},
  {0x10, 238, 47, 0, 0, {199, 0, 0, 0}, -1, -1, 0},
  {0x10, 18, 95, 0, 0, {201, 0, 0, 0}, -1, -1, 0},
  {0x10, 38, 95, 0, 0, {203, 0, 0, 0}, -1, -1, 0},
  {0x10, 58, 95, 0, 0, {205, 0, 0, 0}, -1, -1, 0},
  {0x10, 78, 95, 0, 0, {207, 0, 0, 0}, -1, -1, 0},
  {0x10, 98, 95, 0, 0, {209, 0, 0, 0}, -1, -1, 0},
  {0x10, 118, 95, 0, 0, {211, 0, 0, 0}, -1, -1, 0},
  {0x10, 138, 95, 0, 0, {213, 0, 0, 0}, -1, -1, 0},
  {0x10, 158, 95, 0, 0, {215, 0, 0, 0}, -1, -1, 0},
  {0x10, 178, 95, 0, 0, {217, 0, 0, 0}, -1, -1, 0},
  {0x10, 198, 95, 0, 0, {219, 0, 0, 0}, -1, -1, 0},
  {0x10, 218, 95, 0, 0, {221, 0, 0, 0}, -1, -1, 0},
  {0x10, 238, 95, 0, 0, {223, 0, 0, 0}, -1, -1, 0},
  {0x10, 10, 58, 32, 32, {161, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b00c)},
  {0x10, 18, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220affc)},
  {0x10, 38, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220af54)},
  {0x10, 58, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b10c)},
  {0x10, 78, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220af64)},
  {0x10, 98, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220af94)},
  {0x10, 118, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b014)},
  {0x10, 138, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220af6c)},
  {0x10, 158, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b114)},
  {0x10, 178, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b1ac)},
  {0x10, 198, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220af4c)},
  {0x10, 218, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b21c)},
  {0x10, 238, 67, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220af9c)},
  {0x10, 18, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220af5c)},
  {0x10, 38, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220af44)},
  {0x10, 58, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2f4)},
  {0x10, 78, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2ec)},
  {0x10, 98, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2e4)},
  {0x10, 118, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2dc)},
  {0x10, 138, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2d4)},
  {0x10, 158, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2cc)},
  {0x10, 178, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2c4)},
  {0x10, 198, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2bc)},
  {0x10, 218, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2b4)},
  {0x10, 238, 115, 10, 10, {335, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b2ac)},
  {0x10, 18, 67, 0, 0, {172, 0, 0, 0}, -1, -1, 0},
  {0x10, 10, 67, 0, 0, {175, 0, 0, 0}, -1, -1, 0},
  {0x10, 18, 57, 0, 0, {400, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220c2dc end

#pragma define_section TABLE_0220bf9c ".wwdata.0220bf9c" abs32 RW
#pragma section TABLE_0220bf9c begin
extern "C" { const LayoutRecord data_ov018_0220bf9c[] = {
  {0x10, 48, 60, 16, 8, {416, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b28c)},
  {0x10, 88, 60, 16, 8, {417, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b284)},
  {0x10, 128, 60, 16, 8, {418, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b27c)},
  {0x10, 168, 60, 16, 8, {419, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b274)},
  {0x10, 208, 60, 16, 8, {420, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b26c)},
  {0x10, 48, 60, 0, 0, {414, 0, 0, 0}, -1, -1, 0},
  {0x10, 72, 120, 24, 16, {421, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b264)},
  {0x10, 128, 120, 24, 16, {421, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b25c)},
  {0x10, 184, 120, 24, 16, {421, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_0220b254)},
  {0x10, 72, 120, 0, 0, {422, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 120, 0, 0, {423, 0, 0, 0}, -1, -1, 0},
  {0x10, 184, 120, 0, 0, {424, 0, 0, 0}, -1, -1, 0},
  {0x10, 72, 120, 0, 0, {415, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220bf9c end

#pragma define_section TABLE_0220bb9c ".wwdata.0220bb9c" abs32 RW
#pragma section TABLE_0220bb9c begin
extern "C" { const LayoutRecord data_ov018_0220bb9c[] = {
  {0x10, 80, 108, 8, 8, {121, 0, 0, 0}, 1245262, 97, 0, static_cast<ControlHandler>(callback_0220b244)},
  {0x10, 104, 108, 8, 8, {122, 0, 0, 0}, 1245263, 97, 0, static_cast<ControlHandler>(callback_0220b23c)},
  {0x10, 128, 108, 8, 8, {123, 0, 0, 0}, 1245264, 97, 0, static_cast<ControlHandler>(callback_0220b234)},
  {0x10, 152, 108, 8, 8, {124, 0, 0, 0}, 1245265, 97, 0, static_cast<ControlHandler>(callback_0220b22c)},
  {0x10, 176, 108, 8, 8, {125, 0, 0, 0}, 1245266, 97, 0, static_cast<ControlHandler>(callback_0220b224)},
  {0x10, 80, 108, 0, 0, {41, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 80, 0, 0, {108, 0, 0, 0}, -1, -1, 0},
  {0x10, 145, 78, 0, 0, {112, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220bb9c end

#pragma define_section TABLE_0220bd9c ".wwdata.0220bd9c" abs32 RW
#pragma section TABLE_0220bd9c begin
extern "C" { const LayoutRecord data_ov018_0220bd9c[] = {
  {0x10, 80, 108, 8, 8, {116, 0, 0, 0}, 1245185, 97, 0, static_cast<ControlHandler>(callback_0220b214)},
  {0x10, 104, 108, 8, 8, {117, 0, 0, 0}, 1245186, 97, 0, static_cast<ControlHandler>(callback_0220b20c)},
  {0x10, 128, 108, 8, 8, {118, 0, 0, 0}, 1245187, 97, 0, static_cast<ControlHandler>(callback_0220b204)},
  {0x10, 152, 108, 8, 8, {119, 0, 0, 0}, 1245188, 97, 0, static_cast<ControlHandler>(callback_0220b1fc)},
  {0x10, 176, 108, 8, 8, {120, 0, 0, 0}, 1245189, 97, 0, static_cast<ControlHandler>(callback_0220b1f4)},
  {0x10, 80, 108, 0, 0, {41, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 84, 0, 0, {115, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 85, 0, 0, {105, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_0220bd9c end
