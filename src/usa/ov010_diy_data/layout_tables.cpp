/* The layout tables of overlay 10 whose handlers its static initializer
 * (__sinit_ov010_021e0b68) fills in: each record places one sprite and names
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
  void LeaveDiyData();
  void MarkAllMedalsMessageShown();
  void PressDiyDataBack();
  void SelectMedal();
  void ShowMedalDetails();
  void ShowNextMedalPage();
  void ShowPreviousMedalPage();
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
static const SceneHandler onSelectMedal = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_2 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_120 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_119 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_118 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_117 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_116 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_115 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_114 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_113 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_112 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_111 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_110 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_109 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_108 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_107 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_106 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_105 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_104 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_103 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_102 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_101 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_100 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_99 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_98 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_97 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_96 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_95 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_94 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_93 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_92 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_91 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_90 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_89 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_88 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_87 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_86 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_85 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_84 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_83 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_82 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_81 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_80 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_79 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_78 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_77 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_76 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_75 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_74 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_73 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_72 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_71 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_70 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_69 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_68 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_67 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_66 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_65 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_64 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_63 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_62 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_61 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_60 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_59 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_58 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_57 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_56 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_55 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_54 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_53 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_52 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_51 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_50 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_49 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_48 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_47 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_46 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_45 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_44 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_43 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_42 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_41 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_40 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_39 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_38 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_37 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_36 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_35 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_34 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_33 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_32 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_31 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_30 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_29 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_28 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_27 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_26 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_25 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_24 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_23 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_22 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_21 = &Scene::SelectMedal;
static const SceneHandler onShowPreviousMedalPage = &Scene::ShowPreviousMedalPage;
static const SceneHandler onShowNextMedalPage = &Scene::ShowNextMedalPage;
static const SceneHandler onPressDiyDataBack = &Scene::PressDiyDataBack;
static const SceneHandler onSelectMedal_20 = &Scene::SelectMedal;
static const SceneHandler onMarkAllMedalsMessageShown = &Scene::MarkAllMedalsMessageShown;
static const SceneHandler onShowMedalDetails = &Scene::ShowMedalDetails;
static const SceneHandler onLeaveDiyData = &Scene::LeaveDiyData;
static const SceneHandler onSelectMedal_19 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_18 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_17 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_16 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_15 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_14 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_13 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_12 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_11 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_10 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_9 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_8 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_7 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_6 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_5 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_4 = &Scene::SelectMedal;
static const SceneHandler onSelectMedal_3 = &Scene::SelectMedal;
#pragma force_active reset

#pragma define_section TABLE_021e2190 ".wwdata.021e2190" abs32 RW
#pragma section TABLE_021e2190 begin
extern "C" { const LayoutRecord data_ov010_021e2190[] = {
  {0x10, 27, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_65)},
  {0x10, 55, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_20)},
  {0x10, 83, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_8)},
  {0x10, 111, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_16)},
  {0x10, 139, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_9)},
  {0x10, 167, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_7)},
  {0x10, 195, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_12)},
  {0x10, 223, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_15)},
  {0x10, 41, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_6)},
  {0x10, 69, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_13)},
  {0x10, 97, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_10)},
  {0x10, 125, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_14)},
  {0x10, 153, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_21)},
  {0x10, 181, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_11)},
  {0x10, 209, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_5)},
  {0x10, 27, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_3)},
  {0x10, 55, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_53)},
  {0x10, 83, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_4)},
  {0x10, 111, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal)},
  {0x10, 139, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_68)},
  {0x10, 167, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_120)},
  {0x10, 195, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_119)},
  {0x10, 223, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_118)},
  {0x10, 41, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_117)},
  {0x10, 69, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_116)},
  {0x10, 97, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_115)},
  {0x10, 125, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_114)},
  {0x10, 153, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_113)},
  {0x10, 181, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_112)},
  {0x10, 209, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_111)},
  {0x10, 283, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_110)},
  {0x10, 311, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_109)},
  {0x10, 339, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_108)},
  {0x10, 367, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_107)},
  {0x10, 395, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_106)},
  {0x10, 423, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_105)},
  {0x10, 451, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_104)},
  {0x10, 479, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_103)},
  {0x10, 297, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_102)},
  {0x10, 325, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_101)},
  {0x10, 353, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_100)},
  {0x10, 381, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_99)},
  {0x10, 409, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_98)},
  {0x10, 437, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_97)},
  {0x10, 465, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_96)},
  {0x10, 283, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_95)},
  {0x10, 311, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_94)},
  {0x10, 339, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_93)},
  {0x10, 367, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_92)},
  {0x10, 395, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_91)},
  {0x10, 423, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_90)},
  {0x10, 451, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_89)},
  {0x10, 479, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_88)},
  {0x10, 297, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_87)},
  {0x10, 325, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_86)},
  {0x10, 353, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_85)},
  {0x10, 381, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_84)},
  {0x10, 409, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_83)},
  {0x10, 437, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_82)},
  {0x10, 465, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_81)},
  {0x10, 539, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_80)},
  {0x10, 567, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_79)},
  {0x10, 595, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_78)},
  {0x10, 623, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_77)},
  {0x10, 651, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_76)},
  {0x10, 679, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_75)},
  {0x10, 707, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_74)},
  {0x10, 735, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_73)},
  {0x10, 553, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_72)},
  {0x10, 581, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_71)},
  {0x10, 609, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_70)},
  {0x10, 637, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_69)},
  {0x10, 665, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_29)},
  {0x10, 693, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_67)},
  {0x10, 721, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_66)},
  {0x10, 539, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_19)},
  {0x10, 567, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_18)},
  {0x10, 595, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_64)},
  {0x10, 623, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_63)},
  {0x10, 651, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_62)},
  {0x10, 679, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_61)},
  {0x10, 707, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_60)},
  {0x10, 735, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_59)},
  {0x10, 553, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_58)},
  {0x10, 581, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_57)},
  {0x10, 609, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_56)},
  {0x10, 637, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_55)},
  {0x10, 665, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_54)},
  {0x10, 693, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_2)},
  {0x10, 721, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_52)},
  {0x10, 795, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_51)},
  {0x10, 823, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_50)},
  {0x10, 851, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_49)},
  {0x10, 879, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_48)},
  {0x10, 907, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_47)},
  {0x10, 935, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_46)},
  {0x10, 963, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_45)},
  {0x10, 991, 26, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_44)},
  {0x10, 809, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_43)},
  {0x10, 837, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_42)},
  {0x10, 865, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_41)},
  {0x10, 893, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_40)},
  {0x10, 921, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_39)},
  {0x10, 949, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_38)},
  {0x10, 977, 57, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_37)},
  {0x10, 795, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_36)},
  {0x10, 823, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_35)},
  {0x10, 851, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_34)},
  {0x10, 879, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_33)},
  {0x10, 907, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_32)},
  {0x10, 935, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_31)},
  {0x10, 963, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_30)},
  {0x10, 991, 88, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_17)},
  {0x10, 809, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_28)},
  {0x10, 837, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_27)},
  {0x10, 865, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_26)},
  {0x10, 893, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_25)},
  {0x10, 921, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_24)},
  {0x10, 949, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_23)},
  {0x10, 977, 119, 10, 16, {35, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onSelectMedal_22)},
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
#pragma section TABLE_021e2190 end

#pragma define_section TABLE_021e1ed8 ".wwdata.021e1ed8" abs32 RW
#pragma section TABLE_021e1ed8 begin
extern "C" { const LayoutRecord data_ov010_021e1ed8[] = {
  {0x10, 147, 172, 0, 0, {168, 0, 0, 0}, -1, -1, 0},
  {0x10, 104, 174, 8, 16, {32, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onShowPreviousMedalPage)},
  {0x10, 208, 174, 8, 16, {30, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(onShowNextMedalPage)},
}; }
#pragma section TABLE_021e1ed8 end

#pragma define_section TABLE_021e1d50 ".wwdata.021e1d50" abs32 RW
#pragma section TABLE_021e1d50 begin
extern "C" { const LayoutRecord data_ov010_021e1d50[] = {
  {0x10, 32, 177, 32, 16, {6, 0, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(onPressDiyDataBack)},
  {0x10, 128, 96, 0, 0, {172, 0, 0, 0}, -1, -1, 0},
}; }
#pragma section TABLE_021e1d50 end
