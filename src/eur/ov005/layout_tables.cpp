/* The layout tables of overlay 5 whose handlers its static initializer
 * (__sinit_ov005_02205984) fills in: each record places one sprite and names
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
  void method_02008e8c();
  void method_021e4cac();
  void method_021e4d5c();
  void method_021e4f60();
  void method_021e4f70();
  void method_021e5048();
  void method_021e516c();
  void method_021e521c();
  void method_021e52dc();
  void method_021e54ec();
  void method_021e5810();
  void method_021e5828();
  void method_021e5840();
  void method_021e5858();
  void method_021e5924();
  void method_021e5970();
  void method_021e5af0();
  void method_021e5b64();
  void method_021e5c14();
  void method_021e5d34();
  void method_021e5d90();
  void method_021e5de4();
  void method_021e5e38();
  void method_021e5e98();
  void method_021e5ecc();
  void method_021e5f30();
  void method_021e604c();
  void method_021e6050();
  void method_021e60bc();
  void method_021e60dc();
  void method_021e6238();
  void method_021e6258();
  void method_021e6270();
  void method_021e62c4();
  void method_021e6324();
  void method_021e6384();
  void method_021e6388();
  void method_021e63c8();
  void method_021e6444();
  void method_021e6488();
  void method_021e6804();
  void method_021e6974();
  void method_021e698c();
  void method_021e6a64();
  void method_021e6ab8();
  void method_021e6ad0();
  void method_021e6b74();
  void method_021e6b84();
  void method_021e6b94();
  void method_021e6be0();
  void method_021e6bfc();
  void method_021e6c38();
  void method_021e6ec8();
  void method_021e7010();
  void method_021e70e0();
  void method_021e70f0();
  void method_021e7100();
  void method_021e7160();
  void method_021e719c();
  void method_021e71e4();
  void method_021e72e8();
  void method_021e7438();
  void method_021e7448();
  void method_021e7458();
  void method_021e7514();
  void method_021e7568();
  void method_021e760c();
  void method_021e7b84();
  void method_021e7bf8();
  void method_021e7cc0();
  void method_021e7d38();
  void method_021e7de8();
  void method_021e7eac();
  void method_021e7f9c();
  void method_021e7ff8();
  void method_021e8028();
  void method_021e8178();
  void method_021e81b0();
  void method_021e8218();
  void method_021e825c();
  void method_021e82a0();
  void method_021e83c0();
  void method_021e83cc();
  void method_021e8438();
  void method_021e84e0();
  void method_021e852c();
  void method_021e8568();
  void method_021e856c();
  void method_021e8584();
  void method_021e8780();
  void method_021e8834();
  void method_021e8878();
  void method_021e8884();
  void method_021e88dc();
  void method_021e8900();
  void method_021e8a20();
  void method_021e8ab4();
  void method_021e8b48();
  void method_021e8b7c();
  void method_021e8bc4();
  void method_021e8cf8();
  void method_021e8cfc();
  void method_021e8eb0();
  void method_021e8f18();
  void method_021e8f5c();
  void method_021e8f8c();
  void method_021e9074();
  void method_021e9144();
  void method_021e91c4();
  void method_021e9268();
  void method_021e9280();
  void method_021e92dc();
  void method_021e92f4();
  void method_021e947c();
  void method_021e9494();
  void method_021e94ac();
  void method_021e9558();
  void method_021e9570();
  void method_021e95a0();
  void method_021e9654();
  void method_021e96d8();
  void method_021e9714();
  void method_021e9850();
  void method_021e98b8();
  void method_021e98f8();
  void method_021e99a4();
  void method_021e99e0();
  void method_021e9a48();
  void method_021e9ab4();
  void method_021e9b90();
  void method_021e9bc4();
  void method_021e9c28();
  void method_021e9cb8();
  void method_021e9cec();
  void method_021e9d34();
  void method_021e9d78();
  void method_021e9d90();
  void method_021e9db0();
  void method_021e9eb0();
  void method_021e9fb8();
  void method_021ea00c();
  void method_021ea084();
  void method_021ea0ec();
  void method_021ea12c();
  void method_021ea16c();
  void method_021ea17c();
  void method_021ea194();
  void method_021ea1c0();
  void method_021ea248();
  void method_021ea27c();
  void method_021ea494();
  void method_021ea4c8();
  void method_021ea524();
  void method_021ea57c();
  void method_021ea58c();
  void method_021ea614();
  void method_021ea650();
  void method_021ea6d8();
  void method_021ea78c();
  void method_021ea87c();
  void method_021ea964();
  void method_021ea9ac();
  void method_021eaa10();
  void method_021eaaac();
  void method_021eab30();
  void method_021eabb8();
  void method_021eacf4();
  void method_021ead84();
  void method_021eaf44();
  void method_021eaf84();
  void method_021eafb0();
  void method_021eafec();
  void method_021eb114();
  void method_021eb328();
  void method_021eb348();
  void method_021eb360();
  void method_021eb378();
  void method_021eb390();
  void method_021eb3a8();
  void method_021eb4c4();
  void method_021eb5b8();
  void method_021eb624();
  void method_021eb64c();
  void method_021eb670();
  void method_021eb880();
  void method_021eb8fc();
  void method_021eb944();
  void method_021eba68();
  void method_021ebacc();
  void method_021ebb4c();
  void method_021ebbc0();
  void method_021ebc6c();
  void method_021ebd20();
  void method_021ebde0();
  void method_021ebe80();
  void method_021ec094();
  void method_021ec14c();
  void method_021ec270();
  void method_021ec338();
  void method_021ec358();
  void method_021ec378();
  void method_021ec4c4();
  void method_021ec530();
  void method_021ec578();
  void method_021ec5c0();
  void method_021ec5e8();
  void method_021ec818();
  void method_021ec868();
  void method_021ec8d0();
  void method_021ec918();
  void method_021ec960();
  void method_021ec9c4();
  void method_021eca28();
  void method_021ecb7c();
  void method_021ecc18();
  void method_021ecc4c();
  void method_021ecddc();
  void method_021ecf0c();
  void method_021ecf78();
  void method_021ed0d0();
  void method_021ed120();
  void method_021ed6b4();
  void method_021ed704();
  void method_021ed74c();
  void method_021ed780();
  void method_021eda84();
  void method_021edad8();
  void method_021edaf8();
  void method_021edb18();
  void method_021edb5c();
  void method_021edcf0();
  void method_021ede40();
  void method_021ee01c();
  void method_021ee0c8();
  void method_021ee1d8();
  void method_021ee408();
  void method_021ee414();
  void method_021ee424();
  void method_021ee434();
  void method_021ee444();
  void method_021ee588();
  void method_021ef098();
  void method_021ef150();
  void method_021ef1d8();
  void method_021ef224();
  void method_021ef268();
  void method_021ef2ec();
  void method_021ef3bc();
  void method_021ef4a4();
  void method_021ef4c4();
  void method_021ef5c0();
  void method_021ef65c();
  void method_021ef6ac();
  void method_021ef73c();
  void method_021ef7ec();
  void method_021efa4c();
  void method_021efaa8();
  void method_021efaf4();
  void method_021efb1c();
  void method_021efb68();
  void method_021efbb0();
  void method_021efce8();
  void method_021efdd8();
  void method_021efe0c();
  void method_021efe18();
  void method_021efe24();
  void method_021efec8();
  void method_021eff6c();
  void method_021effe4();
  void method_021f006c();
  void method_021f0214();
  void method_021f02a8();
  void method_021f02c8();
  void method_021f0448();
  void method_021f0458();
  void method_021f0608();
  void method_021f06c4();
  void method_021f1e00();
  void method_021f23dc();
  void method_021f2450();
  void method_021f2498();
  void method_021f24e0();
  void method_021f251c();
  void method_021f2558();
  void method_021f261c();
  void method_021f26f0();
  void method_021f2784();
  void method_021f27d4();
  void method_021f281c();
  void method_021f2858();
  void method_021f2a38();
  void method_021f2b10();
  void method_021f2b5c();
  void method_021f2ba8();
  void method_021f2bf0();
  void method_021f2c24();
  void method_021f2c88();
  void method_021f2d9c();
  void method_021f2e84();
  void method_021f3130();
  void method_021f3140();
  void method_021f3150();
  void method_021f31a4();
  void method_021f31d4();
  void method_021f3290();
  void method_021f337c();
  void method_021f33ac();
  void method_021f33dc();
  void method_021f340c();
  void method_021f3570();
  void method_021f35fc();
  void method_021f3660();
  void method_021f3724();
  void method_021f3824();
  void method_021f385c();
  void method_021f398c();
  void method_021f399c();
  void method_021f39ac();
  void method_021f3c98();
  void method_021f3e9c();
  void method_021f44d4();
  void method_021f44e0();
  void method_021f45bc();
  void method_021f465c();
  void method_021f4674();
  void method_021f468c();
  void method_021f46a4();
  void method_021f4804();
  void method_021f48d8();
  void method_021f4a08();
  void method_021f4ae0();
  void method_021f4cf4();
  void method_021f4dac();
  void method_021f4dfc();
  void method_021f653c();
  void method_021f710c();
  void method_021f7164();
  void method_021f71b0();
  void method_021f7220();
  void method_021f7254();
  void method_021f72b8();
  void method_021f75dc();
  void method_021f7688();
  void method_021f7740();
  void method_021f77c0();
  void method_021f78d4();
  void method_021f7930();
  void method_021f797c();
  void method_021f799c();
  void method_021f79e8();
  void method_021f7a00();
  void method_021f7ac0();
  void method_021f7ae0();
  void method_021f7b00();
  void method_021f7b98();
  void method_021f7be4();
  void method_021f7c18();
  void method_021f7ec4();
  void method_021f7f10();
  void method_021f7f44();
  void method_021f8014();
  void method_021f82a4();
  void method_021f833c();
  void method_021f8398();
  void method_021f8428();
  void method_021f84c0();
  void method_021f851c();
  void method_021f8528();
  void method_021f866c();
  void method_021f87f0();
  void method_021f891c();
  void method_021f8a18();
  void method_021f8ac8();
  void method_021f8b24();
  void method_021f91c0();
  void method_021f91e4();
  void method_021f9268();
  void method_021f9308();
  void method_021f93b0();
  void method_021f9450();
  void method_021f94f0();
  void method_021f9840();
  void method_021f9914();
  void method_021f99a8();
  void method_021f9e00();
  void method_021f9e74();
  void method_021f9f8c();
  void method_021fa048();
  void method_021fa380();
  void method_021fa3e0();
  void method_021fa6f8();
  void method_021fa70c();
  void method_021fa71c();
  void method_021fa75c();
  void method_021fa8ac();
  void method_021fa8ec();
  void method_021fa9b8();
  void method_021faa34();
  void method_021fab34();
  void method_021faba4();
  void method_021faeac();
  void method_021faf88();
  void method_021fafe8();
  void method_021fb270();
  void method_021fb2d0();
  void method_021fb320();
  void method_021fb3a4();
  void method_021fb594();
  void method_021fb5e0();
  void method_021fb648();
  void method_021fb6bc();
  void method_021fb704();
  void method_021fb780();
  void method_021fc664();
  void method_021fc98c();
  void method_021fc99c();
  void method_021fc9ac();
  void method_021fcd5c();
  void method_021fce1c();
  void method_021fce8c();
  void method_021fcf40();
  void method_021fd41c();
  void method_021fd5ac();
  void method_021fd690();
  void method_021fd758();
  void method_021fd85c();
  void method_021fdbc4();
  void method_021fe3d0();
  void method_021fe47c();
  void method_021fe4b8();
  void method_021fe4bc();
  void method_021fe5e4();
  void method_021fe754();
  void method_021fe850();
  void method_021feb54();
  void method_021fed28();
  void method_021fedbc();
  void method_021fedf8();
  void method_021fee3c();
  void method_021fee90();
  void method_021feed0();
  void method_021fef5c();
  void method_021ff05c();
  void method_021ff1b0();
  void method_021ff2d0();
  void method_021ff448();
  void method_021ff4c4();
  void method_021ff5c0();
  void method_021ff714();
  void method_021ff7a8();
  void method_021ff834();
  void method_021ff928();
  void method_021ff974();
  void method_021ffa58();
  void method_021ffa98();
  void method_021ffb28();
  void method_021ffdc4();
  void method_021ffffc();
  void method_022010c0();
  void method_02201188();
  void method_02201b54();
  void method_02202144();
  void method_02202254();
  void method_022022b0();
  void method_0220230c();
  void method_02202368();
  void method_022023b0();
  void method_02202aac();
  void method_02202b78();
  void method_022032c0();
  void method_022035c4();
  void method_0220447c();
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
static const SceneHandler callback_02206370 = &Scene::method_021fee3c;
static const SceneHandler callback_02206358 = &Scene::method_021ec960;
static const SceneHandler callback_02206350 = &Scene::method_021eb390;
static const SceneHandler callback_02206380 = &Scene::method_021e9494;
static const SceneHandler callback_02206378 = &Scene::method_022010c0;
static const SceneHandler callback_02206330 = &Scene::method_021ffa58;
static const SceneHandler callback_02206340 = &Scene::method_021ffb28;
static const SceneHandler callback_02206348 = &Scene::method_021e6384;
static const SceneHandler callback_02206360 = &Scene::method_021e6384;
static const SceneHandler callback_02206368 = &Scene::method_021ec918;
static const SceneHandler callback_02206338 = &Scene::method_021fee3c;
static const unsigned callback_02206320[2] = {0x0, 0x8};
static const unsigned callback_02206328[2] = {0x1, 0x1};
static const SceneHandler callback_022077a8 = &Scene::method_021f8528;
static const SceneHandler callback_022077a0 = &Scene::method_02202b78;
static const SceneHandler callback_02207798 = &Scene::method_021ff928;
static const SceneHandler callback_02207790 = &Scene::method_021f7b98;
static const SceneHandler callback_02207788 = &Scene::method_021ea194;
static const SceneHandler callback_02207780 = &Scene::method_021ea12c;
static const SceneHandler callback_02207778 = &Scene::method_021f71b0;
static const SceneHandler callback_02207770 = &Scene::method_021efaa8;
static const SceneHandler callback_02207768 = &Scene::method_021fb594;
static const SceneHandler callback_02207760 = &Scene::method_021efaf4;
static const SceneHandler callback_02207758 = &Scene::method_021ea0ec;
static const SceneHandler callback_02207750 = &Scene::method_021ea084;
static const SceneHandler callback_02207748 = &Scene::method_021ffdc4;
static const SceneHandler callback_02207740 = &Scene::method_021ee1d8;
static const SceneHandler callback_02207738 = &Scene::method_021f7ae0;
static const SceneHandler callback_02207730 = &Scene::method_021ea00c;
static const SceneHandler callback_02207728 = &Scene::method_021ea16c;
static const SceneHandler callback_02207720 = &Scene::method_021f7ac0;
static const SceneHandler callback_02207718 = &Scene::method_021f8528;
static const SceneHandler callback_02207710 = &Scene::method_021efe0c;
static const SceneHandler callback_02207708 = &Scene::method_021fb648;
static const SceneHandler callback_02207700 = &Scene::method_021efe18;
static const SceneHandler callback_022076f8 = &Scene::method_021e9fb8;
static const SceneHandler callback_022076f0 = &Scene::method_021efce8;
static const SceneHandler callback_022076e8 = &Scene::method_021efe24;
static const SceneHandler callback_022076e0 = &Scene::method_021fb704;
static const SceneHandler callback_022076d8 = &Scene::method_021ede40;
static const SceneHandler callback_022076d0 = &Scene::method_021fb780;
static const SceneHandler callback_022076c8 = &Scene::method_021ee01c;
static const SceneHandler callback_022076c0 = &Scene::method_021ea17c;
static const SceneHandler callback_022076b8 = &Scene::method_021fb704;
static const SceneHandler callback_022076b0 = &Scene::method_021fee3c;
static const SceneHandler callback_022076a8 = &Scene::method_021f7f44;
static const SceneHandler callback_022076a0 = &Scene::method_021f02c8;
static const SceneHandler callback_02207698 = &Scene::method_021fed28;
static const SceneHandler callback_02207690 = &Scene::method_021eff6c;
static const SceneHandler callback_02207688 = &Scene::method_021fb780;
static const SceneHandler callback_02207680 = &Scene::method_021e9eb0;
static const SceneHandler callback_02207678 = &Scene::method_021ee414;
static const SceneHandler callback_02207670 = &Scene::method_021f006c;
static const SceneHandler callback_02207668 = &Scene::method_021ea1c0;
static const SceneHandler callback_02207660 = &Scene::method_021f3c98;
static const SceneHandler callback_02207658 = &Scene::method_021fc664;
static const SceneHandler callback_02207650 = &Scene::method_021f02a8;
static const SceneHandler callback_02207648 = &Scene::method_02202b78;
static const SceneHandler callback_02207640 = &Scene::method_021e9d90;
static const SceneHandler callback_02207638 = &Scene::method_021e9db0;
static const SceneHandler callback_02207630 = &Scene::method_021f0458;
static const SceneHandler callback_02207628 = &Scene::method_021fc9ac;
static const SceneHandler callback_02207620 = &Scene::method_021ff974;
static const SceneHandler callback_02207618 = &Scene::method_021eb348;
static const SceneHandler callback_02207610 = &Scene::method_021f06c4;
static const SceneHandler callback_02207608 = &Scene::method_021fc98c;
static const SceneHandler callback_02207600 = &Scene::method_021f79e8;
static const SceneHandler callback_022075f8 = &Scene::method_022032c0;
static const SceneHandler callback_022075f0 = &Scene::method_021e9d34;
static const SceneHandler callback_022075e8 = &Scene::method_021e9cb8;
static const SceneHandler callback_022075e0 = &Scene::method_021f797c;
static const SceneHandler callback_022075d8 = &Scene::method_021f0608;
static const SceneHandler callback_022075d0 = &Scene::method_021e9c28;
static const SceneHandler callback_022075c8 = &Scene::method_021fcf40;
static const SceneHandler callback_022075c0 = &Scene::method_021e9cec;
static const SceneHandler callback_022075b8 = &Scene::method_021e5048;
static const SceneHandler callback_022075b0 = &Scene::method_021e947c;
static const SceneHandler callback_022075a8 = &Scene::method_021e4f70;
static const SceneHandler callback_022075a0 = &Scene::method_021ff834;
static const SceneHandler callback_02207598 = &Scene::method_021e4cac;
static const SceneHandler callback_02207590 = &Scene::method_021f7930;
static const SceneHandler callback_02207588 = &Scene::method_021fce1c;
static const SceneHandler callback_02207580 = &Scene::method_021e9bc4;
static const SceneHandler callback_02207578 = &Scene::method_021fce1c;
static const SceneHandler callback_02207570 = &Scene::method_021fedbc;
static const SceneHandler callback_02207568 = &Scene::method_021fdbc4;
static const SceneHandler callback_02207560 = &Scene::method_022035c4;
static const SceneHandler callback_02207558 = &Scene::method_02008e8c;
static const SceneHandler callback_02207550 = &Scene::method_021e4d5c;
static const SceneHandler callback_02207548 = &Scene::method_021e4f70;
static const SceneHandler callback_02207540 = &Scene::method_021e5048;
static const SceneHandler callback_02207538 = &Scene::method_021e521c;
static const SceneHandler callback_02207530 = &Scene::method_021e52dc;
static const SceneHandler callback_02207528 = &Scene::method_021e9d78;
static const SceneHandler callback_02207520 = &Scene::method_021f78d4;
static const SceneHandler callback_02207518 = &Scene::method_021e9ab4;
static const SceneHandler callback_02207510 = &Scene::method_021e9a48;
static const SceneHandler callback_02207508 = &Scene::method_021fee90;
static const SceneHandler callback_02207500 = &Scene::method_021f799c;
static const SceneHandler callback_022074f8 = &Scene::method_021e99e0;
static const SceneHandler callback_022074f0 = &Scene::method_021e9b90;
static const SceneHandler callback_022074e8 = &Scene::method_021f71b0;
static const SceneHandler callback_022074e0 = &Scene::method_021e99a4;
static const SceneHandler callback_022074d8 = &Scene::method_021e98f8;
static const SceneHandler callback_022074d0 = &Scene::method_021ff7a8;
static const SceneHandler callback_022074c8 = &Scene::method_021f23dc;
static const SceneHandler callback_022074c0 = &Scene::method_021f7740;
static const SceneHandler callback_022074b8 = &Scene::method_021e5924;
static const SceneHandler callback_022074b0 = &Scene::method_021e54ec;
static const SceneHandler callback_022074a8 = &Scene::method_021e60dc;
static const SceneHandler callback_022074a0 = &Scene::method_021e98b8;
static const SceneHandler callback_02207498 = &Scene::method_021e4f60;
static const SceneHandler callback_02207490 = &Scene::method_021e5970;
static const SceneHandler callback_02207488 = &Scene::method_021e5af0;
static const SceneHandler callback_02207480 = &Scene::method_021e5e98;
static const SceneHandler callback_02207478 = &Scene::method_021e5ecc;
static const SceneHandler callback_02207470 = &Scene::method_021e5b64;
static const SceneHandler callback_02207468 = &Scene::method_021e5c14;
static const SceneHandler callback_02207460 = &Scene::method_021e5b64;
static const SceneHandler callback_02207458 = &Scene::method_021e5d34;
static const SceneHandler callback_02207450 = &Scene::method_021e5b64;
static const SceneHandler callback_02207448 = &Scene::method_021e5d90;
static const SceneHandler callback_02207440 = &Scene::method_021e5de4;
static const SceneHandler callback_02207438 = &Scene::method_021e5e38;
static const SceneHandler callback_02207430 = &Scene::method_021e5f30;
static const SceneHandler callback_02207428 = &Scene::method_021e5ecc;
static const SceneHandler callback_02207420 = &Scene::method_021e9ab4;
static const SceneHandler callback_02207418 = &Scene::method_021e6050;
static const SceneHandler callback_02207410 = &Scene::method_021e92f4;
static const SceneHandler callback_02207408 = &Scene::method_021e6238;
static const SceneHandler callback_02207400 = &Scene::method_021feb54;
static const SceneHandler callback_022073f8 = &Scene::method_021e6258;
static const SceneHandler callback_022073f0 = &Scene::method_021e63c8;
static const SceneHandler callback_022073e8 = &Scene::method_021e60bc;
static const SceneHandler callback_022073e0 = &Scene::method_021f7688;
static const SceneHandler callback_022073d8 = &Scene::method_021e62c4;
static const SceneHandler callback_022073d0 = &Scene::method_021e6324;
static const SceneHandler callback_022073c8 = &Scene::method_021e6388;
static const SceneHandler callback_022073c0 = &Scene::method_021e6444;
static const SceneHandler callback_022073b8 = &Scene::method_021e6488;
static const SceneHandler callback_022073b0 = &Scene::method_021e698c;
static const SceneHandler callback_022073a8 = &Scene::method_021e9850;
static const SceneHandler callback_022073a0 = &Scene::method_021e9d78;
static const SceneHandler callback_02207398 = &Scene::method_021e6804;
static const SceneHandler callback_02207390 = &Scene::method_021e6a64;
static const SceneHandler callback_02207388 = &Scene::method_021e6ab8;
static const SceneHandler callback_02207380 = &Scene::method_021e6ad0;
static const SceneHandler callback_02207378 = &Scene::method_021e54ec;
static const SceneHandler callback_02207370 = &Scene::method_021e6bfc;
static const SceneHandler callback_02207368 = &Scene::method_021e6be0;
static const SceneHandler callback_02207360 = &Scene::method_021fee90;
static const SceneHandler callback_02207358 = &Scene::method_021e7100;
static const SceneHandler callback_02207350 = &Scene::method_021e71e4;
static const SceneHandler callback_02207348 = &Scene::method_021e7010;
static const SceneHandler callback_02207340 = &Scene::method_021e6ec8;
static const SceneHandler callback_02207338 = &Scene::method_021e719c;
static const SceneHandler callback_02207330 = &Scene::method_021e6488;
static const SceneHandler callback_02207328 = &Scene::method_021f77c0;
static const SceneHandler callback_02207320 = &Scene::method_021ea27c;
static const SceneHandler callback_02207318 = &Scene::method_021e70f0;
static const SceneHandler callback_02207310 = &Scene::method_021e72e8;
static const SceneHandler callback_02207308 = &Scene::method_021e7ff8;
static const SceneHandler callback_02207300 = &Scene::method_021e82a0;
static const SceneHandler callback_022072f8 = &Scene::method_021e7514;
static const SceneHandler callback_022072f0 = &Scene::method_021e7568;
static const SceneHandler callback_022072e8 = &Scene::method_021e760c;
static const SceneHandler callback_022072e0 = &Scene::method_021e9714;
static const SceneHandler callback_022072d8 = &Scene::method_021e8568;
static const SceneHandler callback_022072d0 = &Scene::method_021e7010;
static const SceneHandler callback_022072c8 = &Scene::method_021e83cc;
static const SceneHandler callback_022072c0 = &Scene::method_021e7b84;
static const SceneHandler callback_022072b8 = &Scene::method_021e81b0;
static const SceneHandler callback_022072b0 = &Scene::method_021e6c38;
static const SceneHandler callback_022072a8 = &Scene::method_021f75dc;
static const SceneHandler callback_022072a0 = &Scene::method_021e96d8;
static const SceneHandler callback_02207298 = &Scene::method_021e7d38;
static const SceneHandler callback_02207290 = &Scene::method_021e7de8;
static const SceneHandler callback_02207288 = &Scene::method_021e6384;
static const SceneHandler callback_02207280 = &Scene::method_021e7eac;
static const SceneHandler callback_02207278 = &Scene::method_021e7f9c;
static const SceneHandler callback_02207270 = &Scene::method_021e8028;
static const SceneHandler callback_02207268 = &Scene::method_021e8178;
static const SceneHandler callback_02207260 = &Scene::method_021e9654;
static const SceneHandler callback_02207258 = &Scene::method_021e825c;
static const SceneHandler callback_02207250 = &Scene::method_021e83c0;
static const SceneHandler callback_02207248 = &Scene::method_021e8438;
static const SceneHandler callback_02207240 = &Scene::method_021e84e0;
static const SceneHandler callback_02207238 = &Scene::method_021e852c;
static const SceneHandler callback_02207230 = &Scene::method_021e856c;
static const SceneHandler callback_02207228 = &Scene::method_021f8528;
static const SceneHandler callback_02207220 = &Scene::method_021f8528;
static const SceneHandler callback_02207218 = &Scene::method_021e8834;
static const SceneHandler callback_02207210 = &Scene::method_021e6384;
static const SceneHandler callback_02207208 = &Scene::method_021e8878;
static const SceneHandler callback_02207200 = &Scene::method_021e7b84;
static const SceneHandler callback_022071f8 = &Scene::method_021e8884;
static const SceneHandler callback_022071f0 = &Scene::method_021e88dc;
static const SceneHandler callback_022071e8 = &Scene::method_021e8900;
static const SceneHandler callback_022071e0 = &Scene::method_021ff4c4;
static const SceneHandler callback_022071d8 = &Scene::method_021e8a20;
static const SceneHandler callback_022071d0 = &Scene::method_021e7010;
static const SceneHandler callback_022071c8 = &Scene::method_021e8ab4;
static const SceneHandler callback_022071c0 = &Scene::method_021e8b48;
static const SceneHandler callback_022071b8 = &Scene::method_021e8bc4;
static const SceneHandler callback_022071b0 = &Scene::method_021e8cf8;
static const SceneHandler callback_022071a8 = &Scene::method_021e8cfc;
static const SceneHandler callback_022071a0 = &Scene::method_021f1e00;
static const SceneHandler callback_02207198 = &Scene::method_021e8f5c;
static const SceneHandler callback_02207190 = &Scene::method_021e95a0;
static const SceneHandler callback_02207188 = &Scene::method_021e8f18;
static const SceneHandler callback_02207180 = &Scene::method_021e8f8c;
static const SceneHandler callback_02207178 = &Scene::method_021e9074;
static const SceneHandler callback_02207170 = &Scene::method_021e92dc;
static const SceneHandler callback_02207168 = &Scene::method_021e91c4;
static const SceneHandler callback_02207160 = &Scene::method_021e9558;
static const SceneHandler callback_02207158 = &Scene::method_021e9268;
static const SceneHandler callback_02207150 = &Scene::method_021e9280;
static const SceneHandler callback_02207148 = &Scene::method_021f1e00;
static const SceneHandler callback_02207140 = &Scene::method_021e9654;
static const SceneHandler callback_02207138 = &Scene::method_021e9570;
static const SceneHandler callback_02207130 = &Scene::method_021ff714;
static const SceneHandler callback_02207128 = &Scene::method_021f7254;
static const SceneHandler callback_02207120 = &Scene::method_021e94ac;
static const SceneHandler callback_02207118 = &Scene::method_021e7100;
static const SceneHandler callback_02207110 = &Scene::method_021f7220;
static const SceneHandler callback_02207108 = &Scene::method_021ff448;
static const SceneHandler callback_02207100 = &Scene::method_021f710c;
static const SceneHandler callback_022070f8 = &Scene::method_021e9144;
static const SceneHandler callback_022070f0 = &Scene::method_021f7164;
static const SceneHandler callback_022070e8 = &Scene::method_021fee90;
static const SceneHandler callback_022070e0 = &Scene::method_021f48d8;
static const SceneHandler callback_022070d8 = &Scene::method_021e8eb0;
static const SceneHandler callback_022070d0 = &Scene::method_02202b78;
static const SceneHandler callback_022070c8 = &Scene::method_021ff5c0;
static const SceneHandler callback_022070c0 = &Scene::method_021f4dac;
static const SceneHandler callback_022070b8 = &Scene::method_021e8eb0;
static const SceneHandler callback_022070b0 = &Scene::method_021f4cf4;
static const SceneHandler callback_022070a8 = &Scene::method_021ff2d0;
static const SceneHandler callback_022070a0 = &Scene::method_021f48d8;
static const SceneHandler callback_02207098 = &Scene::method_021f653c;
static const SceneHandler callback_02207090 = &Scene::method_021ff714;
static const SceneHandler callback_02207088 = &Scene::method_021f7b00;
static const SceneHandler callback_02207080 = &Scene::method_021e8b7c;
static const SceneHandler callback_02207078 = &Scene::method_021f7a00;
static const SceneHandler callback_02207070 = &Scene::method_021fee90;
static const SceneHandler callback_02207068 = &Scene::method_021f72b8;
static const SceneHandler callback_02207060 = &Scene::method_021f3c98;
static const SceneHandler callback_02207058 = &Scene::method_021e5840;
static const SceneHandler callback_02207050 = &Scene::method_02202b78;
static const SceneHandler callback_02207048 = &Scene::method_021ff974;
static const SceneHandler callback_02207040 = &Scene::method_021f3e9c;
static const SceneHandler callback_02207038 = &Scene::method_021e8780;
static const SceneHandler callback_02207030 = &Scene::method_021e8584;
static const SceneHandler callback_02207028 = &Scene::method_021f71b0;
static const SceneHandler callback_02207020 = &Scene::method_021ff834;
static const SceneHandler callback_02207018 = &Scene::method_021ea248;
static const SceneHandler callback_02207010 = &Scene::method_021e92f4;
static const SceneHandler callback_02207008 = &Scene::method_021e98f8;
static const SceneHandler callback_02207000 = &Scene::method_021e54ec;
static const SceneHandler callback_02206ff8 = &Scene::method_021ea58c;
static const SceneHandler callback_02206ff0 = &Scene::method_021ea78c;
static const SceneHandler callback_02206fe8 = &Scene::method_021ea4c8;
static const SceneHandler callback_02206fe0 = &Scene::method_021f45bc;
static const SceneHandler callback_02206fd8 = &Scene::method_021ea57c;
static const SceneHandler callback_02206fd0 = &Scene::method_021ea614;
static const SceneHandler callback_02206fc8 = &Scene::method_021ea650;
static const SceneHandler callback_02206fc0 = &Scene::method_021ea6d8;
static const SceneHandler callback_02206fb8 = &Scene::method_021e92f4;
static const SceneHandler callback_02206fb0 = &Scene::method_021e54ec;
static const SceneHandler callback_02206fa8 = &Scene::method_021ea87c;
static const SceneHandler callback_02206fa0 = &Scene::method_021f44e0;
static const SceneHandler callback_02206f98 = &Scene::method_021ea964;
static const SceneHandler callback_02206f90 = &Scene::method_021fee90;
static const SceneHandler callback_02206f88 = &Scene::method_021ea9ac;
static const SceneHandler callback_02206f80 = &Scene::method_021eaa10;
static const SceneHandler callback_02206f78 = &Scene::method_021eaaac;
static const SceneHandler callback_02206f70 = &Scene::method_021eab30;
static const SceneHandler callback_02206f68 = &Scene::method_021eabb8;
static const SceneHandler callback_02206f60 = &Scene::method_021f44d4;
static const SceneHandler callback_02206f58 = &Scene::method_021ead84;
static const SceneHandler callback_02206f50 = &Scene::method_021ea494;
static const SceneHandler callback_02206f48 = &Scene::method_021eaf84;
static const SceneHandler callback_02206f40 = &Scene::method_021eaf44;
static const SceneHandler callback_02206f38 = &Scene::method_021ea494;
static const SceneHandler callback_02206f30 = &Scene::method_021eafb0;
static const SceneHandler callback_02206f28 = &Scene::method_021eafec;
static const SceneHandler callback_02206f20 = &Scene::method_021e8218;
static const SceneHandler callback_02206f18 = &Scene::method_021eb328;
static const SceneHandler callback_02206f10 = &Scene::method_021eb3a8;
static const SceneHandler callback_02206f08 = &Scene::method_021eb5b8;
static const SceneHandler callback_02206f00 = &Scene::method_021eb624;
static const SceneHandler callback_02206ef8 = &Scene::method_021eb64c;
static const SceneHandler callback_02206ef0 = &Scene::method_021f8b24;
static const SceneHandler callback_02206ee8 = &Scene::method_021eb4c4;
static const SceneHandler callback_02206ee0 = &Scene::method_021eb670;
static const SceneHandler callback_02206ed8 = &Scene::method_021ec5e8;
static const SceneHandler callback_02206ed0 = &Scene::method_021eb880;
static const SceneHandler callback_02206ec8 = &Scene::method_021ec378;
static const SceneHandler callback_02206ec0 = &Scene::method_021eb8fc;
static const SceneHandler callback_02206eb8 = &Scene::method_021eb944;
static const SceneHandler callback_02206eb0 = &Scene::method_021eba68;
static const SceneHandler callback_02206ea8 = &Scene::method_021ebacc;
static const SceneHandler callback_02206ea0 = &Scene::method_021f3c98;
static const SceneHandler callback_02206e98 = &Scene::method_021ebbc0;
static const SceneHandler callback_02206e90 = &Scene::method_021ff7a8;
static const SceneHandler callback_02206e88 = &Scene::method_021ebc6c;
static const SceneHandler callback_02206e80 = &Scene::method_021ebd20;
static const SceneHandler callback_02206e78 = &Scene::method_021ebde0;
static const SceneHandler callback_02206e70 = &Scene::method_021ebe80;
static const SceneHandler callback_02206e68 = &Scene::method_021f398c;
static const SceneHandler callback_02206e60 = &Scene::method_021f399c;
static const SceneHandler callback_02206e58 = &Scene::method_021ec14c;
static const SceneHandler callback_02206e50 = &Scene::method_021ec338;
static const SceneHandler callback_02206e48 = &Scene::method_021ec270;
static const SceneHandler callback_02206e40 = &Scene::method_021feed0;
static const SceneHandler callback_02206e38 = &Scene::method_021ec338;
static const SceneHandler callback_02206e30 = &Scene::method_021ec358;
static const SceneHandler callback_02206e28 = &Scene::method_021eb624;
static const SceneHandler callback_02206e20 = &Scene::method_021fb6bc;
static const SceneHandler callback_02206e18 = &Scene::method_021ec530;
static const SceneHandler callback_02206e10 = &Scene::method_021ec4c4;
static const SceneHandler callback_02206e08 = &Scene::method_021f1e00;
static const SceneHandler callback_02206e00 = &Scene::method_021ec5c0;
static const SceneHandler callback_02206df8 = &Scene::method_021ec5c0;
static const SceneHandler callback_02206df0 = &Scene::method_021ec818;
static const SceneHandler callback_02206de8 = &Scene::method_021ec8d0;
static const SceneHandler callback_02206de0 = &Scene::method_021e7cc0;
static const SceneHandler callback_02206dd8 = &Scene::method_021ec868;
static const SceneHandler callback_02206dd0 = &Scene::method_021ec918;
static const SceneHandler callback_02206dc8 = &Scene::method_021ed6b4;
static const SceneHandler callback_02206dc0 = &Scene::method_021ed704;
static const SceneHandler callback_02206db8 = &Scene::method_021ecc18;
static const SceneHandler callback_02206db0 = &Scene::method_021ecf78;
static const SceneHandler callback_02206da8 = &Scene::method_021ecb7c;
static const SceneHandler callback_02206da0 = &Scene::method_021ecc4c;
static const SceneHandler callback_02206d98 = &Scene::method_021ecddc;
static const SceneHandler callback_02206d90 = &Scene::method_021ecf0c;
static const SceneHandler callback_02206d88 = &Scene::method_021ecf0c;
static const SceneHandler callback_02206d80 = &Scene::method_02202b78;
static const SceneHandler callback_02206d78 = &Scene::method_021ed0d0;
static const SceneHandler callback_02206d70 = &Scene::method_021ed120;
static const SceneHandler callback_02206d68 = &Scene::method_021ed780;
static const SceneHandler callback_02206d60 = &Scene::method_02202b78;
static const SceneHandler callback_02206d58 = &Scene::method_021ede40;
static const SceneHandler callback_02206d50 = &Scene::method_021ee01c;
static const SceneHandler callback_02206d48 = &Scene::method_021ec868;
static const SceneHandler callback_02206d40 = &Scene::method_021ed74c;
static const SceneHandler callback_02206d38 = &Scene::method_021eb114;
static const SceneHandler callback_02206d30 = &Scene::method_021eda84;
static const SceneHandler callback_02206d28 = &Scene::method_021edad8;
static const SceneHandler callback_02206d20 = &Scene::method_021edcf0;
static const SceneHandler callback_02206d18 = &Scene::method_021edb18;
static const SceneHandler callback_02206d10 = &Scene::method_021edb5c;
static const SceneHandler callback_02206d08 = &Scene::method_021ec5e8;
static const SceneHandler callback_02206d00 = &Scene::method_021edaf8;
static const SceneHandler callback_02206cf8 = &Scene::method_021ec5e8;
static const SceneHandler callback_02206cf0 = &Scene::method_021eb114;
static const SceneHandler callback_02206ce8 = &Scene::method_021ed120;
static const SceneHandler callback_02206ce0 = &Scene::method_021ee408;
static const SceneHandler callback_02206cd8 = &Scene::method_021feb54;
static const SceneHandler callback_02206cd0 = &Scene::method_021ee1d8;
static const SceneHandler callback_02206cc8 = &Scene::method_021ef098;
static const SceneHandler callback_02206cc0 = &Scene::method_021ef6ac;
static const SceneHandler callback_02206cb8 = &Scene::method_021e6b74;
static const SceneHandler callback_02206cb0 = &Scene::method_021ef2ec;
static const SceneHandler callback_02206ca8 = &Scene::method_021ee588;
static const SceneHandler callback_02206ca0 = &Scene::method_021ee444;
static const SceneHandler callback_02206c98 = &Scene::method_021ee444;
static const SceneHandler callback_02206c90 = &Scene::method_021ef150;
static const SceneHandler callback_02206c88 = &Scene::method_021ef1d8;
static const SceneHandler callback_02206c80 = &Scene::method_021ef150;
static const SceneHandler callback_02206c78 = &Scene::method_021ec5e8;
static const SceneHandler callback_02206c70 = &Scene::method_021ed780;
static const SceneHandler callback_02206c68 = &Scene::method_021ef1d8;
static const SceneHandler callback_02206c60 = &Scene::method_021f8528;
static const SceneHandler callback_02206c58 = &Scene::method_021ef224;
static const SceneHandler callback_02206c50 = &Scene::method_021ec5e8;
static const SceneHandler callback_02206c48 = &Scene::method_021efbb0;
static const SceneHandler callback_02206c40 = &Scene::method_021ef3bc;
static const SceneHandler callback_02206c38 = &Scene::method_021ef4c4;
static const SceneHandler callback_02206c30 = &Scene::method_021ef4a4;
static const SceneHandler callback_02206c28 = &Scene::method_02201b54;
static const SceneHandler callback_02206c20 = &Scene::method_021e7bf8;
static const SceneHandler callback_02206c18 = &Scene::method_021f8b24;
static const SceneHandler callback_02206c10 = &Scene::method_021ee1d8;
static const SceneHandler callback_02206c08 = &Scene::method_021ee414;
static const SceneHandler callback_02206c00 = &Scene::method_022023b0;
static const SceneHandler callback_02206bf8 = &Scene::method_022023b0;
static const SceneHandler callback_02206bf0 = &Scene::method_021ef7ec;
static const SceneHandler callback_02206be8 = &Scene::method_02202b78;
static const SceneHandler callback_02206be0 = &Scene::method_021ef098;
static const SceneHandler callback_02206bd8 = &Scene::method_021efb1c;
static const SceneHandler callback_02206bd0 = &Scene::method_021efa4c;
static const SceneHandler callback_02206bc8 = &Scene::method_02202b78;
static const SceneHandler callback_02206bc0 = &Scene::method_02201b54;
static const SceneHandler callback_02206bb8 = &Scene::method_021efb68;
static const SceneHandler callback_02206bb0 = &Scene::method_021fb594;
static const SceneHandler callback_02206ba8 = &Scene::method_021f3824;
static const SceneHandler callback_02206ba0 = &Scene::method_021ff05c;
static const SceneHandler callback_02206b98 = &Scene::method_021f8528;
static const SceneHandler callback_02206b90 = &Scene::method_021f891c;
static const SceneHandler callback_02206b88 = &Scene::method_021f465c;
static const SceneHandler callback_02206b80 = &Scene::method_02201b54;
static const SceneHandler callback_02206b78 = &Scene::method_021edb18;
static const SceneHandler callback_02206b70 = &Scene::method_02202b78;
static const SceneHandler callback_02206b68 = &Scene::method_021efec8;
static const SceneHandler callback_02206b60 = &Scene::method_02202b78;
static const SceneHandler callback_02206b58 = &Scene::method_021fedbc;
static const SceneHandler callback_02206b50 = &Scene::method_021effe4;
static const SceneHandler callback_02206b48 = &Scene::method_021ee424;
static const SceneHandler callback_02206b40 = &Scene::method_021f0214;
static const SceneHandler callback_02206b38 = &Scene::method_02202aac;
static const SceneHandler callback_02206b30 = &Scene::method_021fb6bc;
static const SceneHandler callback_02206b28 = &Scene::method_021ef268;
static const SceneHandler callback_02206b20 = &Scene::method_021f0448;
static const SceneHandler callback_02206b18 = &Scene::method_021ee434;
static const SceneHandler callback_02206b10 = &Scene::method_021ede40;
static const SceneHandler callback_02206b08 = &Scene::method_021ee01c;
static const SceneHandler callback_02206b00 = &Scene::method_021e54ec;
static const SceneHandler callback_02206af8 = &Scene::method_021f7f44;
static const SceneHandler callback_02206af0 = &Scene::method_02202b78;
static const SceneHandler callback_02206ae8 = &Scene::method_021f2d9c;
static const SceneHandler callback_02206ae0 = &Scene::method_021f2e84;
static const SceneHandler callback_02206ad8 = &Scene::method_021fce8c;
static const SceneHandler callback_02206ad0 = &Scene::method_021fce8c;
static const SceneHandler callback_02206ac8 = &Scene::method_021fcd5c;
static const SceneHandler callback_02206ac0 = &Scene::method_021f23dc;
static const SceneHandler callback_02206ab8 = &Scene::method_021f2450;
static const SceneHandler callback_02206ab0 = &Scene::method_021f2558;
static const SceneHandler callback_02206aa8 = &Scene::method_021f2498;
static const SceneHandler callback_02206aa0 = &Scene::method_021e516c;
static const SceneHandler callback_02206a98 = &Scene::method_021f27d4;
static const SceneHandler callback_02206a90 = &Scene::method_021f26f0;
static const SceneHandler callback_02206a88 = &Scene::method_021f261c;
static const SceneHandler callback_02206a80 = &Scene::method_021f3724;
static const SceneHandler callback_02206a78 = &Scene::method_021f2858;
static const SceneHandler callback_02206a70 = &Scene::method_021e5858;
static const SceneHandler callback_02206a68 = &Scene::method_021f281c;
static const SceneHandler callback_02206a60 = &Scene::method_021eb114;
static const SceneHandler callback_02206a58 = &Scene::method_021f2a38;
static const SceneHandler callback_02206a50 = &Scene::method_021f2b10;
static const SceneHandler callback_02206a48 = &Scene::method_021f2b5c;
static const SceneHandler callback_02206a40 = &Scene::method_021f2ba8;
static const SceneHandler callback_02206a38 = &Scene::method_021f2bf0;
static const SceneHandler callback_02206a30 = &Scene::method_021f2c88;
static const SceneHandler callback_02206a28 = &Scene::method_021f2c24;
static const SceneHandler callback_02206a20 = &Scene::method_021e604c;
static const SceneHandler callback_02206a18 = &Scene::method_021f1e00;
static const SceneHandler callback_02206a10 = &Scene::method_021f2e84;
static const SceneHandler callback_02206a08 = &Scene::method_021f2d9c;
static const SceneHandler callback_02206a00 = &Scene::method_021e6270;
static const SceneHandler callback_022069f8 = &Scene::method_021f31a4;
static const SceneHandler callback_022069f0 = &Scene::method_021f3140;
static const SceneHandler callback_022069e8 = &Scene::method_021f3150;
static const SceneHandler callback_022069e0 = &Scene::method_021e6b94;
static const SceneHandler callback_022069d8 = &Scene::method_021f337c;
static const SceneHandler callback_022069d0 = &Scene::method_021f33ac;
static const SceneHandler callback_022069c8 = &Scene::method_021f33dc;
static const SceneHandler callback_022069c0 = &Scene::method_021e6c38;
static const SceneHandler callback_022069b8 = &Scene::method_021f340c;
static const SceneHandler callback_022069b0 = &Scene::method_021f2858;
static const SceneHandler callback_022069a8 = &Scene::method_021eb114;
static const SceneHandler callback_022069a0 = &Scene::method_021f3660;
static const SceneHandler callback_02206998 = &Scene::method_021fef5c;
static const SceneHandler callback_02206990 = &Scene::method_021f35fc;
static const SceneHandler callback_02206988 = &Scene::method_021e6488;
static const SceneHandler callback_02206980 = &Scene::method_021f385c;
static const SceneHandler callback_02206978 = &Scene::method_021fedf8;
static const SceneHandler callback_02206970 = &Scene::method_021f3570;
static const SceneHandler callback_02206968 = &Scene::method_021f398c;
static const SceneHandler callback_02206960 = &Scene::method_021fee3c;
static const SceneHandler callback_02206958 = &Scene::method_021f2858;
static const SceneHandler callback_02206950 = &Scene::method_021e70e0;
static const SceneHandler callback_02206948 = &Scene::method_021e7160;
static const SceneHandler callback_02206940 = &Scene::method_021ff1b0;
static const SceneHandler callback_02206938 = &Scene::method_021fee3c;
static const SceneHandler callback_02206930 = &Scene::method_021f3290;
static const SceneHandler callback_02206928 = &Scene::method_021feed0;
static const SceneHandler callback_02206920 = &Scene::method_021fe754;
static const SceneHandler callback_02206918 = &Scene::method_021f31d4;
static const SceneHandler callback_02206910 = &Scene::method_021e6974;
static const SceneHandler callback_02206908 = &Scene::method_021fee90;
static const SceneHandler callback_02206900 = &Scene::method_021fe850;
static const SceneHandler callback_022068f8 = &Scene::method_021f3130;
static const SceneHandler callback_022068f0 = &Scene::method_021fe5e4;
static const SceneHandler callback_022068e8 = &Scene::method_021fb3a4;
static const SceneHandler callback_022068e0 = &Scene::method_021f8528;
static const SceneHandler callback_022068d8 = &Scene::method_021e7458;
static const SceneHandler callback_022068d0 = &Scene::method_021e5828;
static const SceneHandler callback_022068c8 = &Scene::method_021fe4b8;
static const SceneHandler callback_022068c0 = &Scene::method_021f1e00;
static const SceneHandler callback_022068b8 = &Scene::method_021fe47c;
static const SceneHandler callback_022068b0 = &Scene::method_02202b78;
static const SceneHandler callback_022068a8 = &Scene::method_021fe3d0;
static const SceneHandler callback_022068a0 = &Scene::method_02202b78;
static const SceneHandler callback_02206898 = &Scene::method_021fd85c;
static const SceneHandler callback_02206890 = &Scene::method_021eb114;
static const SceneHandler callback_02206888 = &Scene::method_021fd758;
static const SceneHandler callback_02206880 = &Scene::method_021e54ec;
static const SceneHandler callback_02206878 = &Scene::method_021f39ac;
static const SceneHandler callback_02206870 = &Scene::method_021fd690;
static const SceneHandler callback_02206868 = &Scene::method_021f8528;
static const SceneHandler callback_02206860 = &Scene::method_021fd5ac;
static const SceneHandler callback_02206858 = &Scene::method_021f2784;
static const SceneHandler callback_02206850 = &Scene::method_021e52dc;
static const SceneHandler callback_02206848 = &Scene::method_021fd41c;
static const SceneHandler callback_02206840 = &Scene::method_021f8428;
static const SceneHandler callback_02206838 = &Scene::method_0220447c;
static const SceneHandler callback_02206830 = &Scene::method_02202b78;
static const SceneHandler callback_02206828 = &Scene::method_021e7448;
static const SceneHandler callback_02206820 = &Scene::method_021f7be4;
static const SceneHandler callback_02206818 = &Scene::method_021f3c98;
static const SceneHandler callback_02206810 = &Scene::method_021f7c18;
static const SceneHandler callback_02206808 = &Scene::method_021ea524;
static const SceneHandler callback_02206800 = &Scene::method_021f7f10;
static const SceneHandler callback_022067f8 = &Scene::method_021f39ac;
static const SceneHandler callback_022067f0 = &Scene::method_021f8014;
static const SceneHandler callback_022067e8 = &Scene::method_021ea4c8;
static const SceneHandler callback_022067e0 = &Scene::method_021ea494;
static const SceneHandler callback_022067d8 = &Scene::method_021f8398;
static const SceneHandler callback_022067d0 = &Scene::method_021f8398;
static const SceneHandler callback_022067c8 = &Scene::method_021eacf4;
static const SceneHandler callback_022067c0 = &Scene::method_021f851c;
static const SceneHandler callback_022067b8 = &Scene::method_021f851c;
static const SceneHandler callback_022067b0 = &Scene::method_021f84c0;
static const SceneHandler callback_022067a8 = &Scene::method_021eb114;
static const SceneHandler callback_022067a0 = &Scene::method_021f866c;
static const SceneHandler callback_02206798 = &Scene::method_021f8ac8;
static const SceneHandler callback_02206790 = &Scene::method_021f8ac8;
static const SceneHandler callback_02206788 = &Scene::method_021f8a18;
static const SceneHandler callback_02206780 = &Scene::method_021f9268;
static const SceneHandler callback_02206778 = &Scene::method_021f91c0;
static const SceneHandler callback_02206770 = &Scene::method_021f91e4;
static const SceneHandler callback_02206768 = &Scene::method_021ebb4c;
static const SceneHandler callback_02206760 = &Scene::method_021eb114;
static const SceneHandler callback_02206758 = &Scene::method_021f9840;
static const SceneHandler callback_02206750 = &Scene::method_021f99a8;
static const SceneHandler callback_02206748 = &Scene::method_021ec094;
static const SceneHandler callback_02206740 = &Scene::method_021fa75c;
static const SceneHandler callback_02206738 = &Scene::method_021ec14c;
static const SceneHandler callback_02206730 = &Scene::method_021f93b0;
static const SceneHandler callback_02206728 = &Scene::method_021ec578;
static const SceneHandler callback_02206720 = &Scene::method_021f94f0;
static const SceneHandler callback_02206718 = &Scene::method_021f9914;
static const SceneHandler callback_02206710 = &Scene::method_021f9e00;
static const SceneHandler callback_02206708 = &Scene::method_021eca28;
static const SceneHandler callback_02206700 = &Scene::method_021f9e74;
static const SceneHandler callback_022066f8 = &Scene::method_021f9e00;
static const SceneHandler callback_022066f0 = &Scene::method_021f9f8c;
static const SceneHandler callback_022066e8 = &Scene::method_021f8b24;
static const SceneHandler callback_022066e0 = &Scene::method_021f8b24;
static const SceneHandler callback_022066d8 = &Scene::method_021fa048;
static const SceneHandler callback_022066d0 = &Scene::method_021fa380;
static const SceneHandler callback_022066c8 = &Scene::method_021ec868;
static const SceneHandler callback_022066c0 = &Scene::method_021fa3e0;
static const SceneHandler callback_022066b8 = &Scene::method_021fa380;
static const SceneHandler callback_022066b0 = &Scene::method_021fa70c;
static const SceneHandler callback_022066a8 = &Scene::method_021e5810;
static const SceneHandler callback_022066a0 = &Scene::method_021f99a8;
static const SceneHandler callback_02206698 = &Scene::method_021fa6f8;
static const SceneHandler callback_02206690 = &Scene::method_021f8b24;
static const SceneHandler callback_02206688 = &Scene::method_021fa8ac;
static const SceneHandler callback_02206680 = &Scene::method_022023b0;
static const SceneHandler callback_02206678 = &Scene::method_021fa8ec;
static const SceneHandler callback_02206670 = &Scene::method_021faba4;
static const SceneHandler callback_02206668 = &Scene::method_021fa71c;
static const SceneHandler callback_02206660 = &Scene::method_021f8b24;
static const SceneHandler callback_02206658 = &Scene::method_021fa9b8;
static const SceneHandler callback_02206650 = &Scene::method_021faa34;
static const SceneHandler callback_02206648 = &Scene::method_021eb114;
static const SceneHandler callback_02206640 = &Scene::method_021e6384;
static const SceneHandler callback_02206638 = &Scene::method_021faeac;
static const SceneHandler callback_02206630 = &Scene::method_021fafe8;
static const SceneHandler callback_02206628 = &Scene::method_02202b78;
static const SceneHandler callback_02206620 = &Scene::method_021ef65c;
static const SceneHandler callback_02206618 = &Scene::method_021f4dfc;
static const SceneHandler callback_02206610 = &Scene::method_021ee424;
static const SceneHandler callback_02206608 = &Scene::method_021fb2d0;
static const SceneHandler callback_02206600 = &Scene::method_021fb320;
static const SceneHandler callback_022065f8 = &Scene::method_021eb378;
static const SceneHandler callback_022065f0 = &Scene::method_02202144;
static const SceneHandler callback_022065e8 = &Scene::method_021f0608;
static const SceneHandler callback_022065e0 = &Scene::method_021f4804;
static const SceneHandler callback_022065d8 = &Scene::method_021f468c;
static const SceneHandler callback_022065d0 = &Scene::method_021f4a08;
static const SceneHandler callback_022065c8 = &Scene::method_021f251c;
static const SceneHandler callback_022065c0 = &Scene::method_021ee0c8;
static const SceneHandler callback_022065b8 = &Scene::method_021ee434;
static const SceneHandler callback_022065b0 = &Scene::method_021f24e0;
static const SceneHandler callback_022065a8 = &Scene::method_021eb360;
static const SceneHandler callback_022065a0 = &Scene::method_0220447c;
static const SceneHandler callback_02206598 = &Scene::method_021fce1c;
static const SceneHandler callback_02206590 = &Scene::method_021fce8c;
static const SceneHandler callback_02206588 = &Scene::method_021e7438;
static const SceneHandler callback_02206580 = &Scene::method_021fc99c;
static const SceneHandler callback_02206578 = &Scene::method_021e6b84;
static const SceneHandler callback_02206570 = &Scene::method_021ef73c;
static const SceneHandler callback_02206568 = &Scene::method_021f46a4;
static const SceneHandler callback_02206560 = &Scene::method_021f4a08;
static const SceneHandler callback_02206558 = &Scene::method_021edb5c;
static const SceneHandler callback_02206550 = &Scene::method_021faf88;
static const SceneHandler callback_02206548 = &Scene::method_021f4ae0;
static const SceneHandler callback_02206540 = &Scene::method_021ef098;
static const SceneHandler callback_02206538 = &Scene::method_021fb270;
static const SceneHandler callback_02206530 = &Scene::method_021fb5e0;
static const SceneHandler callback_02206528 = &Scene::method_021efdd8;
static const SceneHandler callback_02206520 = &Scene::method_021ec9c4;
static const SceneHandler callback_02206518 = &Scene::method_02202b78;
static const SceneHandler callback_02206510 = &Scene::method_021f82a4;
static const SceneHandler callback_02206508 = &Scene::method_021ef5c0;
static const SceneHandler callback_02206500 = &Scene::method_021f8528;
static const SceneHandler callback_022064f8 = &Scene::method_021f8528;
static const SceneHandler callback_022064f0 = &Scene::method_02202b78;
static const SceneHandler callback_022064e8 = &Scene::method_02202b78;
static const SceneHandler callback_022064e0 = &Scene::method_02202b78;
static const SceneHandler callback_022064d8 = &Scene::method_02201b54;
static const SceneHandler callback_022064d0 = &Scene::method_02201b54;
static const SceneHandler callback_022064c8 = &Scene::method_021fab34;
static const SceneHandler callback_022064c0 = &Scene::method_02201b54;
static const SceneHandler callback_022064b8 = &Scene::method_02202b78;
static const SceneHandler callback_022064b0 = &Scene::method_02202b78;
static const SceneHandler callback_022064a8 = &Scene::method_02202368;
static const SceneHandler callback_022064a0 = &Scene::method_021fe4bc;
static const SceneHandler callback_02206498 = &Scene::method_02202b78;
static const SceneHandler callback_02206490 = &Scene::method_02201b54;
static const SceneHandler callback_02206488 = &Scene::method_02202144;
static const SceneHandler callback_02206480 = &Scene::method_02202b78;
static const SceneHandler callback_02206478 = &Scene::method_021fe4bc;
static const SceneHandler callback_02206470 = &Scene::method_022022b0;
static const SceneHandler callback_02206468 = &Scene::method_021f8b24;
static const SceneHandler callback_02206460 = &Scene::method_02202254;
static const SceneHandler callback_02206458 = &Scene::method_0220230c;
static const SceneHandler callback_02206450 = &Scene::method_021fa3e0;
static const SceneHandler callback_02206448 = &Scene::method_022023b0;
static const SceneHandler callback_02206440 = &Scene::method_02202b78;
static const SceneHandler callback_02206438 = &Scene::method_021fee90;
static const SceneHandler callback_02206430 = &Scene::method_021f7ec4;
static const SceneHandler callback_02206428 = &Scene::method_021fee90;
static const SceneHandler callback_02206420 = &Scene::method_021f39ac;
static const SceneHandler callback_02206418 = &Scene::method_021ffa98;
static const SceneHandler callback_02206410 = &Scene::method_021f833c;
static const SceneHandler callback_02206408 = &Scene::method_021fee3c;
static const SceneHandler callback_02206400 = &Scene::method_021f87f0;
static const SceneHandler callback_022063f8 = &Scene::method_021fee3c;
static const SceneHandler callback_022063f0 = &Scene::method_021fee3c;
static const SceneHandler callback_022063e8 = &Scene::method_021ffdc4;
static const SceneHandler callback_022063e0 = &Scene::method_021ffffc;
static const SceneHandler callback_022063d8 = &Scene::method_021fee3c;
static const SceneHandler callback_022063d0 = &Scene::method_021f99a8;
static const SceneHandler callback_022063c8 = &Scene::method_021f9308;
static const SceneHandler callback_022063c0 = &Scene::method_021f9450;
static const SceneHandler callback_022063b8 = &Scene::method_022023b0;
static const SceneHandler callback_022063b0 = &Scene::method_02202368;
static const SceneHandler callback_022063a8 = &Scene::method_02201b54;
static const SceneHandler callback_022063a0 = &Scene::method_021f9e74;
static const SceneHandler callback_02206398 = &Scene::method_02201188;
static const SceneHandler callback_02206390 = &Scene::method_021f8528;
static const SceneHandler callback_02206388 = &Scene::method_021f4674;
#pragma force_active reset

#pragma define_section TABLE_02207ff4 ".wwdata.02207ff4" abs32 RW
#pragma section TABLE_02207ff4 begin
extern "C" { const LayoutRecord data_ov005_02207ff4[] = {
  {0x20, 128, 46, 0, 0, {34, 0, 0, 0}, -1, -1, 0, 0},
  {0x20, 128, 80, 0, 0, {126, 0, 0, 0}, -1, -1, 0, 0},
  {0x20, 128, 64, 0, 0, {207, 0, 0, 0}, -1, -1, 0, 0},
}; }
#pragma section TABLE_02207ff4 end

#pragma define_section TABLE_02207ce4 ".wwdata.02207ce4" abs32 RW
#pragma section TABLE_02207ce4 begin
extern "C" { const LayoutRecord data_ov005_02207ce4[] = {
  {0x20, 25, 60, 0, 0, {51, 0, 0, 0}, -1, -1, 0, 0},
  {0x20, 25, 60, 0, 0, {203, 0, 0, 0}, -1, -1, 0, 0},
}; }
#pragma section TABLE_02207ce4 end

#pragma define_section TABLE_022080b4 ".wwdata.022080b4" abs32 RW
#pragma section TABLE_022080b4 begin
extern "C" { const LayoutRecord data_ov005_022080b4[] = {
  {0x10, 40, 13, 0, 0, {121, 0, 0, 0}, -1, -1, 0, 0},
  {0x10, 239, 12, 12, 8, {171, 172, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206478)},
  {0x10, 239, 12, 12, 8, {113, 114, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022064a0)},
}; }
#pragma section TABLE_022080b4 end

#pragma define_section TABLE_0220842c ".wwdata.0220842c" abs32 RW
#pragma section TABLE_0220842c begin
extern "C" { const LayoutRecord data_ov005_0220842c[] = {
  {0x10, 16, 177, 10, 10, {44, 45, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_02206d80)},
  {0x10, 32, 177, 29, 16, {55, 56, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_02207050)},
  {0x10, 224, 177, 29, 16, {59, 60, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206628)},
  {0x10, 224, 177, 29, 16, {113, 114, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02207648)},
  {0x10, 224, 177, 29, 16, {115, 116, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206830)},
  {0x10, 224, 177, 29, 16, {63, 64, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022068b0)},
  {0x10, 224, 177, 29, 16, {61, 62, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206440)},
  {0x10, 160, 177, 29, 16, {65, 66, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022064e0)},
  {0x10, 224, 177, 29, 16, {69, 70, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206d60)},
  {0x10, 112, 177, 41, 16, {71, 72, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022070d0)},
  {0x10, 212, 177, 41, 16, {73, 74, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206518)},
  {0x10, 215, 177, 39, 16, {117, 118, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022064b0)},
  {0x10, 128, 177, 43, 16, {175, 176, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206498)},
  {0x10, 224, 177, 29, 16, {75, 76, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022064e8)},
  {0x10, 32, 177, 29, 16, {77, 78, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022064b8)},
  {0x10, 32, 177, 29, 16, {52, 53, 0, 0}, -1, 6, 0, static_cast<ControlHandler>(callback_022064f0)},
  {0x10, 224, 177, 29, 16, {58, 59, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206b60)},
  {0x10, 128, 177, 40, 16, {62, 63, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206bc8)},
  {0x10, 224, 177, 29, 16, {56, 57, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022068a0)},
  {0x10, 224, 177, 29, 16, {60, 61, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206480)},
  {0x10, 224, 177, 29, 16, {66, 67, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206be8)},
  {0x10, 32, 177, 29, 16, {68, 69, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_02206b70)},
  {0x10, 215, 177, 39, 16, {64, 65, 0, 0}, -1, 7, 0, static_cast<ControlHandler>(callback_022077a0)},
}; }
#pragma section TABLE_0220842c end

#pragma define_section TABLE_02208fec ".wwdata.02208fec" abs32 RW
#pragma section TABLE_02208fec begin
extern "C" { const LayoutRecord data_ov005_02208fec[] = {
  {0x10, 128, 30, 0, 0, {112, 0, 0, 0}, -1, -1, 0, 0},
  {0x10, 128, 50, 0, 0, {0, 0, 0, 0}, -1, -1, 0, 0},
  {0x10, 70, 96, 24, 32, {85, 86, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022066a8)},
  {0x10, 128, 96, 24, 32, {87, 88, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022068d0)},
  {0x10, 186, 96, 24, 32, {89, 90, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02207058)},
  {0x10, 167, 96, 24, 32, {105, 106, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022075b0)},
  {0x10, 89, 96, 24, 32, {103, 104, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206380)},
  {0x10, 63, 96, 24, 32, {95, 96, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02207618)},
  {0x10, 120, 96, 24, 32, {101, 102, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022065a8)},
  {0x10, 183, 113, 32, 13, {93, 94, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022065f8)},
  {0x10, 183, 79, 32, 13, {91, 92, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206350)},
  {0x10, 128, 80, 80, 16, {97, 98, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206358)},
  {0x10, 128, 120, 80, 16, {99, 100, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206520)},
  {0x10, 9, 9, 0, 0, {133, 134, 0, 0}, -1, -1, 0, 0},
  {0x10, 56, 66, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206c08)},
  {0x10, 128, 66, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206610)},
  {0x10, 200, 66, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206b18)},
  {0x10, 56, 126, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02207678)},
  {0x10, 128, 126, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206b48)},
  {0x10, 200, 126, 22, 22, {139, 142, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022065b8)},
  {0x10, 66, 92, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 138, 92, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 210, 92, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 66, 152, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 138, 152, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
  {0x10, 210, 152, 0, 0, {135, 135, 0, 0}, -1, -1, 0, 0},
}; }
#pragma section TABLE_02208fec end

#pragma define_section TABLE_02207d64 ".wwdata.02207d64" abs32 RW
#pragma section TABLE_02207d64 begin
extern "C" { const LayoutRecord data_ov005_02207d64[] = {
  {0x10, 128, 70, 60, 9, {109, 109, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02207698)},
  {0x10, 128, 70, 60, 9, {110, 110, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206b58)},
}; }
#pragma section TABLE_02207d64 end

#pragma define_section TABLE_02207b50 ".wwdata.02207b50" abs32 RW
#pragma section TABLE_02207b50 begin
extern "C" { const LayoutRecord data_ov005_02207b50[] = {
  {0x10, 96, 64, 36, 8, {160, 159, 170, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206558)},
}; }
#pragma section TABLE_02207b50 end

#pragma define_section TABLE_02207b90 ".wwdata.02207b90" abs32 RW
#pragma section TABLE_02207b90 begin
extern "C" { const LayoutRecord data_ov005_02207b90[] = {
  {0x10, 42, 147, 10, 10, {144, 145, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206b78)},
}; }
#pragma section TABLE_02207b90 end

#pragma define_section TABLE_02207de4 ".wwdata.02207de4" abs32 RW
#pragma section TABLE_02207de4 begin
extern "C" { const LayoutRecord data_ov005_02207de4[] = {
  {0x10, 79, 91, 40, 28, {120, 120, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206cb8)},
  {0x10, 186, 91, 40, 28, {119, 119, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206578)},
}; }
#pragma section TABLE_02207de4 end

#pragma define_section TABLE_02207bd0 ".wwdata.02207bd0" abs32 RW
#pragma section TABLE_02207bd0 begin
extern "C" { const LayoutRecord data_ov005_02207bd0[] = {
  {0x10, 42, 147, 0, 0, {146, 0, 0, 0}, -1, -1, 0, 0},
}; }
#pragma section TABLE_02207bd0 end

#pragma define_section TABLE_02208174 ".wwdata.02208174" abs32 RW
#pragma section TABLE_02208174 begin
extern "C" { const LayoutRecord data_ov005_02208174[] = {
  {0x10, 103, 11, 24, 10, {124, 126, 125, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206588)},
  {0x10, 152, 11, 24, 10, {127, 129, 128, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206828)},
  {0x10, 201, 11, 24, 10, {130, 132, 131, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022068d8)},
}; }
#pragma section TABLE_02208174 end

#pragma define_section TABLE_022089ec ".wwdata.022089ec" abs32 RW
#pragma section TABLE_022089ec begin
extern "C" { const LayoutRecord data_ov005_022089ec[] = {
  {0x10, 128, 74, 80, 16, {98, 99, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022065b0)},
  {0x10, 128, 128, 80, 16, {100, 101, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022065c8)},
  {0x10, 76, 48, 16, 12, {70, 71, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022065d0)},
  {0x10, 33, 48, 16, 12, {70, 71, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206560)},
  {0x10, 41, 42, 26, 9, {72, 73, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206568)},
  {0x10, 212, 71, 36, 8, {74, 75, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206548)},
  {0x10, 48, 26, 40, 8, {78, 79, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206b88)},
  {0x10, 128, 26, 40, 8, {80, 81, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206388)},
  {0x10, 208, 26, 40, 8, {82, 83, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022065d8)},
  {0x10, 105, 43, 0, 0, {84, 84, 0, 0}, -1, -1, 0, 0},
  {0x10, 242, 116, 11, 36, {-1, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02206b90)},
  {0x10, 242, 63, 11, 11, {103, 104, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02206510)},
  {0x10, 242, 156, 11, 11, {105, 106, 0, 0}, -1, 5, 0, static_cast<ControlHandler>(callback_02206840)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02206868)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_022064f8)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02207718)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02206c60)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02207220)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02206390)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02206500)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02207228)},
  {0x10, 242, 86, 11, 5, {111, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_022077a8)},
  {0x10, 242, 84, 11, 5, {107, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_022068e0)},
  {0x10, 242, 88, 11, 5, {109, 0, 0, 0}, -1, -1, 0, static_cast<ControlHandler>(callback_02206b98)},
}; }
#pragma section TABLE_022089ec end

#pragma define_section TABLE_02207c10 ".wwdata.02207c10" abs32 RW
#pragma section TABLE_02207c10 begin
extern "C" { const LayoutRecord data_ov005_02207c10[] = {
  {0x10, 0, 0, 0, 20, {95, 95, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_02206618)},
}; }
#pragma section TABLE_02207c10 end

#pragma define_section TABLE_02207c50 ".wwdata.02207c50" abs32 RW
#pragma section TABLE_02207c50 begin
extern "C" { const LayoutRecord data_ov005_02207c50[] = {
  {0x10, 0, 0, 43, 7, {89, 89, 0, 0}, -1, 14, 0, static_cast<ControlHandler>(callback_022065e0)},
}; }
#pragma section TABLE_02207c50 end
