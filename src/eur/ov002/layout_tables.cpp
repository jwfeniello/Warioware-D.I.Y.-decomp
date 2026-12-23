/* The layout tables of overlay 2 whose handlers its static initializer
 * (__sinit_ov002_021efb04) fills in: each record places one sprite and names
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
  void method_021e2858();
  void method_021e2928();
  void method_021e2a00();
  void method_021e2ab8();
  void method_021e2af8();
  void method_021e2b38();
  void method_021e2dd4();
  void method_021e2e14();
  void method_021e2f50();
  void method_021e2fec();
  void method_021e3048();
  void method_021e3094();
  void method_021e319c();
  void method_021e3304();
  void method_021e34d4();
  void method_021e36a8();
  void method_021e3744();
  void method_021e37b0();
  void method_021e3800();
  void method_021e3958();
  void method_021e3a5c();
  void method_021e3b2c();
  void method_021e3b94();
  void method_021e3be8();
  void method_021e3cf4();
  void method_021e3dec();
  void method_021e3e98();
  void method_021e4038();
  void method_021e4100();
  void method_021e4200();
  void method_021e4284();
  void method_021e4468();
  void method_021e451c();
  void method_021e46e4();
  void method_021e47dc();
  void method_021e4828();
  void method_021e4898();
  void method_021e49b4();
  void method_021e4b5c();
  void method_021e4ba4();
  void method_021e4c44();
  void method_021e4d58();
  void method_021e4e64();
  void method_021e4f58();
  void method_021e5000();
  void method_021e5148();
  void method_021e51d4();
  void method_021e52d8();
  void method_021e5368();
  void method_021e53d4();
  void method_021e542c();
  void method_021e5584();
  void method_021e565c();
  void method_021e5694();
  void method_021e5834();
  void method_021e58d8();
  void method_021e59dc();
  void method_021e5b90();
  void method_021e5bbc();
  void method_021e5c38();
  void method_021e5cb0();
  void method_021e5cd8();
  void method_021e5d2c();
  void method_021e6010();
  void method_021e6068();
  void method_021e60f0();
  void method_021e6144();
  void method_021e6150();
  void method_021e6168();
  void method_021e61bc();
  void method_021e61d8();
  void method_021e61f0();
  void method_021e624c();
  void method_021e627c();
  void method_021e6298();
  void method_021e62b0();
  void method_021e630c();
  void method_021e6360();
  void method_021e6414();
  void method_021e6520();
  void method_021e6594();
  void method_021e6694();
  void method_021ed960();
  void method_021ed9d0();
  void method_021edb94();
  void method_021edc40();
  void method_021edcf8();
  void method_021edd20();
  void method_021edd4c();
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
static const SceneHandler callback_021f04e8 = &Scene::method_021e4b5c;
static const SceneHandler callback_021f04d0 = &Scene::method_021e2fec;
static const SceneHandler callback_021f04f0 = &Scene::method_021e4ba4;
static const SceneHandler callback_021f0500 = &Scene::method_021e451c;
static const SceneHandler callback_021f04f8 = &Scene::method_021e3dec;
static const SceneHandler callback_021f04e0 = &Scene::method_021edd4c;
static const SceneHandler callback_021f04d8 = &Scene::method_021e2fec;
static const SceneHandler callback_021f04c0 = &Scene::method_021e4e64;
static const SceneHandler callback_021f0508 = &Scene::method_021e6360;
static const SceneHandler callback_021f04c8 = &Scene::method_021e2fec;
static const SceneHandler callback_021f04b0 = &Scene::method_021e36a8;
static const SceneHandler callback_021f04b8 = &Scene::method_021e2fec;
static const unsigned callback_021f04a0[2] = {0xf, 0x1e};
static const SceneHandler callback_021f04a8 = &Scene::method_021e2fec;
static const SceneHandler callback_021f0a60 = &Scene::method_021e2fec;
static const SceneHandler callback_021f0a58 = &Scene::method_021e2fec;
static const SceneHandler callback_021f0a50 = &Scene::method_021e2fec;
static const SceneHandler callback_021f0a48 = &Scene::method_021e5584;
static const SceneHandler callback_021f0a40 = &Scene::method_021e3048;
static const SceneHandler callback_021f0a38 = &Scene::method_021e3048;
static const SceneHandler callback_021f0a30 = &Scene::method_021e3048;
static const SceneHandler callback_021f0a28 = &Scene::method_021e3048;
static const SceneHandler callback_021f0a20 = &Scene::method_021e3048;
static const SceneHandler callback_021f0a18 = &Scene::method_021e3048;
static const SceneHandler callback_021f0a10 = &Scene::method_021e3048;
static const SceneHandler callback_021f0a08 = &Scene::method_021e3048;
static const SceneHandler callback_021f0a00 = &Scene::method_021e3048;
static const SceneHandler callback_021f09f8 = &Scene::method_021e3048;
static const SceneHandler callback_021f09f0 = &Scene::method_021e3048;
static const SceneHandler callback_021f09e8 = &Scene::method_021e3048;
static const SceneHandler callback_021f09e0 = &Scene::method_021e2fec;
static const SceneHandler callback_021f09d8 = &Scene::method_021e3048;
static const SceneHandler callback_021f09d0 = &Scene::method_021e3048;
static const SceneHandler callback_021f09c8 = &Scene::method_021e3048;
static const SceneHandler callback_021f09c0 = &Scene::method_021e3048;
static const SceneHandler callback_021f09b8 = &Scene::method_021e3048;
static const SceneHandler callback_021f09b0 = &Scene::method_021e3048;
static const SceneHandler callback_021f09a8 = &Scene::method_021e3048;
static const SceneHandler callback_021f09a0 = &Scene::method_021e3048;
static const SceneHandler callback_021f0998 = &Scene::method_021e3048;
static const SceneHandler callback_021f0990 = &Scene::method_021e2f50;
static const SceneHandler callback_021f0988 = &Scene::method_021e3094;
static const SceneHandler callback_021f0980 = &Scene::method_021e2e14;
static const SceneHandler callback_021f0978 = &Scene::method_021e3094;
static const SceneHandler callback_021f0970 = &Scene::method_021e3094;
static const SceneHandler callback_021f0968 = &Scene::method_021e2e14;
static const SceneHandler callback_021f0960 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0958 = &Scene::method_021e3cf4;
static const SceneHandler callback_021f0950 = &Scene::method_021e6298;
static const SceneHandler callback_021f0948 = &Scene::method_021e3dec;
static const SceneHandler callback_021f0940 = &Scene::method_021e3e98;
static const SceneHandler callback_021f0938 = &Scene::method_021edb94;
static const SceneHandler callback_021f0930 = &Scene::method_021e51d4;
static const SceneHandler callback_021f0928 = &Scene::method_021e4ba4;
static const SceneHandler callback_021f0920 = &Scene::method_021e4c44;
static const SceneHandler callback_021f0918 = &Scene::method_021e4d58;
static const SceneHandler callback_021f0910 = &Scene::method_021e4e64;
static const SceneHandler callback_021f0908 = &Scene::method_021e6520;
static const SceneHandler callback_021f0900 = &Scene::method_021e3dec;
static const SceneHandler callback_021f08f8 = &Scene::method_021e3a5c;
static const SceneHandler callback_021f08f0 = &Scene::method_021e6594;
static const SceneHandler callback_021f08e8 = &Scene::method_021e2af8;
static const SceneHandler callback_021f08e0 = &Scene::method_021e49b4;
static const SceneHandler callback_021f08d8 = &Scene::method_021e61f0;
static const SceneHandler callback_021f08d0 = &Scene::method_021ed960;
static const SceneHandler callback_021f08c8 = &Scene::method_021e62b0;
static const SceneHandler callback_021f08c0 = &Scene::method_021e2af8;
static const SceneHandler callback_021f08b8 = &Scene::method_021e2928;
static const SceneHandler callback_021f08b0 = &Scene::method_021e6414;
static const SceneHandler callback_021f08a8 = &Scene::method_021e3304;
static const SceneHandler callback_021f08a0 = &Scene::method_021e36a8;
static const SceneHandler callback_021f0898 = &Scene::method_021e4100;
static const SceneHandler callback_021f0890 = &Scene::method_021e3800;
static const SceneHandler callback_021f0888 = &Scene::method_021e2b38;
static const SceneHandler callback_021f0880 = &Scene::method_021e2b38;
static const SceneHandler callback_021f0878 = &Scene::method_021e5834;
static const SceneHandler callback_021f0870 = &Scene::method_021e2ab8;
static const SceneHandler callback_021f0868 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0860 = &Scene::method_021e5cb0;
static const SceneHandler callback_021f0858 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0850 = &Scene::method_021e2ab8;
static const SceneHandler callback_021f0848 = &Scene::method_021ed9d0;
static const SceneHandler callback_021f0840 = &Scene::method_021e37b0;
static const SceneHandler callback_021f0838 = &Scene::method_021e3b94;
static const SceneHandler callback_021f0830 = &Scene::method_021e319c;
static const SceneHandler callback_021f0828 = &Scene::method_021e4468;
static const SceneHandler callback_021f0820 = &Scene::method_021e2ab8;
static const SceneHandler callback_021f0818 = &Scene::method_021e2ab8;
static const SceneHandler callback_021f0810 = &Scene::method_021e2ab8;
static const SceneHandler callback_021f0808 = &Scene::method_021e2ab8;
static const SceneHandler callback_021f0800 = &Scene::method_021e2af8;
static const SceneHandler callback_021f07f8 = &Scene::method_021e2b38;
static const SceneHandler callback_021f07f0 = &Scene::method_021e2ab8;
static const SceneHandler callback_021f07e8 = &Scene::method_021e4f58;
static const SceneHandler callback_021f07e0 = &Scene::method_021e3be8;
static const SceneHandler callback_021f07d8 = &Scene::method_021e3b94;
static const SceneHandler callback_021f07d0 = &Scene::method_021e5000;
static const SceneHandler callback_021f07c8 = &Scene::method_021e4038;
static const SceneHandler callback_021f07c0 = &Scene::method_021e4200;
static const SceneHandler callback_021f07b8 = &Scene::method_021e59dc;
static const SceneHandler callback_021f07b0 = &Scene::method_021e46e4;
static const SceneHandler callback_021f07a8 = &Scene::method_021e5694;
static const SceneHandler callback_021f07a0 = &Scene::method_021e565c;
static const SceneHandler callback_021f0798 = &Scene::method_021e5694;
static const SceneHandler callback_021f0790 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0788 = &Scene::method_021e59dc;
static const SceneHandler callback_021f0780 = &Scene::method_021e5368;
static const SceneHandler callback_021f0778 = &Scene::method_021e53d4;
static const SceneHandler callback_021f0770 = &Scene::method_021e2dd4;
static const SceneHandler callback_021f0768 = &Scene::method_021e4c44;
static const SceneHandler callback_021f0760 = &Scene::method_021e2e14;
static const SceneHandler callback_021f0758 = &Scene::method_021e5bbc;
static const SceneHandler callback_021f0750 = &Scene::method_021e2f50;
static const SceneHandler callback_021f0748 = &Scene::method_021e5c38;
static const SceneHandler callback_021f0740 = &Scene::method_021e5cb0;
static const SceneHandler callback_021f0738 = &Scene::method_021e5b90;
static const SceneHandler callback_021f0730 = &Scene::method_021e5cb0;
static const SceneHandler callback_021f0728 = &Scene::method_021e5cb0;
static const SceneHandler callback_021f0720 = &Scene::method_021e49b4;
static const SceneHandler callback_021f0718 = &Scene::method_021e565c;
static const SceneHandler callback_021f0710 = &Scene::method_021e542c;
static const SceneHandler callback_021f0708 = &Scene::method_021e5584;
static const SceneHandler callback_021f0700 = &Scene::method_021e3b94;
static const SceneHandler callback_021f06f8 = &Scene::method_021e5cb0;
static const SceneHandler callback_021f06f0 = &Scene::method_021e3048;
static const SceneHandler callback_021f06e8 = &Scene::method_021e6068;
static const SceneHandler callback_021f06e0 = &Scene::method_021e6150;
static const SceneHandler callback_021f06d8 = &Scene::method_021e6144;
static const SceneHandler callback_021f06d0 = &Scene::method_021e6068;
static const SceneHandler callback_021f06c8 = &Scene::method_021e6168;
static const SceneHandler callback_021f06c0 = &Scene::method_021e3094;
static const SceneHandler callback_021f06b8 = &Scene::method_021e61bc;
static const SceneHandler callback_021f06b0 = &Scene::method_021e3094;
static const SceneHandler callback_021f06a8 = &Scene::method_021e627c;
static const SceneHandler callback_021f06a0 = &Scene::method_021e6298;
static const SceneHandler callback_021f0698 = &Scene::method_021e627c;
static const SceneHandler callback_021f0690 = &Scene::method_021e630c;
static const SceneHandler callback_021f0688 = &Scene::method_021edc40;
static const SceneHandler callback_021f0680 = &Scene::method_021edd20;
static const SceneHandler callback_021f0678 = &Scene::method_021e4898;
static const SceneHandler callback_021f0670 = &Scene::method_021e5cd8;
static const SceneHandler callback_021f0668 = &Scene::method_021e2858;
static const SceneHandler callback_021f0660 = &Scene::method_021e3b2c;
static const SceneHandler callback_021f0658 = &Scene::method_021e60f0;
static const SceneHandler callback_021f0650 = &Scene::method_021e3744;
static const SceneHandler callback_021f0648 = &Scene::method_021e5584;
static const SceneHandler callback_021f0640 = &Scene::method_021e2ab8;
static const SceneHandler callback_021f0638 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0630 = &Scene::method_021e2b38;
static const SceneHandler callback_021f0628 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0620 = &Scene::method_021e2dd4;
static const SceneHandler callback_021f0618 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0610 = &Scene::method_021e3958;
static const SceneHandler callback_021f0608 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0600 = &Scene::method_021e2af8;
static const SceneHandler callback_021f05f8 = &Scene::method_021e4100;
static const SceneHandler callback_021f05f0 = &Scene::method_021e451c;
static const SceneHandler callback_021f05e8 = &Scene::method_021e2928;
static const SceneHandler callback_021f05e0 = &Scene::method_021e4c44;
static const SceneHandler callback_021f05d8 = &Scene::method_021e58d8;
static const SceneHandler callback_021f05d0 = &Scene::method_021e4ba4;
static const SceneHandler callback_021f05c8 = &Scene::method_021e52d8;
static const SceneHandler callback_021f05c0 = &Scene::method_021e58d8;
static const SceneHandler callback_021f05b8 = &Scene::method_021e5148;
static const SceneHandler callback_021f05b0 = &Scene::method_021e46e4;
static const SceneHandler callback_021f05a8 = &Scene::method_021e4898;
static const SceneHandler callback_021f05a0 = &Scene::method_021e47dc;
static const SceneHandler callback_021f0598 = &Scene::method_021e4828;
static const SceneHandler callback_021f0590 = &Scene::method_021e6010;
static const SceneHandler callback_021f0588 = &Scene::method_021e61d8;
static const SceneHandler callback_021f0580 = &Scene::method_021e624c;
static const SceneHandler callback_021f0578 = &Scene::method_021e34d4;
static const SceneHandler callback_021f0570 = &Scene::method_021e3dec;
static const SceneHandler callback_021f0568 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0560 = &Scene::method_021e5d2c;
static const SceneHandler callback_021f0558 = &Scene::method_021e3744;
static const SceneHandler callback_021f0550 = &Scene::method_021e3744;
static const SceneHandler callback_021f0548 = &Scene::method_021e2fec;
static const SceneHandler callback_021f0540 = &Scene::method_021e4284;
static const SceneHandler callback_021f0538 = &Scene::method_021edcf8;
static const SceneHandler callback_021f0530 = &Scene::method_021e2f50;
static const SceneHandler callback_021f0528 = &Scene::method_021e6694;
static const SceneHandler callback_021f0520 = &Scene::method_021e2af8;
static const SceneHandler callback_021f0518 = &Scene::method_021e2a00;
static const SceneHandler callback_021f0510 = &Scene::method_021e4d58;
#pragma force_active reset

#pragma define_section TABLE_021f156c ".wwdata.021f156c" abs32 RW
#pragma section TABLE_021f156c begin
extern "C" { const LayoutRecord data_ov002_021f156c[] = {
  {0x10, 68, 50, 52, 34, {73, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0850)},
  {0x10, 188, 50, 52, 34, {74, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0640)},
  {0x10, 68, 126, 52, 34, {75, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0820)},
  {0x10, 188, 126, 52, 34, {76, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0808)},
  {0x10, -128, -96, 0, 0, {103, 0, 0, 0}, -1, -1, 0},
  {0x10, 44, 20, 0, 0, {79, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0810)},
  {0x10, 212, 20, 0, 0, {83, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0870)},
  {0x10, 44, 96, 0, 0, {81, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0818)},
  {0x10, 212, 96, 0, 0, {77, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f07f0)},
}; }
#pragma section TABLE_021f156c end

#pragma define_section TABLE_021f1aac ".wwdata.021f1aac" abs32 RW
#pragma section TABLE_021f1aac begin
extern "C" { const LayoutRecord data_ov002_021f1aac[] = {
  {0x10, 172, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0868)},
  {0x10, 84, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0628)},
  {0x10, 132, 120, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0858)},
  {0x10, -128, -96, 0, 0, {104, 105, 0, 0}, -1, -1, 0},
  {0x10, 198, 38, 0, 0, {85, 87, 89, 0}, -1, -1, 0},
  {0x10, 58, 38, 0, 0, {91, 93, 95, 0}, -1, -1, 0},
  {0x10, 96, 94, 0, 0, {97, 99, 97, 0}, -1, -1, 0},
  {0x10, 128, 29, 16, 12, {152, 0, 0, 0}, -1, 236, 0, static_cast<ControlHandler>(callback_021f07f8)},
  {0x10, 128, 154, 16, 12, {158, 0, 0, 0}, -1, 237, 0, static_cast<ControlHandler>(callback_021f0630)},
  {0x10, 34, 88, 12, 16, {156, 0, 0, 0}, -1, 236, 0, static_cast<ControlHandler>(callback_021f0888)},
  {0x10, 222, 88, 12, 16, {154, 0, 0, 0}, -1, 237, 0, static_cast<ControlHandler>(callback_021f0880)},
  {0x10, 128, 7, 0, 0, {160, 161, 0, 0}, -1, -1, 0},
  {0x10, 128, 179, 0, 0, {162, 163, 0, 0}, -1, -1, 0},
  {0x10, 9, 88, 0, 0, {160, 162, 0, 0}, -1, -1, 0},
  {0x10, 247, 88, 0, 0, {161, 163, 0, 0}, -1, -1, 0},
  {0x10, 208, 8, 0, 0, {164, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f1aac end

#pragma define_section TABLE_021f17ac ".wwdata.021f17ac" abs32 RW
#pragma section TABLE_021f17ac begin
extern "C" { const LayoutRecord data_ov002_021f17ac[] = {
  {0x10, 172, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0618)},
  {0x10, 84, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0600)},
  {0x10, 128, 112, 26, 26, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0608)},
  {0x10, 172, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0638)},
  {0x10, 84, 64, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0568)},
  {0x10, 132, 120, 30, 18, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0800)},
  {0x10, 172, 88, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0520)},
  {0x10, 84, 88, 34, 16, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0790)},
  {0x10, 132, 120, 0, 0, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0960)},
  {0x10, 128, 89, 48, 20, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0620)},
  {0x10, 84, 64, 0, 0, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f08e8)},
  {0x10, -256, -192, 0, 0, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f08c0)},
}; }
#pragma section TABLE_021f17ac end

#pragma define_section TABLE_021f1034 ".wwdata.021f1034" abs32 RW
#pragma section TABLE_021f1034 begin
extern "C" { const LayoutRecord data_ov002_021f1034[] = {
  {0x10, 128, 89, 48, 20, {-1, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0770)},
  {0x10, -128, -96, 0, 0, {107, 0, 0, 0}, -1, -1, 0},
  {0x10, 190, 68, 0, 0, {101, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f1034 end

#pragma define_section TABLE_021f23ec ".wwdata.021f23ec" abs32 RW
#pragma section TABLE_021f23ec begin
extern "C" { const LayoutRecord data_ov002_021f23ec[] = {
  {0x10, 34, 13, 28, 8, {168, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0968)},
  {0x10, 110, 13, 42, 8, {170, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0980)},
  {0x10, 193, 13, 32, 8, {172, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0760)},
  {0x10, 25, 67, 24, 16, {177, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0990)},
  {0x10, 25, 102, 24, 16, {179, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0530)},
  {0x10, 25, 137, 24, 16, {181, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0750)},
  {0x10, 34, 13, 0, 0, {174, 0, 0, 0}, -1, -1, 0},
  {0x10, 25, 67, 0, 0, {183, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 169, 0, 0, {184, 185, 187, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
  {0x10, 0, 170, 0, 0, {188, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f23ec end

#pragma define_section TABLE_021f1eac ".wwdata.021f1eac" abs32 RW
#pragma section TABLE_021f1eac begin
extern "C" { const LayoutRecord data_ov002_021f1eac[] = {
  {0x10, 153, 40, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0548)},
  {0x10, 153, 53, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f04c8)},
  {0x10, 153, 66, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f04a8)},
  {0x10, 153, 79, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f04b8)},
  {0x10, 153, 92, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f04d0)},
  {0x10, 153, 105, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f04d8)},
  {0x10, 153, 118, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09e0)},
  {0x10, 153, 131, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a60)},
  {0x10, 153, 144, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a58)},
  {0x10, 153, 157, 100, 8, {199, 198, 200, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a50)},
  {0x10, 61, 40, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 53, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 66, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 79, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 92, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 105, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 118, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 131, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 144, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 61, 157, 0, 0, {202, 0, 0, 0}, -1, -1, 0},
  {0x10, 153, 40, 0, 0, {201, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f1eac end

#pragma define_section TABLE_021f2a2c ".wwdata.021f2a2c" abs32 RW
#pragma section TABLE_021f2a2c begin
extern "C" { const LayoutRecord data_ov002_021f2a2c[] = {
  {0x10, 45, 54, 16, 16, {117, 118, 119, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a40)},
  {0x10, 75, 54, 16, 16, {117, 120, 121, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a38)},
  {0x10, 30, 88, 16, 16, {117, 122, 123, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a30)},
  {0x10, 60, 88, 16, 16, {117, 124, 125, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a28)},
  {0x10, 90, 88, 16, 16, {117, 126, 127, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a20)},
  {0x10, 45, 122, 16, 16, {139, 141, 141, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a18)},
  {0x10, 75, 122, 16, 16, {139, 143, 143, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a10)},
  {0x10, -128, 256, 0, 0, {139, 145, 145, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a08)},
  {0x10, -128, 256, 0, 0, {139, 147, 147, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0a00)},
  {0x10, 181, 54, 16, 16, {129, 129, 130, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09f8)},
  {0x10, 211, 54, 16, 16, {131, 131, 132, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09f0)},
  {0x10, 166, 88, 16, 16, {133, 133, 134, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09e8)},
  {0x10, 196, 88, 16, 16, {135, 135, 136, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f06f0)},
  {0x10, 226, 88, 16, 16, {137, 137, 138, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09d8)},
  {0x10, 181, 122, 16, 16, {139, 140, 141, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09d0)},
  {0x10, 211, 122, 16, 16, {139, 142, 143, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09c8)},
  {0x10, -128, 256, 0, 0, {139, 144, 145, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09c0)},
  {0x10, -128, 256, 0, 0, {139, 146, 147, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09b8)},
  {0x10, 128, 54, 16, 16, {139, 141, 141, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09b0)},
  {0x10, 128, 88, 16, 16, {139, 143, 143, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09a8)},
  {0x10, 128, 122, 16, 16, {139, 145, 145, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f09a0)},
  {0x10, -128, 256, 0, 0, {139, 147, 147, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0998)},
  {0x10, 49, 44, 0, 0, {108, 0, 0, 0}, -1, -1, 0},
  {0x10, 196, 22, 0, 0, {114, 0, 0, 0}, -1, -1, 0},
  {0x10, 58, 22, 0, 0, {115, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 22, 0, 0, {116, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f2a2c end

#pragma define_section TABLE_021f13ec ".wwdata.021f13ec" abs32 RW
#pragma section TABLE_021f13ec begin
extern "C" { const LayoutRecord data_ov002_021f13ec[] = {
  {0x10, 76, 88, 9, 9, {212, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0988)},
  {0x10, 108, 88, 9, 9, {213, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f06c0)},
  {0x10, 132, 88, 9, 9, {214, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0978)},
  {0x10, 156, 88, 9, 9, {215, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0970)},
  {0x10, 180, 88, 9, 9, {216, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f06b0)},
  {0x10, 76, 88, 0, 0, {111, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021f13ec end

#pragma define_section TABLE_021f0e2c ".wwdata.021f0e2c" abs32 RW
#pragma section TABLE_021f0e2c begin
extern "C" { const LayoutRecord data_ov002_021f0e2c[] = {
  {0x10, 36, 12, 0, 0, {44, 41, 0, 0}, -1, -1, 0},
  {0x10, 239, 12, 12, 8, {148, 0, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_021f0958)},
}; }
#pragma section TABLE_021f0e2c end

#pragma define_section TABLE_021f0eac ".wwdata.021f0eac" abs32 RW
#pragma section TABLE_021f0eac begin
extern "C" { const LayoutRecord data_ov002_021f0eac[] = {
  {0x10, 16, 177, 10, 10, {47, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021f0948)},
  {0x10, 224, 177, 29, 16, {49, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021f0940)},
}; }
#pragma section TABLE_021f0eac end

#pragma define_section TABLE_021f12ec ".wwdata.021f12ec" abs32 RW
#pragma section TABLE_021f12ec begin
extern "C" { const LayoutRecord data_ov002_021f12ec[] = {
  {0x10, 32, 177, 29, 16, {51, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021f0928)},
  {0x10, 96, 177, 29, 16, {61, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021f0920)},
  {0x10, 160, 177, 29, 16, {59, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021f0918)},
  {0x10, 224, 177, 29, 16, {55, 69, 57, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021f0910)},
}; }
#pragma section TABLE_021f12ec end

#pragma define_section TABLE_021f0cd0 ".wwdata.021f0cd0" abs32 RW
#pragma section TABLE_021f0cd0 begin
extern "C" { const LayoutRecord data_ov002_021f0cd0[] = {
  {0x10, 32, 177, 29, 16, {65, 0, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_021f0900)},
}; }
#pragma section TABLE_021f0cd0 end

#pragma define_section TABLE_021f0d10 ".wwdata.021f0d10" abs32 RW
#pragma section TABLE_021f0d10 begin
extern "C" { const LayoutRecord data_ov002_021f0d10[] = {
  {0x10, 224, 177, 29, 16, {63, 0, 0, 0}, -1, 7, 0, 0},
}; }
#pragma section TABLE_021f0d10 end

#pragma define_section TABLE_021f0d50 ".wwdata.021f0d50" abs32 RW
#pragma section TABLE_021f0d50 begin
extern "C" { const LayoutRecord data_ov002_021f0d50[] = {
  {0x10, 96, 177, 29, 16, {67, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021f0678)},
}; }
#pragma section TABLE_021f0d50 end

#pragma define_section TABLE_021f0d90 ".wwdata.021f0d90" abs32 RW
#pragma section TABLE_021f0d90 begin
extern "C" { const LayoutRecord data_ov002_021f0d90[] = {
  {0x10, 160, 177, 29, 16, {71, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_021f08e0)},
}; }
#pragma section TABLE_021f0d90 end
