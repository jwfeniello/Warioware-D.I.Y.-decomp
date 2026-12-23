/* The layout tables of overlay 17 whose handlers its static initializer
 * (__sinit_ov017_022023e8) fills in: each record places one sprite and names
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
  void method_021e6104();
  void method_021e6b18();
  void method_021e747c();
  void method_021e76ec();
  void method_021e7a0c();
  void method_021e7a38();
  void method_021e8098();
  void method_021e8164();
  void method_021e832c();
  void method_021e83d4();
  void method_021e850c();
  void method_021e85d4();
  void method_021e871c();
  void method_021e8978();
  void method_021e8990();
  void method_021e8cc8();
  void method_021e8e04();
  void method_021e92b8();
  void method_021e9464();
  void method_021e949c();
  void method_021e9650();
  void method_021e9688();
  void method_021e99bc();
  void method_021e9c14();
  void method_021ea07c();
  void method_021ea10c();
  void method_021ea16c();
  void method_021ea614();
  void method_021ea664();
  void method_021ea6b4();
  void method_021ea754();
  void method_021ea7d0();
  void method_021ea84c();
  void method_021ea92c();
  void method_021eaa84();
  void method_021eaba0();
  void method_021eaca8();
  void method_021eadb0();
  void method_021eae50();
  void method_021eaee4();
  void method_021eaf74();
  void method_021eafc8();
  void method_021eb054();
  void method_021eb0a8();
  void method_021eb138();
  void method_021eb18c();
  void method_021eb218();
  void method_021eb26c();
  void method_021eb404();
  void method_021eb60c();
  void method_021eb69c();
  void method_021eb980();
  void method_021ebb50();
  void method_021ebc84();
  void method_021ebeac();
  void method_021ebfe0();
  void method_021ec0ac();
  void method_021ec198();
  void method_021ec294();
  void method_021ec390();
  void method_021ec41c();
  void method_021ec484();
  void method_021ec510();
  void method_021ec530();
  void method_021ec5bc();
  void method_021ec5c8();
  void method_021ec654();
  void method_021ec660();
  void method_021ec680();
  void method_021eccb0();
  void method_021ecd40();
  void method_021ecd78();
  void method_021ece2c();
  void method_021ecf58();
  void method_021ed0f4();
  void method_021ed160();
  void method_021ed1d4();
  void method_021ed340();
  void method_021ed3e8();
  void method_021ed5b4();
  void method_021ed788();
  void method_021ed7e0();
  void method_021ed84c();
  void method_021ed8dc();
  void method_021eda44();
  void method_021eddd4();
  void method_021ee180();
  void method_021ee1b4();
  void method_021ee200();
  void method_021ee278();
  void method_021ee2d0();
  void method_021ee330();
  void method_021ee380();
  void method_021ee570();
  void method_021ee5b0();
  void method_021ee618();
  void method_021ee70c();
  void method_021ee740();
  void method_021ee85c();
  void method_021ee86c();
  void method_021eeb04();
  void method_021eeb38();
  void method_021eeb6c();
  void method_021eeb7c();
  void method_021eeeac();
  void method_021eef08();
  void method_021eef14();
  void method_021eef6c();
  void method_021eefc4();
  void method_021ef01c();
  void method_021ef074();
  void method_021ef0cc();
  void method_021ef124();
  void method_021ef17c();
  void method_021ef1d4();
  void method_021ef2ac();
  void method_021ef484();
  void method_021ef4dc();
  void method_021ef534();
  void method_021ef58c();
  void method_021ef81c();
  void method_021ef890();
  void method_021ef988();
  void method_021ef9c0();
  void method_021efa1c();
  void method_021efa58();
  void method_021efc20();
  void method_021efcc0();
  void method_021efd2c();
  void method_021f5ee4();
  void method_021f5efc();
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
static const SceneHandler callback_02203340 = &Scene::method_021e99bc;
static const SceneHandler callback_02203348 = &Scene::method_021ef534;
static const SceneHandler callback_02203330 = &Scene::method_021eaee4;
static const SceneHandler callback_02203328 = &Scene::method_021e9688;
static const SceneHandler callback_02203338 = &Scene::method_021ea7d0;
static const SceneHandler callback_02203320 = &Scene::method_021ea10c;
static const SceneHandler callback_02203928 = &Scene::method_021eaf74;
static const SceneHandler callback_02203920 = &Scene::method_021eaee4;
static const SceneHandler callback_02203918 = &Scene::method_021eafc8;
static const SceneHandler callback_02203910 = &Scene::method_021eb054;
static const SceneHandler callback_02203908 = &Scene::method_021eb054;
static const SceneHandler callback_02203900 = &Scene::method_021eafc8;
static const SceneHandler callback_022038f8 = &Scene::method_021eb0a8;
static const SceneHandler callback_022038f0 = &Scene::method_021eb138;
static const SceneHandler callback_022038e8 = &Scene::method_021eb138;
static const SceneHandler callback_022038e0 = &Scene::method_021eb0a8;
static const SceneHandler callback_022038d8 = &Scene::method_021eb18c;
static const SceneHandler callback_022038d0 = &Scene::method_021eb218;
static const SceneHandler callback_022038c8 = &Scene::method_021eb218;
static const SceneHandler callback_022038c0 = &Scene::method_021eb18c;
static const SceneHandler callback_022038b8 = &Scene::method_021e7a0c;
static const SceneHandler callback_022038b0 = &Scene::method_021eb69c;
static const SceneHandler callback_022038a8 = &Scene::method_021eb980;
static const SceneHandler callback_022038a0 = &Scene::method_021ebb50;
static const SceneHandler callback_02203898 = &Scene::method_021ebeac;
static const SceneHandler callback_02203890 = &Scene::method_021ebc84;
static const SceneHandler callback_02203888 = &Scene::method_021ebfe0;
static const SceneHandler callback_02203880 = &Scene::method_021ec0ac;
static const SceneHandler callback_02203878 = &Scene::method_021ec198;
static const SceneHandler callback_02203870 = &Scene::method_021ec294;
static const SceneHandler callback_02203868 = &Scene::method_021ec390;
static const SceneHandler callback_02203860 = &Scene::method_021ec41c;
static const SceneHandler callback_02203858 = &Scene::method_021ec41c;
static const SceneHandler callback_02203850 = &Scene::method_021ec390;
static const SceneHandler callback_02203848 = &Scene::method_021ec484;
static const SceneHandler callback_02203840 = &Scene::method_021ec510;
static const SceneHandler callback_02203838 = &Scene::method_021ec510;
static const SceneHandler callback_02203830 = &Scene::method_021ec484;
static const SceneHandler callback_02203828 = &Scene::method_021ec530;
static const SceneHandler callback_02203820 = &Scene::method_021ec5bc;
static const SceneHandler callback_02203818 = &Scene::method_021ec5bc;
static const SceneHandler callback_02203810 = &Scene::method_021ec530;
static const SceneHandler callback_02203808 = &Scene::method_021ec5c8;
static const SceneHandler callback_02203800 = &Scene::method_021ec654;
static const SceneHandler callback_022037f8 = &Scene::method_021ec654;
static const SceneHandler callback_022037f0 = &Scene::method_021ec5c8;
static const SceneHandler callback_022037e8 = &Scene::method_021ed7e0;
static const SceneHandler callback_022037e0 = &Scene::method_021eaf74;
static const SceneHandler callback_022037d8 = &Scene::method_021ed788;
static const SceneHandler callback_022037d0 = &Scene::method_021eda44;
static const SceneHandler callback_022037c8 = &Scene::method_021eddd4;
static const SceneHandler callback_022037c0 = &Scene::method_021ed788;
static const SceneHandler callback_022037b8 = &Scene::method_021ee200;
static const SceneHandler callback_022037b0 = &Scene::method_021ee200;
static const SceneHandler callback_022037a8 = &Scene::method_021e949c;
static const SceneHandler callback_022037a0 = &Scene::method_021ef890;
static const SceneHandler callback_02203798 = &Scene::method_021e92b8;
static const SceneHandler callback_02203790 = &Scene::method_021eaa84;
static const SceneHandler callback_02203788 = &Scene::method_021ee618;
static const SceneHandler callback_02203780 = &Scene::method_021ee380;
static const SceneHandler callback_02203778 = &Scene::method_021ed8dc;
static const SceneHandler callback_02203770 = &Scene::method_021ee380;
static const SceneHandler callback_02203768 = &Scene::method_021ef9c0;
static const SceneHandler callback_02203760 = &Scene::method_021ee1b4;
static const SceneHandler callback_02203758 = &Scene::method_021ee380;
static const SceneHandler callback_02203750 = &Scene::method_021ecd78;
static const SceneHandler callback_02203748 = &Scene::method_021ecd78;
static const SceneHandler callback_02203740 = &Scene::method_021ee70c;
static const SceneHandler callback_02203738 = &Scene::method_021ee200;
static const SceneHandler callback_02203730 = &Scene::method_021e8990;
static const SceneHandler callback_02203728 = &Scene::method_021e832c;
static const SceneHandler callback_02203720 = &Scene::method_021ee200;
static const SceneHandler callback_02203718 = &Scene::method_021efa58;
static const SceneHandler callback_02203710 = &Scene::method_021ee200;
static const SceneHandler callback_02203708 = &Scene::method_021ecd78;
static const SceneHandler callback_02203700 = &Scene::method_021ef988;
static const SceneHandler callback_022036f8 = &Scene::method_021ee618;
static const SceneHandler callback_022036f0 = &Scene::method_021ee618;
static const SceneHandler callback_022036e8 = &Scene::method_021e7a38;
static const SceneHandler callback_022036e0 = &Scene::method_021ee2d0;
static const SceneHandler callback_022036d8 = &Scene::method_021ee618;
static const SceneHandler callback_022036d0 = &Scene::method_021ece2c;
static const SceneHandler callback_022036c8 = &Scene::method_021eccb0;
static const SceneHandler callback_022036c0 = &Scene::method_021ee380;
static const SceneHandler callback_022036b8 = &Scene::method_021ef81c;
static const SceneHandler callback_022036b0 = &Scene::method_021ea92c;
static const SceneHandler callback_022036a8 = &Scene::method_021ee85c;
static const SceneHandler callback_022036a0 = &Scene::method_021e83d4;
static const SceneHandler callback_02203698 = &Scene::method_021ee85c;
static const SceneHandler callback_02203690 = &Scene::method_021ef890;
static const SceneHandler callback_02203688 = &Scene::method_021ef9c0;
static const SceneHandler callback_02203680 = &Scene::method_021ef01c;
static const SceneHandler callback_02203678 = &Scene::method_021e850c;
static const SceneHandler callback_02203670 = &Scene::method_021e85d4;
static const SceneHandler callback_02203668 = &Scene::method_021e871c;
static const SceneHandler callback_02203660 = &Scene::method_021ea10c;
static const SceneHandler callback_02203658 = &Scene::method_021ea16c;
static const SceneHandler callback_02203650 = &Scene::method_021e9464;
static const SceneHandler callback_02203648 = &Scene::method_021e9650;
static const SceneHandler callback_02203640 = &Scene::method_021ec198;
static const SceneHandler callback_02203638 = &Scene::method_021ec294;
static const SceneHandler callback_02203630 = &Scene::method_021efc20;
static const SceneHandler callback_02203628 = &Scene::method_021ed340;
static const SceneHandler callback_02203620 = &Scene::method_021ed160;
static const SceneHandler callback_02203618 = &Scene::method_021efa1c;
static const SceneHandler callback_02203610 = &Scene::method_021efcc0;
static const SceneHandler callback_02203608 = &Scene::method_021f5efc;
static const SceneHandler callback_02203600 = &Scene::method_021ed7e0;
static const SceneHandler callback_022035f8 = &Scene::method_021e6104;
static const SceneHandler callback_022035f0 = &Scene::method_021e6104;
static const SceneHandler callback_022035e8 = &Scene::method_021e6b18;
static const SceneHandler callback_022035e0 = &Scene::method_021e747c;
static const SceneHandler callback_022035d8 = &Scene::method_021e76ec;
static const SceneHandler callback_022035d0 = &Scene::method_021ece2c;
static const SceneHandler callback_022035c8 = &Scene::method_021ef17c;
static const SceneHandler callback_022035c0 = &Scene::method_021ef17c;
static const SceneHandler callback_022035b8 = &Scene::method_021eef14;
static const SceneHandler callback_022035b0 = &Scene::method_021eef6c;
static const SceneHandler callback_022035a8 = &Scene::method_021eefc4;
static const SceneHandler callback_022035a0 = &Scene::method_021ef074;
static const SceneHandler callback_02203598 = &Scene::method_021ef0cc;
static const SceneHandler callback_02203590 = &Scene::method_021ef124;
static const SceneHandler callback_02203588 = &Scene::method_021ed7e0;
static const SceneHandler callback_02203580 = &Scene::method_021ed788;
static const SceneHandler callback_02203578 = &Scene::method_021ed7e0;
static const SceneHandler callback_02203570 = &Scene::method_021ed788;
static const SceneHandler callback_02203568 = &Scene::method_021ec660;
static const SceneHandler callback_02203560 = &Scene::method_021ef988;
static const SceneHandler callback_02203558 = &Scene::method_021ed7e0;
static const SceneHandler callback_02203550 = &Scene::method_021ecd40;
static const SceneHandler callback_02203548 = &Scene::method_021ee200;
static const SceneHandler callback_02203540 = &Scene::method_021ef9c0;
static const SceneHandler callback_02203538 = &Scene::method_021ee618;
static const SceneHandler callback_02203530 = &Scene::method_021ee180;
static const SceneHandler callback_02203528 = &Scene::method_021ee380;
static const SceneHandler callback_02203520 = &Scene::method_021ed788;
static const SceneHandler callback_02203518 = &Scene::method_021e9c14;
static const SceneHandler callback_02203510 = &Scene::method_021e8cc8;
static const SceneHandler callback_02203508 = &Scene::method_021e8e04;
static const SceneHandler callback_02203500 = &Scene::method_021ee330;
static const SceneHandler callback_022034f8 = &Scene::method_021ef484;
static const SceneHandler callback_022034f0 = &Scene::method_021ef9c0;
static const SceneHandler callback_022034e8 = &Scene::method_021ee278;
static const SceneHandler callback_022034e0 = &Scene::method_021ed0f4;
static const SceneHandler callback_022034d8 = &Scene::method_021ee380;
static const SceneHandler callback_022034d0 = &Scene::method_021eaba0;
static const SceneHandler callback_022034c8 = &Scene::method_021eaca8;
static const SceneHandler callback_022034c0 = &Scene::method_021ee200;
static const SceneHandler callback_022034b8 = &Scene::method_021ee200;
static const SceneHandler callback_022034b0 = &Scene::method_021ee86c;
static const SceneHandler callback_022034a8 = &Scene::method_021eeb04;
static const SceneHandler callback_022034a0 = &Scene::method_021eeb38;
static const SceneHandler callback_02203498 = &Scene::method_021eeb6c;
static const SceneHandler callback_02203490 = &Scene::method_021eeb7c;
static const SceneHandler callback_02203488 = &Scene::method_021eeeac;
static const SceneHandler callback_02203480 = &Scene::method_021eef08;
static const SceneHandler callback_02203478 = &Scene::method_021ee570;
static const SceneHandler callback_02203470 = &Scene::method_021ee5b0;
static const SceneHandler callback_02203468 = &Scene::method_021f5ee4;
static const SceneHandler callback_02203460 = &Scene::method_021ee200;
static const SceneHandler callback_02203458 = &Scene::method_021ed0f4;
static const SceneHandler callback_02203450 = &Scene::method_021ed3e8;
static const SceneHandler callback_02203448 = &Scene::method_021ed5b4;
static const SceneHandler callback_02203440 = &Scene::method_021ecf58;
static const SceneHandler callback_02203438 = &Scene::method_021ed1d4;
static const SceneHandler callback_02203430 = &Scene::method_021ec680;
static const SceneHandler callback_02203428 = &Scene::method_021ee200;
static const SceneHandler callback_02203420 = &Scene::method_021e8164;
static const SceneHandler callback_02203418 = &Scene::method_021ea6b4;
static const SceneHandler callback_02203410 = &Scene::method_021ee740;
static const SceneHandler callback_02203408 = &Scene::method_021e8098;
static const SceneHandler callback_02203400 = &Scene::method_021ea16c;
static const SceneHandler callback_022033f8 = &Scene::method_021ea664;
static const SceneHandler callback_022033f0 = &Scene::method_021ecd78;
static const SceneHandler callback_022033e8 = &Scene::method_021ea07c;
static const SceneHandler callback_022033e0 = &Scene::method_021eb26c;
static const SceneHandler callback_022033d8 = &Scene::method_021eb404;
static const SceneHandler callback_022033d0 = &Scene::method_021ed84c;
static const SceneHandler callback_022033c8 = &Scene::method_021ef58c;
static const SceneHandler callback_022033c0 = &Scene::method_021efd2c;
static const SceneHandler callback_022033b8 = &Scene::method_021ee200;
static const SceneHandler callback_022033b0 = &Scene::method_021ee200;
static const SceneHandler callback_022033a8 = &Scene::method_021ee200;
static const SceneHandler callback_022033a0 = &Scene::method_021ee200;
static const SceneHandler callback_02203398 = &Scene::method_021ef4dc;
static const SceneHandler callback_02203390 = &Scene::method_021ef1d4;
static const SceneHandler callback_02203388 = &Scene::method_021ea84c;
static const SceneHandler callback_02203380 = &Scene::method_021ea614;
static const SceneHandler callback_02203378 = &Scene::method_021eadb0;
static const SceneHandler callback_02203370 = &Scene::method_021ea754;
static const SceneHandler callback_02203368 = &Scene::method_021eae50;
static const SceneHandler callback_02203360 = &Scene::method_021eb60c;
static const SceneHandler callback_02203358 = &Scene::method_021ef2ac;
static const SceneHandler callback_02203350 = &Scene::method_021e8978;
#pragma force_active reset

#pragma define_section TABLE_02204ea4 ".wwdata.02204ea4" abs32 RW
#pragma section TABLE_02204ea4 begin
extern "C" { const LayoutRecord data_ov017_02204ea4[] = {
  {0x10, 16, 177, 10, 10, {191, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02203350)},
  {0x10, 16, 177, 10, 10, {220, 191, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02203730)},
  {0x10, 16, 177, 10, 10, {218, 0, 0, 0}, -1, 174, 0, static_cast<ControlHandler>(callback_02203510)},
  {0x10, 16, 177, 10, 10, {222, 0, 0, 0}, 983147, 175, 0, static_cast<ControlHandler>(callback_02203508)},
  {0x10, 240, 74, 0, 0, {229, 0, 0, 0}, -1, -1, 0},
  {0x10, 15, 44, 10, 10, {95, 0, 0, 0}, 983089, 5, 0, static_cast<ControlHandler>(callback_02203518)},
  {0x10, 90, 16, 10, 10, {267, 0, 0, 0}, 983145, 156, 0, static_cast<ControlHandler>(callback_02203380)},
  {0x10, 111, 16, 10, 10, {269, 0, 0, 0}, 983146, 157, 0, static_cast<ControlHandler>(callback_022033f8)},
  {0x10, 188, 16, 10, 10, {330, 0, 0, 0}, 983144, 5, 0, static_cast<ControlHandler>(callback_02203418)},
  {0x10, 188, 16, 18, 10, {0, 0, 0, 0}, 983143, -1, 0, static_cast<ControlHandler>(callback_02203370)},
  {0x10, 150, 16, 18, 10, {3, 0, 0, 0}, 983142, -1, 0, static_cast<ControlHandler>(callback_02203338)},
  {0x10, 142, 16, 10, 10, {257, 0, 0, 0}, 983040, 228, 0, static_cast<ControlHandler>(callback_02203388)},
  {0x10, 163, 16, 10, 10, {259, 0, 0, 0}, 983041, 229, 0, static_cast<ControlHandler>(callback_022036b0)},
  {0x10, 184, 16, 10, 10, {261, 0, 0, 0}, 983042, 230, 0, static_cast<ControlHandler>(callback_02203790)},
  {0x10, 205, 16, 10, 10, {263, 0, 0, 0}, 983043, 231, 0, static_cast<ControlHandler>(callback_022034d0)},
  {0x10, 226, 16, 10, 10, {265, 0, 0, 0}, 983044, 232, 0, static_cast<ControlHandler>(callback_022034c8)},
  {0x10, 15, 94, 10, 10, {309, 0, 0, 0}, 983098, -1, 0, static_cast<ControlHandler>(callback_022033e0)},
  {0x10, 15, 119, 10, 10, {311, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_022033d8)},
  {0x10, 15, 144, 10, 10, {323, 0, 0, 0}, 983099, 102, 0, static_cast<ControlHandler>(callback_02203360)},
  {0x10, 7, 16, 7, 8, {193, 0, 0, 0}, 983123, -1, 0, static_cast<ControlHandler>(callback_02203320)},
  {0x10, 249, 16, 7, 8, {195, 0, 0, 0}, 983123, -1, 0, static_cast<ControlHandler>(callback_02203400)},
  {0x10, 15, 69, 10, 10, {234, 0, 0, 0}, 983086, 5, 0, static_cast<ControlHandler>(callback_02203340)},
  {0x10, 241, 121, 10, 10, {350, 352, 0, 0}, 983102, 114, 0, static_cast<ControlHandler>(callback_02203378)},
  {0x10, 241, 121, 10, 10, {354, 356, 0, 0}, 983149, 114, 0, static_cast<ControlHandler>(callback_02203368)},
  {0x10, 15, 94, 10, 10, {243, 245, 0, 0}, 983203, 183, 0, static_cast<ControlHandler>(callback_022033e8)},
  {0x10, 240, 152, 10, 10, {211, 0, 0, 0}, 983205, -1, 0, static_cast<ControlHandler>(callback_02203328)},
  {0x10, 240, 57, 11, 6, {203, 0, 0, 0}, 983208, -1, 0, static_cast<ControlHandler>(callback_02203798)},
  {0x10, 240, 91, 11, 6, {207, 0, 0, 0}, 983213, -1, 0, static_cast<ControlHandler>(callback_022037a8)},
  {0x10, 128, 33, 13, 7, {358, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02203330), static_cast<ControlHandler>(callback_022037e0), static_cast<ControlHandler>(callback_02203928), static_cast<ControlHandler>(callback_02203920)},
  {0x10, 128, 159, 13, 7, {360, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02203918), static_cast<ControlHandler>(callback_02203910), static_cast<ControlHandler>(callback_02203908), static_cast<ControlHandler>(callback_02203900)},
  {0x10, 32, 96, 7, 13, {362, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_022038f8), static_cast<ControlHandler>(callback_022038f0), static_cast<ControlHandler>(callback_022038e8), static_cast<ControlHandler>(callback_022038e0)},
  {0x10, 224, 96, 7, 13, {364, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_022038d8), static_cast<ControlHandler>(callback_022038d0), static_cast<ControlHandler>(callback_022038c8), static_cast<ControlHandler>(callback_022038c0)},
}; }
#pragma section TABLE_02204ea4 end

#pragma define_section TABLE_02204a24 ".wwdata.02204a24" abs32 RW
#pragma section TABLE_02204a24 begin
extern "C" { const LayoutRecord data_ov017_02204a24[] = {
  {0x10, 216, 38, 0, 0, {135, 0, 0, 0}, -1, -1, 0},
  {0x10, 216, 38, 0, 0, {132, 0, 0, 0}, -1, -1, 0},
  {0x10, 196, 56, 0, 0, {63, 0, 0, 0}, -1, -1, 0},
  {0x10, 178, 67, 0, 0, {228, 0, 0, 0}, -1, -1, 0},
  {0x10, 196, 67, 0, 0, {224, 0, 0, 0}, -1, -1, 0},
  {0x10, 185, 84, 9, 9, {366, 368, 0, 0}, 983107, -1, 0, static_cast<ControlHandler>(callback_022038b0)},
  {0x10, 207, 84, 9, 9, {369, 371, 0, 0}, 983115, -1, 0, static_cast<ControlHandler>(callback_022038a8)},
  {0x10, 196, 105, 20, 9, {372, 0, 0, 0}, 983114, -1, 0, static_cast<ControlHandler>(callback_022038a0)},
  {0x10, 185, 130, 9, 9, {374, 377, 0, 0}, 983109, 5, 0, static_cast<ControlHandler>(callback_02203898)},
  {0x10, 207, 130, 9, 8, {383, 0, 0, 0}, 983122, -1, 0, static_cast<ControlHandler>(callback_02203890)},
  {0x10, 185, 152, 9, 9, {379, 381, 0, 0}, 983112, 5, 0, static_cast<ControlHandler>(callback_02203888)},
  {0x10, 207, 152, 9, 9, {398, 400, 0, 0}, 983117, 5, 0, static_cast<ControlHandler>(callback_02203880)},
  {0x10, 178, 56, 8, 8, {197, 0, 0, 0}, 983120, 170, 0, static_cast<ControlHandler>(callback_02203878)},
  {0x10, 214, 56, 8, 8, {200, 0, 0, 0}, 983121, 171, 0, static_cast<ControlHandler>(callback_02203870)},
  {0x10, 96, 42, 12, 12, {424, 0, 0, 0}, 983121, -1, 0, static_cast<ControlHandler>(callback_02203868), static_cast<ControlHandler>(callback_02203860), static_cast<ControlHandler>(callback_02203858), static_cast<ControlHandler>(callback_02203850)},
  {0x10, 96, 150, 12, 12, {427, 0, 0, 0}, 983121, -1, 0, static_cast<ControlHandler>(callback_02203848), static_cast<ControlHandler>(callback_02203840), static_cast<ControlHandler>(callback_02203838), static_cast<ControlHandler>(callback_02203830)},
  {0x10, 42, 96, 12, 12, {430, 0, 0, 0}, 983121, -1, 0, static_cast<ControlHandler>(callback_02203828), static_cast<ControlHandler>(callback_02203820), static_cast<ControlHandler>(callback_02203818), static_cast<ControlHandler>(callback_02203810)},
  {0x10, 150, 96, 12, 12, {433, 0, 0, 0}, 983121, -1, 0, static_cast<ControlHandler>(callback_02203808), static_cast<ControlHandler>(callback_02203800), static_cast<ControlHandler>(callback_022037f8), static_cast<ControlHandler>(callback_022037f0)},
}; }
#pragma section TABLE_02204a24 end

#pragma define_section TABLE_02203fac ".wwdata.02203fac" abs32 RW
#pragma section TABLE_02203fac begin
extern "C" { const LayoutRecord data_ov017_02203fac[] = {
  {0x10, 96, 96, 21, 11, {267, 0, 0, 0}, 983059, 154, 0, static_cast<ControlHandler>(callback_022037d0)},
  {0x10, 160, 96, 21, 11, {269, 0, 0, 0}, 983062, 155, 0, static_cast<ControlHandler>(callback_022037c8)},
  {0x10, 128, 104, 0, 0, {71, 0, 0, 0}, 0, 0, 0},
}; }
#pragma section TABLE_02203fac end

#pragma define_section TABLE_02204664 ".wwdata.02204664" abs32 RW
#pragma section TABLE_02204664 begin
extern "C" { const LayoutRecord data_ov017_02204664[] = {
  {0x10, 67, 83, 8, 8, {336, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_022037b8)},
  {0x10, 87, 83, 8, 8, {337, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_022037b0)},
  {0x10, 107, 83, 8, 8, {338, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_02203710)},
  {0x10, 127, 83, 8, 8, {339, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_02203720)},
  {0x10, 147, 83, 8, 8, {340, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_022034c0)},
  {0x10, 167, 83, 8, 8, {341, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_02203428)},
  {0x10, 187, 83, 8, 8, {342, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_02203460)},
  {0x10, 67, 103, 8, 8, {343, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_022034b8)},
  {0x10, 87, 103, 8, 8, {344, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_022033b8)},
  {0x10, 107, 103, 8, 8, {345, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_02203548)},
  {0x10, 127, 103, 8, 8, {346, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_02203738)},
  {0x10, 147, 103, 8, 8, {347, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_022033b0)},
  {0x10, 167, 103, 8, 8, {348, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_022033a0)},
  {0x10, 187, 103, 8, 8, {349, 0, 0, 0}, -1, 97, 0, static_cast<ControlHandler>(callback_022033a8)},
  {0x10, 67, 83, 0, 0, {107, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02204664 end

#pragma define_section TABLE_02204424 ".wwdata.02204424" abs32 RW
#pragma section TABLE_02204424 begin
extern "C" { const LayoutRecord data_ov017_02204424[] = {
  {0x10, 68, 120, 8, 8, {415, 0, 0, 0}, 983065, 100, 0, static_cast<ControlHandler>(callback_022036c0)},
  {0x10, 92, 120, 8, 8, {416, 0, 0, 0}, 983066, 100, 0, static_cast<ControlHandler>(callback_02203770)},
  {0x10, 116, 120, 8, 8, {417, 0, 0, 0}, 983067, 100, 0, static_cast<ControlHandler>(callback_02203528)},
  {0x10, 140, 120, 8, 8, {418, 0, 0, 0}, 983068, 100, 0, static_cast<ControlHandler>(callback_02203758)},
  {0x10, 164, 120, 8, 8, {419, 0, 0, 0}, 983069, 100, 0, static_cast<ControlHandler>(callback_022034d8)},
  {0x10, 188, 120, 8, 8, {420, 0, 0, 0}, 983070, 100, 0, static_cast<ControlHandler>(callback_02203780)},
  {0x10, 80, 120, 0, 0, {109, 0, 0, 0}, -1, -1, 0},
  {0x10, 209, 95, 0, 0, {423, 0, 0, 0}, -1, -1, 0},
  {0x10, 48, 80, 0, 0, {422, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02204424 end

#pragma define_section TABLE_02204264 ".wwdata.02204264" abs32 RW
#pragma section TABLE_02204264 begin
extern "C" { const LayoutRecord data_ov017_02204264[] = {
  {0x10, 80, 111, 8, 8, {410, 0, 0, 0}, 983079, 90, 0, static_cast<ControlHandler>(callback_02203788)},
  {0x10, 104, 111, 8, 8, {411, 0, 0, 0}, 983080, 91, 0, static_cast<ControlHandler>(callback_02203538)},
  {0x10, 128, 111, 8, 8, {412, 0, 0, 0}, 983081, 92, 0, static_cast<ControlHandler>(callback_022036f8)},
  {0x10, 152, 111, 8, 8, {413, 0, 0, 0}, 983082, 93, 0, static_cast<ControlHandler>(callback_022036d8)},
  {0x10, 176, 111, 8, 8, {414, 0, 0, 0}, 983083, 94, 0, static_cast<ControlHandler>(callback_022036f0)},
  {0x10, 80, 111, 0, 0, {109, 0, 0, 0}, -1, -1, 0},
  {0x10, 128, 79, 0, 0, {407, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_02204264 end

#pragma define_section TABLE_022056a4 ".wwdata.022056a4" abs32 RW
#pragma section TABLE_022056a4 begin
extern "C" { const LayoutRecord data_ov017_022056a4[] = {
  {0x10, 88, 61, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 0, 0, {158, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 0, 0, {159, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 0, 0, {160, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 61, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 61, 0, 0, {158, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 61, 0, 0, {159, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 61, 0, 0, {160, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 141, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 141, 0, 0, {158, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 141, 0, 0, {159, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 141, 0, 0, {160, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 141, 0, 0, {157, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 141, 0, 0, {158, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 141, 0, 0, {159, 0, 0, 0}, -1, -1, 0},
  {0x10, 169, 141, 0, 0, {160, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 61, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 61, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 141, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 141, 0, 0, {102, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 37, 32, {122, 403, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_022033f0)},
  {0x10, 169, 61, 37, 32, {122, 403, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02203708)},
  {0x10, 88, 141, 37, 32, {122, 403, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02203748)},
  {0x10, 169, 141, 37, 32, {122, 403, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02203750)},
  {0x10, 93, 61, 0, 0, {153, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 61, 0, 0, {154, 0, 0, 0}, -1, -1, 0},
  {0x10, 93, 141, 0, 0, {155, 0, 0, 0}, -1, -1, 0},
  {0x10, 174, 141, 0, 0, {156, 0, 0, 0}, -1, -1, 0},
  {0x10, 92, 101, 0, 0, {131, 0, 0, 0}, -1, -1, 0},
  {0x10, 173, 101, 0, 0, {132, 0, 0, 0}, -1, -1, 0},
  {0x10, 92, 181, 0, 0, {133, 0, 0, 0}, -1, -1, 0},
  {0x10, 173, 181, 0, 0, {134, 0, 0, 0}, -1, -1, 0},
  {0x10, 88, 61, 0, 0, {113, 109, 0, 0}, -1, -1, 0},
  {0x10, 234, 181, 18, 8, {0, 0, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022036d0)},
  {0x10, 22, 181, 18, 8, {3, 6, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_022034e0)},
  {0x20, 240, 60, 0, 0, {135, 0, 0, 0}, -1, -1, 0},
  {0x20, 224, 60, 0, 0, {133, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_022056a4 end
