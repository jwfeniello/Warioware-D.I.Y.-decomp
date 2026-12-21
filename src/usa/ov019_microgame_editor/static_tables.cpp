/* The static initialiser of ov019 (0220a75c): the microgame editor's
 * tables that hold pointers to scene member functions, which CodeWarrior
 * fills in at start-up.
 *
 * - callback_XXXXXXXX: the entries of the editor's member callback table
 *   (data_0220b5e0, 8 bytes each; entry n is at 0x0220b5e0 + n * 8). The
 *   scene code copies them into control and panel callback slots after
 *   taking 112 = 2 x 0x38 from their this adjustment (see
 *   wwdiy/microgame_editor.h, docs/microgame_editor.md). Owner is the scene
 *   class: its second base, at 0x38, is the scene's own control.
 * - Event_XXXXXXXX / target_XXXXXXXX: the button layout tables the
 *   constructor attaches the controls from, 0x40 bytes an entry
 *   (EditorButtonLayout: x at +2, y at +4, half width and height at +6/+7)
 *   with the button's touch handler as a member pointer at +0x18. Known
 *   ones: 0220d0f0 optionButtons, 0220c2f0 rowButtons, 0220ce70
 *   artPlaybackButtons, 0220c6f0 speedButtons.
 *
 * The method_ and callback_ names stay as generated: the mangled member
 * names are the names the retail relocations use. This file and its twin
 * (the _forms_ / _flat_ variant) are the same source. */
struct FirstBase { char reserved[56]; };
struct Base { int state;  };
struct Owner : FirstBase, Base { int state; void method_021e330c(); void method_021e331c(); void method_021e33f8(); void method_021e3578(); void method_021e3728(); void method_021e38b0(); void method_021e3a68(); void method_021e40ac(); void method_021e422c(); void method_021e42c0(); void method_021e4608(); void method_021e4714(); void method_021e4be0(); void method_021e5250(); void method_021e583c(); void method_021e5970(); void method_021e5f58(); void method_021e608c(); void method_021e62ac(); void method_021e630c(); void method_021e74ec(); void method_021e7d88(); void method_021e7da8(); void method_021e7f18(); void method_021e8024(); void method_021e809c(); void method_021e80c0(); void method_021e8188(); void method_021e8250(); void method_021e8274(); void method_021e8338(); void method_021e8404(); void method_021e845c(); void method_021e855c(); void method_021e86a4(); void method_021e872c(); void method_021e88ec(); void method_021e8af0(); void method_021e8bb4(); void method_021e8c84(); void method_021e8d08(); void method_021e8d80(); void method_021e8ee0(); void method_021e9040(); void method_021e90f0(); void method_021e920c(); void method_021e921c(); void method_021e922c(); void method_021e93d4(); void method_021e943c(); void method_021e94c8(); void method_021e983c(); void method_021e98ac(); void method_021e98e0(); void method_021e992c(); void method_021e9948(); void method_021e9d0c(); void method_021e9d6c(); void method_021e9f38(); void method_021e9f94(); void method_021ea030(); void method_021ea0a4(); void method_021ea204(); void method_021ea530(); void method_021ea67c(); void method_021ea7a4(); void method_021ea85c(); void method_021ea970(); void method_021ea9f0(); void method_021eaa8c(); void method_021eac24(); void method_021eacf4(); void method_021ead0c(); void method_021eae04(); void method_021eaed4(); void method_021eb174(); void method_021eb220(); void method_021eb30c(); void method_021eb648(); void method_021eb874(); void method_021ebe20(); void method_021ec05c(); void method_021ecc10(); void method_021edf18(); void method_021ef828(); void method_021ef94c(); void method_021efb04(); void method_021efb48(); void method_021efc28(); void method_021efcd8(); void method_021efe10(); void method_021efec4(); void method_021eff6c(); void method_021effb0(); void method_021effe8(); void method_021f0008(); void method_021f0064(); void method_021f00d0(); void method_021f019c(); void method_021f020c(); void method_021f0308(); void method_021f03ec(); void method_021f0454(); void method_021f0494(); void method_021f0550(); void method_021f0574(); void method_021f0770(); void method_021f0858(); void method_021f0b78(); void method_021f0be0(); void method_021f0c5c(); void method_021f0ce0(); void method_021f0d80(); void method_021f1108(); void method_021f125c(); void method_022035dc(); void method_022036f0(); void method_02203a20(); void method_02203fc4(); void method_02204a00(); void method_02204ce8(); void method_02205014(); void method_022051d8(); };
typedef void (Base::*BaseMethod)();
typedef void (Owner::*OwnerMethod)();
#pragma force_active on
static const OwnerMethod callback_0220b650 = &Owner::method_021f0308;
static const OwnerMethod callback_0220b620 = &Owner::method_02204ce8;
static const OwnerMethod callback_0220b628 = &Owner::method_021e74ec;
static const OwnerMethod callback_0220b658 = &Owner::method_021e8250;
static const OwnerMethod callback_0220b5f8 = &Owner::method_021e855c;
static const OwnerMethod callback_0220b648 = &Owner::method_021e74ec;
static const OwnerMethod callback_0220b630 = &Owner::method_021e921c;
static const OwnerMethod callback_0220b638 = &Owner::method_021e74ec;
static const OwnerMethod callback_0220b618 = &Owner::method_021e8188;
static const OwnerMethod callback_0220b600 = &Owner::method_021e8338;
static const OwnerMethod callback_0220b610 = &Owner::method_021e855c;
static const OwnerMethod callback_0220b640 = &Owner::method_021e4be0;
static const OwnerMethod callback_0220b5f0 = &Owner::method_021e855c;
static const OwnerMethod callback_0220b608 = &Owner::method_021e855c;
static const OwnerMethod callback_0220b5e0 = &Owner::method_021e8404;
static const OwnerMethod callback_0220b5e8 = &Owner::method_021e855c;
static const OwnerMethod callback_0220be48 = &Owner::method_021e855c;
static const OwnerMethod callback_0220be40 = &Owner::method_021e855c;
static const OwnerMethod callback_0220be38 = &Owner::method_021e855c;
static const OwnerMethod callback_0220be30 = &Owner::method_021e330c;
static const OwnerMethod callback_0220be28 = &Owner::method_021e94c8;
static const OwnerMethod callback_0220be20 = &Owner::method_021e855c;
static const OwnerMethod callback_0220be18 = &Owner::method_021eb220;
static const OwnerMethod callback_0220be10 = &Owner::method_021e330c;
static const OwnerMethod callback_0220be08 = &Owner::method_021e94c8;
static const OwnerMethod callback_0220be00 = &Owner::method_021e855c;
static const OwnerMethod callback_0220bdf8 = &Owner::method_021ecc10;
static const OwnerMethod callback_0220bdf0 = &Owner::method_021e330c;
static const OwnerMethod callback_0220bde8 = &Owner::method_021e3728;
static const OwnerMethod callback_0220bde0 = &Owner::method_021e855c;
static const OwnerMethod callback_0220bdd8 = &Owner::method_021e855c;
static const OwnerMethod callback_0220bdd0 = &Owner::method_021e86a4;
static const OwnerMethod callback_0220bdc8 = &Owner::method_021e88ec;
static const OwnerMethod callback_0220bdc0 = &Owner::method_021e88ec;
static const OwnerMethod callback_0220bdb8 = &Owner::method_021e88ec;
static const OwnerMethod callback_0220bdb0 = &Owner::method_021e88ec;
static const OwnerMethod callback_0220bda8 = &Owner::method_021e88ec;
static const OwnerMethod callback_0220bda0 = &Owner::method_02203fc4;
static const OwnerMethod callback_0220bd98 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd90 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd88 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd80 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd78 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd70 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd68 = &Owner::method_021eb220;
static const OwnerMethod callback_0220bd60 = &Owner::method_02203a20;
static const OwnerMethod callback_0220bd58 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd50 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd48 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd40 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bd38 = &Owner::method_021e7d88;
static const OwnerMethod callback_0220bd30 = &Owner::method_021e62ac;
static const OwnerMethod callback_0220bd28 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bd20 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bd18 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bd10 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bd08 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bd00 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bcf8 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bcf0 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bce8 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220bce0 = &Owner::method_021e330c;
static const OwnerMethod callback_0220bcd8 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bcd0 = &Owner::method_021e8af0;
static const OwnerMethod callback_0220bcc8 = &Owner::method_021e8ee0;
static const OwnerMethod callback_0220bcc0 = &Owner::method_021e8ee0;
static const OwnerMethod callback_0220bcb8 = &Owner::method_022036f0;
static const OwnerMethod callback_0220bcb0 = &Owner::method_021e8bb4;
static const OwnerMethod callback_0220bca8 = &Owner::method_021e8bb4;
static const OwnerMethod callback_0220bca0 = &Owner::method_021e8bb4;
static const OwnerMethod callback_0220bc98 = &Owner::method_021e8bb4;
static const OwnerMethod callback_0220bc90 = &Owner::method_021edf18;
static const OwnerMethod callback_0220bc88 = &Owner::method_021e8c84;
static const OwnerMethod callback_0220bc80 = &Owner::method_021e8c84;
static const OwnerMethod callback_0220bc78 = &Owner::method_021e8c84;
static const OwnerMethod callback_0220bc70 = &Owner::method_021e8d08;
static const OwnerMethod callback_0220bc68 = &Owner::method_021e8d08;
static const OwnerMethod callback_0220bc60 = &Owner::method_021e8d08;
static const OwnerMethod callback_0220bc58 = &Owner::method_021e8d08;
static const OwnerMethod callback_0220bc50 = &Owner::method_021e8d08;
static const OwnerMethod callback_0220bc48 = &Owner::method_021e93d4;
static const OwnerMethod callback_0220bc40 = &Owner::method_021f0008;
static const OwnerMethod callback_0220bc38 = &Owner::method_021f0064;
static const OwnerMethod callback_0220bc30 = &Owner::method_021ef94c;
static const OwnerMethod callback_0220bc28 = &Owner::method_021ea0a4;
static const OwnerMethod callback_0220bc20 = &Owner::method_021f019c;
static const OwnerMethod callback_0220bc18 = &Owner::method_021f0064;
static const OwnerMethod callback_0220bc10 = &Owner::method_02203fc4;
static const OwnerMethod callback_0220bc08 = &Owner::method_021f0064;
static const OwnerMethod callback_0220bc00 = &Owner::method_021ea0a4;
static const OwnerMethod callback_0220bbf8 = &Owner::method_021f020c;
static const OwnerMethod callback_0220bbf0 = &Owner::method_021ea0a4;
static const OwnerMethod callback_0220bbe8 = &Owner::method_021f0550;
static const OwnerMethod callback_0220bbe0 = &Owner::method_021ea970;
static const OwnerMethod callback_0220bbd8 = &Owner::method_021f0574;
static const OwnerMethod callback_0220bbd0 = &Owner::method_021f0770;
static const OwnerMethod callback_0220bbc8 = &Owner::method_021ea9f0;
static const OwnerMethod callback_0220bbc0 = &Owner::method_021e90f0;
static const OwnerMethod callback_0220bbb8 = &Owner::method_021e90f0;
static const OwnerMethod callback_0220bbb0 = &Owner::method_02203a20;
static const OwnerMethod callback_0220bba8 = &Owner::method_021e90f0;
static const OwnerMethod callback_0220bba0 = &Owner::method_021e90f0;
static const OwnerMethod callback_0220bb98 = &Owner::method_021eacf4;
static const OwnerMethod callback_0220bb90 = &Owner::method_021e9040;
static const OwnerMethod callback_0220bb88 = &Owner::method_021e9040;
static const OwnerMethod callback_0220bb80 = &Owner::method_021e9040;
static const OwnerMethod callback_0220bb78 = &Owner::method_021e9040;
static const OwnerMethod callback_0220bb70 = &Owner::method_021e9040;
static const OwnerMethod callback_0220bb68 = &Owner::method_021e9040;
static const OwnerMethod callback_0220bb60 = &Owner::method_021e9040;
static const OwnerMethod callback_0220bb58 = &Owner::method_021e9040;
static const OwnerMethod callback_0220bb50 = &Owner::method_021e40ac;
static const OwnerMethod callback_0220bb48 = &Owner::method_022036f0;
static const OwnerMethod callback_0220bb40 = &Owner::method_021e845c;
static const OwnerMethod callback_0220bb38 = &Owner::method_021e9f38;
static const OwnerMethod callback_0220bb30 = &Owner::method_021e922c;
static const OwnerMethod callback_0220bb28 = &Owner::method_021e922c;
static const OwnerMethod callback_0220bb20 = &Owner::method_021e8404;
static const OwnerMethod callback_0220bb18 = &Owner::method_021eaed4;
static const OwnerMethod callback_0220bb10 = &Owner::method_021eff6c;
static const OwnerMethod callback_0220bb08 = &Owner::method_021eff6c;
static const OwnerMethod callback_0220bb00 = &Owner::method_021effb0;
static const OwnerMethod callback_0220baf8 = &Owner::method_021effb0;
static const OwnerMethod callback_0220baf0 = &Owner::method_021effe8;
static const OwnerMethod callback_0220bae8 = &Owner::method_021effe8;
static const OwnerMethod callback_0220bae0 = &Owner::method_021eac24;
static const OwnerMethod callback_0220bad8 = &Owner::method_021e8338;
static const OwnerMethod callback_0220bad0 = &Owner::method_021e5250;
static const OwnerMethod callback_0220bac8 = &Owner::method_021e9f38;
static const OwnerMethod callback_0220bac0 = &Owner::method_021e943c;
static const OwnerMethod callback_0220bab8 = &Owner::method_021f0308;
static const OwnerMethod callback_0220bab0 = &Owner::method_021f0be0;
static const OwnerMethod callback_0220baa8 = &Owner::method_021f03ec;
static const OwnerMethod callback_0220baa0 = &Owner::method_021f0494;
static const OwnerMethod callback_0220ba98 = &Owner::method_021e4714;
static const OwnerMethod callback_0220ba90 = &Owner::method_021eb648;
static const OwnerMethod callback_0220ba88 = &Owner::method_021f0858;
static const OwnerMethod callback_0220ba80 = &Owner::method_021eb874;
static const OwnerMethod callback_0220ba78 = &Owner::method_021ebe20;
static const OwnerMethod callback_0220ba70 = &Owner::method_021f0d80;
static const OwnerMethod callback_0220ba68 = &Owner::method_021f1108;
static const OwnerMethod callback_0220ba60 = &Owner::method_021f125c;
static const OwnerMethod callback_0220ba58 = &Owner::method_021f125c;
static const OwnerMethod callback_0220ba50 = &Owner::method_021e943c;
static const OwnerMethod callback_0220ba48 = &Owner::method_021e943c;
static const OwnerMethod callback_0220ba40 = &Owner::method_021e330c;
static const OwnerMethod callback_0220ba38 = &Owner::method_021e98e0;
static const OwnerMethod callback_0220ba30 = &Owner::method_021e330c;
static const OwnerMethod callback_0220ba28 = &Owner::method_021e943c;
static const OwnerMethod callback_0220ba20 = &Owner::method_021eb174;
static const OwnerMethod callback_0220ba18 = &Owner::method_021ea67c;
static const OwnerMethod callback_0220ba10 = &Owner::method_021efc28;
static const OwnerMethod callback_0220ba08 = &Owner::method_021ec05c;
static const OwnerMethod callback_0220ba00 = &Owner::method_022036f0;
static const OwnerMethod callback_0220b9f8 = &Owner::method_021e422c;
static const OwnerMethod callback_0220b9f0 = &Owner::method_021ec05c;
static const OwnerMethod callback_0220b9e8 = &Owner::method_021e330c;
static const OwnerMethod callback_0220b9e0 = &Owner::method_021e94c8;
static const OwnerMethod callback_0220b9d8 = &Owner::method_021e330c;
static const OwnerMethod callback_0220b9d0 = &Owner::method_021e94c8;
static const OwnerMethod callback_0220b9c8 = &Owner::method_021ecc10;
static const OwnerMethod callback_0220b9c0 = &Owner::method_021e3578;
static const OwnerMethod callback_0220b9b8 = &Owner::method_021f00d0;
static const OwnerMethod callback_0220b9b0 = &Owner::method_021e74ec;
static const OwnerMethod callback_0220b9a8 = &Owner::method_021f020c;
static const OwnerMethod callback_0220b9a0 = &Owner::method_021e94c8;
static const OwnerMethod callback_0220b998 = &Owner::method_021e330c;
static const OwnerMethod callback_0220b990 = &Owner::method_021e5f58;
static const OwnerMethod callback_0220b988 = &Owner::method_021eb220;
static const OwnerMethod callback_0220b980 = &Owner::method_021edf18;
static const OwnerMethod callback_0220b978 = &Owner::method_02203a20;
static const OwnerMethod callback_0220b970 = &Owner::method_021e583c;
static const OwnerMethod callback_0220b968 = &Owner::method_021e7f18;
static const OwnerMethod callback_0220b960 = &Owner::method_021eb174;
static const OwnerMethod callback_0220b958 = &Owner::method_021e88ec;
static const OwnerMethod callback_0220b950 = &Owner::method_02203fc4;
static const OwnerMethod callback_0220b948 = &Owner::method_021e8d80;
static const OwnerMethod callback_0220b940 = &Owner::method_021e9948;
static const OwnerMethod callback_0220b938 = &Owner::method_021e330c;
static const OwnerMethod callback_0220b930 = &Owner::method_021e809c;
static const OwnerMethod callback_0220b928 = &Owner::method_021e330c;
static const OwnerMethod callback_0220b920 = &Owner::method_021eb220;
static const OwnerMethod callback_0220b918 = &Owner::method_021e8ee0;
static const OwnerMethod callback_0220b910 = &Owner::method_022036f0;
static const OwnerMethod callback_0220b908 = &Owner::method_021efb04;
static const OwnerMethod callback_0220b900 = &Owner::method_021efe10;
static const OwnerMethod callback_0220b8f8 = &Owner::method_02203a20;
static const OwnerMethod callback_0220b8f0 = &Owner::method_02203fc4;
static const OwnerMethod callback_0220b8e8 = &Owner::method_021ea85c;
static const OwnerMethod callback_0220b8e0 = &Owner::method_021ea530;
static const OwnerMethod callback_0220b8d8 = &Owner::method_021ea530;
static const OwnerMethod callback_0220b8d0 = &Owner::method_021e9f38;
static const OwnerMethod callback_0220b8c8 = &Owner::method_021e4714;
static const OwnerMethod callback_0220b8c0 = &Owner::method_021e9f38;
static const OwnerMethod callback_0220b8b8 = &Owner::method_021f0008;
static const OwnerMethod callback_0220b8b0 = &Owner::method_021e9d6c;
static const OwnerMethod callback_0220b8a8 = &Owner::method_021e33f8;
static const OwnerMethod callback_0220b8a0 = &Owner::method_021e9d0c;
static const OwnerMethod callback_0220b898 = &Owner::method_021ea970;
static const OwnerMethod callback_0220b890 = &Owner::method_021e9d0c;
static const OwnerMethod callback_0220b888 = &Owner::method_021e90f0;
static const OwnerMethod callback_0220b880 = &Owner::method_021ea970;
static const OwnerMethod callback_0220b878 = &Owner::method_021e9d0c;
static const OwnerMethod callback_0220b870 = &Owner::method_021e983c;
static const OwnerMethod callback_0220b868 = &Owner::method_021e98ac;
static const OwnerMethod callback_0220b860 = &Owner::method_022035dc;
static const OwnerMethod callback_0220b858 = &Owner::method_021f0454;
static const OwnerMethod callback_0220b850 = &Owner::method_021e8024;
static const OwnerMethod callback_0220b848 = &Owner::method_021f0c5c;
static const OwnerMethod callback_0220b840 = &Owner::method_021ea030;
static const OwnerMethod callback_0220b838 = &Owner::method_021ea7a4;
static const OwnerMethod callback_0220b830 = &Owner::method_021ead0c;
static const OwnerMethod callback_0220b828 = &Owner::method_021f0b78;
static const OwnerMethod callback_0220b820 = &Owner::method_021f0be0;
static const OwnerMethod callback_0220b818 = &Owner::method_021f00d0;
static const OwnerMethod callback_0220b810 = &Owner::method_021e8274;
static const OwnerMethod callback_0220b808 = &Owner::method_021e4608;
static const OwnerMethod callback_0220b800 = &Owner::method_021e9f94;
static const OwnerMethod callback_0220b7f8 = &Owner::method_021f0494;
static const OwnerMethod callback_0220b7f0 = &Owner::method_021f0ce0;
static const OwnerMethod callback_0220b7e8 = &Owner::method_021eb30c;
static const OwnerMethod callback_0220b7e0 = &Owner::method_022036f0;
static const OwnerMethod callback_0220b7d8 = &Owner::method_021ecc10;
static const OwnerMethod callback_0220b7d0 = &Owner::method_021edf18;
static const OwnerMethod callback_0220b7c8 = &Owner::method_02205014;
static const OwnerMethod callback_0220b7c0 = &Owner::method_021e992c;
static const OwnerMethod callback_0220b7b8 = &Owner::method_021eae04;
static const OwnerMethod callback_0220b7b0 = &Owner::method_021e38b0;
static const OwnerMethod callback_0220b7a8 = &Owner::method_021eb220;
static const OwnerMethod callback_0220b7a0 = &Owner::method_021ec05c;
static const OwnerMethod callback_0220b798 = &Owner::method_021eb174;
static const OwnerMethod callback_0220b790 = &Owner::method_021e7da8;
static const OwnerMethod callback_0220b788 = &Owner::method_021e8274;
static const OwnerMethod callback_0220b780 = &Owner::method_021e608c;
static const OwnerMethod callback_0220b778 = &Owner::method_021e3a68;
static const OwnerMethod callback_0220b770 = &Owner::method_021e330c;
static const OwnerMethod callback_0220b768 = &Owner::method_021e5970;
static const OwnerMethod callback_0220b760 = &Owner::method_021e630c;
static const OwnerMethod callback_0220b758 = &Owner::method_021e630c;
static const OwnerMethod callback_0220b750 = &Owner::method_021ef828;
static const OwnerMethod callback_0220b748 = &Owner::method_021eb174;
static const OwnerMethod callback_0220b740 = &Owner::method_021efb04;
static const OwnerMethod callback_0220b738 = &Owner::method_021e8ee0;
static const OwnerMethod callback_0220b730 = &Owner::method_021eb174;
static const OwnerMethod callback_0220b728 = &Owner::method_021efb48;
static const OwnerMethod callback_0220b720 = &Owner::method_021efec4;
static const OwnerMethod callback_0220b718 = &Owner::method_021e630c;
static const OwnerMethod callback_0220b710 = &Owner::method_021ea204;
static const OwnerMethod callback_0220b708 = &Owner::method_021e74ec;
static const OwnerMethod callback_0220b700 = &Owner::method_021e4714;
static const OwnerMethod callback_0220b6f8 = &Owner::method_021eaa8c;
static const OwnerMethod callback_0220b6f0 = &Owner::method_021e331c;
static const OwnerMethod callback_0220b6e8 = &Owner::method_021e9d0c;
static const OwnerMethod callback_0220b6e0 = &Owner::method_021e9f38;
static const OwnerMethod callback_0220b6d8 = &Owner::method_021e80c0;
static const OwnerMethod callback_0220b6d0 = &Owner::method_02204ce8;
static const OwnerMethod callback_0220b6c8 = &Owner::method_02204a00;
static const OwnerMethod callback_0220b6c0 = &Owner::method_021f0c5c;
static const OwnerMethod callback_0220b6b8 = &Owner::method_021efcd8;
static const OwnerMethod callback_0220b6b0 = &Owner::method_021f0ce0;
static const OwnerMethod callback_0220b6a8 = &Owner::method_021eb30c;
static const OwnerMethod callback_0220b6a0 = &Owner::method_022051d8;
static const OwnerMethod callback_0220b698 = &Owner::method_021e3728;
static const OwnerMethod callback_0220b690 = &Owner::method_021f0b78;
static const OwnerMethod callback_0220b688 = &Owner::method_021e855c;
static const OwnerMethod callback_0220b680 = &Owner::method_021e855c;
static const OwnerMethod callback_0220b678 = &Owner::method_021e920c;
static const OwnerMethod callback_0220b670 = &Owner::method_021e855c;
static const OwnerMethod callback_0220b668 = &Owner::method_021e872c;
static const OwnerMethod callback_0220b660 = &Owner::method_021e42c0;
#pragma force_active reset
extern "C" BaseMethod target_020bfc00;
struct Event_0220d9b0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[14];
    BaseMethod action_472;
    unsigned fields_480[14];
    BaseMethod action_536;
    unsigned fields_544[14];
    BaseMethod action_600;
    unsigned fields_608[14];
    BaseMethod action_664;
    unsigned fields_672[14];
    BaseMethod action_728;
    unsigned fields_736[14];
    BaseMethod action_792;
    unsigned fields_800[14];
    BaseMethod action_856;
    unsigned fields_864[14];
    BaseMethod action_920;
    unsigned fields_928[14];
    BaseMethod action_984;
    unsigned fields_992[14];
    BaseMethod action_1048;
    unsigned fields_1056[14];
    BaseMethod action_1112;
    unsigned fields_1120[14];
    BaseMethod action_1176;
    unsigned fields_1184[14];
    BaseMethod action_1240;
    unsigned fields_1248[14];
    BaseMethod action_1304;
    unsigned fields_1312[14];
    BaseMethod action_1368;
    unsigned fields_1376[14];
    BaseMethod action_1432;
    unsigned fields_1440[14];
    BaseMethod action_1496;
    unsigned fields_1504[14];
    BaseMethod action_1560;
    unsigned fields_1568[14];
    BaseMethod action_1624;
    unsigned fields_1632[14];
    BaseMethod action_1688;
    unsigned fields_1696[14];
    BaseMethod action_1752;
    unsigned fields_1760[14];
    BaseMethod action_1816;
    unsigned fields_1824[14];
    BaseMethod action_1880;
    unsigned fields_1888[8];
};
#pragma define_section TABLE_0220d9b0 ".wwdata.0220d9b0" abs32 RW
#pragma section TABLE_0220d9b0 begin
extern "C" { const Event_0220d9b0 target_0220d9b0[] = {
    {{0x100010u, 0xa0a00b1u, 0x7fu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220b6f0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0xa0a00b1u, 0x7b007fu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220b8a8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0xa0a00b1u, 0x7du, 0x0u, 0xffffffffu, 0xaeu}, static_cast<BaseMethod>(callback_0220b9c0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xf40010u, 0xa0a000au, 0x59u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220b698), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xbb0010u, 0xc28000eu, 0xceu, 0x0u, 0x15001eu, 0x5u}, static_cast<BaseMethod>(callback_0220b7b0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xf10010u, 0xa0a0098u, 0xcbu, 0x0u, 0x150018u, 0x5u}, static_cast<BaseMethod>(callback_0220b778), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x81u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220ba98), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x83u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220b700), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x8au, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220b8c8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xea0010u, 0x81200b5u, 0x0u, 0x0u, 0xffffffffu, 0x28u}, static_cast<BaseMethod>(callback_0220b758), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xea0010u, 0x812000au, 0x0u, 0x0u, 0xffffffffu, 0x28u}, static_cast<BaseMethod>(callback_0220b718), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x81200b5u, 0x6u, 0x0u, 0xffffffffu, 0x29u}, static_cast<BaseMethod>(callback_0220b708), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x812000au, 0x6u, 0x0u, 0xffffffffu, 0x29u}, static_cast<BaseMethod>(callback_0220b638), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x81200b5u, 0x3u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220b648), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x812000au, 0x3u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220b628), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9c0010u, 0x81200b5u, 0xcu, 0x0u, 0xffffffffu, 0xau}, static_cast<BaseMethod>(callback_0220b760), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x640010u, 0x81200b5u, 0xeu, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220b9b0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x84000cau, 0x8eu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220b790), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0x80c00b5u, 0x97u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220b968), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa00010u, 0x81800b5u, 0x85u, 0x0u, 0xffffffffu, 0xbu}, static_cast<BaseMethod>(callback_0220b640), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3b0010u, 0xa0a00b5u, 0xf5u, 0x0u, 0xffffffffu, 0xe1u}, static_cast<BaseMethod>(callback_0220bad0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0xa0a00b5u, 0xf7u, 0x0u, 0xffffffffu, 0xe2u}, static_cast<BaseMethod>(callback_0220b768), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x6c0010u, 0xa0a00b5u, 0xf9u, 0x0u, 0xffffffffu, 0xe3u}, static_cast<BaseMethod>(callback_0220b780), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0xe0e000eu, 0xedu, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220b850), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0x90d0045u, 0xefu, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220b6d8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0x90d0060u, 0xf1u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220b618), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x480010u, 0x918000eu, 0xc7u, 0x0u, 0x150012u, 0xdu}, static_cast<BaseMethod>(callback_0220b788), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x780010u, 0x918000eu, 0xc9u, 0x0u, 0x150011u, 0xdu}, static_cast<BaseMethod>(callback_0220bad8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xea0010u, 0x81200b5u, 0x0u, 0x0u, 0xffffffffu, 0x8u}, static_cast<BaseMethod>(callback_0220bdd0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x81200b5u, 0x3u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220b668), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d9b0 end
struct Event_0220cc30 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[78];
    BaseMethod action_472;
    BaseMethod action_480;
    unsigned fields_488[6];
};
#pragma define_section TABLE_0220cc30 ".wwdata.0220cc30" abs32 RW
#pragma section TABLE_0220cc30 begin
extern "C" { const Event_0220cc30 target_0220cc30[] = {
    {{0x300010u, 0xa0a00b1u, 0x9bu, 0x0u, 0x15001du, 0x5u}, static_cast<BaseMethod>(callback_0220bb50), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x420010u, 0xa0a00b1u, 0x9d0099u, 0x0u, 0x150014u, 0x5u}, static_cast<BaseMethod>(callback_0220b660), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x590010u, 0xa0a00b1u, 0xd200d0u, 0x0u, 0x150030u, 0x5u}, static_cast<BaseMethod>(callback_0220b808), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa00010u, 0xb8u, 0xd6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x860010u, 0xa9u, 0x68u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa00010u, 0xa9u, 0x6au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xba0010u, 0xa9u, 0x6cu, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa00010u, 0xa0a00b6u, 0xd7u, 0x0u, 0x150019u, 0x5u}, static_cast<BaseMethod>(callback_0220b678), static_cast<BaseMethod>(callback_0220b630), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220cc30 end
struct Event_0220beb0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[8];
};
#pragma define_section TABLE_0220beb0 ".wwdata.0220beb0" abs32 RW
#pragma section TABLE_0220beb0 begin
extern "C" { const Event_0220beb0 target_0220beb0[] = {
    {{0x400010u, 0x910000eu, 0xc7u, 0x0u, 0xffffffffu, 0xdu}, static_cast<BaseMethod>(callback_0220b810), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x600010u, 0x910000eu, 0xc9u, 0x0u, 0xffffffffu, 0xdu}, static_cast<BaseMethod>(callback_0220b600), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220beb0 end
struct Event_0220e130 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[14];
    BaseMethod action_472;
    unsigned fields_480[14];
    BaseMethod action_536;
    unsigned fields_544[14];
    BaseMethod action_600;
    unsigned fields_608[14];
    BaseMethod action_664;
    unsigned fields_672[14];
    BaseMethod action_728;
    unsigned fields_736[14];
    BaseMethod action_792;
    unsigned fields_800[14];
    BaseMethod action_856;
    unsigned fields_864[14];
    BaseMethod action_920;
    unsigned fields_928[14];
    BaseMethod action_984;
    unsigned fields_992[30];
    BaseMethod action_1112;
    unsigned fields_1120[14];
    BaseMethod action_1176;
    unsigned fields_1184[14];
    BaseMethod action_1240;
    unsigned fields_1248[14];
    BaseMethod action_1304;
    unsigned fields_1312[14];
    BaseMethod action_1368;
    unsigned fields_1376[14];
    BaseMethod action_1432;
    unsigned fields_1440[14];
    BaseMethod action_1496;
    unsigned fields_1504[14];
    BaseMethod action_1560;
    unsigned fields_1568[14];
    BaseMethod action_1624;
    unsigned fields_1632[14];
    BaseMethod action_1688;
    unsigned fields_1696[14];
    BaseMethod action_1752;
    unsigned fields_1760[14];
    BaseMethod action_1816;
    unsigned fields_1824[14];
    BaseMethod action_1880;
    unsigned fields_1888[14];
    BaseMethod action_1944;
    unsigned fields_1952[14];
    BaseMethod action_2008;
    unsigned fields_2016[8];
};
#pragma define_section TABLE_0220e130 ".wwdata.0220e130" abs32 RW
#pragma section TABLE_0220e130 begin
extern "C" { const Event_0220e130 target_0220e130[] = {
    {{0x800010u, 0x40600060u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b5e0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x909004cu, 0x480038u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bdd8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x690010u, 0x909004cu, 0x480039u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bde0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x820010u, 0x909004cu, 0x48003au, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b670), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9b0010u, 0x909004cu, 0x48003bu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220be00), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x909004cu, 0x48003cu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b5f8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x9090065u, 0x48003du, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b680), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x690010u, 0x9090065u, 0x48003eu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b688), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x820010u, 0x9090065u, 0x48003fu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220be20), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9b0010u, 0x9090065u, 0x480040u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b608), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x9090065u, 0x480041u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b5e8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x909007eu, 0x480042u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b5f0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x690010u, 0x909007eu, 0x480043u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b610), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x820010u, 0x909007eu, 0x480044u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220be48), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9b0010u, 0x909007eu, 0x480045u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220be40), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x909007eu, 0x480046u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220be38), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x4cu, 0x4du, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x560010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x6f0010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x880010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa10010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xba0010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x560010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x6f0010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x880010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa10010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xba0010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x560010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x6f0010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x880010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa10010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xba0010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020bfc00, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220e130 end
struct Event_0220c870 {
    unsigned fields_0[102];
    BaseMethod action_408;
    unsigned fields_416[8];
};
#pragma define_section TABLE_0220c870 ".wwdata.0220c870" abs32 RW
#pragma section TABLE_0220c870 begin
extern "C" { const Event_0220c870 target_0220c870[] = {
    {{0x1000010u, 0x3eu, 0x5bu, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x20u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x40u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x60u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x80u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0xa0u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x80c000fu, 0x5du, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bde8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220c870 end
struct Event_0220ca30 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[8];
};
#pragma define_section TABLE_0220ca30 ".wwdata.0220ca30" abs32 RW
#pragma section TABLE_0220ca30 begin
extern "C" { const Event_0220ca30 target_0220ca30[] = {
    {{0x800010u, 0x86c0028u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b958), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c003cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bdc8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c0050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bdc0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c0064u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bdb8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c0078u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bdb0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c008cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bda8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220ca30 end
struct Event_0220d670 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[14];
    BaseMethod action_472;
    unsigned fields_480[14];
    BaseMethod action_536;
    unsigned fields_544[14];
    BaseMethod action_600;
    unsigned fields_608[14];
    BaseMethod action_664;
    unsigned fields_672[14];
    BaseMethod action_728;
    unsigned fields_736[8];
};
#pragma define_section TABLE_0220d670 ".wwdata.0220d670" abs32 RW
#pragma section TABLE_0220d670 begin
extern "C" { const Event_0220d670 target_0220d670[] = {
    {{0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd98), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd90), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd88), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd80), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd78), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd70), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bcd0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bcd8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd50), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd58), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd48), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd40), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d670 end
struct Event_0220d0f0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[14];
    BaseMethod action_472;
    unsigned fields_480[14];
    BaseMethod action_536;
    unsigned fields_544[14];
    BaseMethod action_600;
    unsigned fields_608[8];
};
#pragma define_section TABLE_0220d0f0 ".wwdata.0220d0f0" abs32 RW
#pragma section TABLE_0220d0f0 begin
extern "C" { const Event_0220d0f0 target_0220d0f0[] = {
    {{0x4c0010u, 0x830002cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b948), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x830002cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd28), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4c0010u, 0x8300044u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd20), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x8300044u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd18), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4c0010u, 0x830005cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd10), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x830005cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd08), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4c0010u, 0x8300074u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bd00), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x8300074u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bcf8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4c0010u, 0x830008cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bcf0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x830008cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bce8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d0f0 end
struct Event_0220c2f0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[8];
};
#pragma define_section TABLE_0220c2f0 ".wwdata.0220c2f0" abs32 RW
#pragma section TABLE_0220c2f0 begin
extern "C" { const Event_0220c2f0 target_0220c2f0[] = {
    {{0x800010u, 0x864002cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b918), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8640044u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b738), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x864005cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bcc8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8640074u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bcc0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220c2f0 end
struct Event_0220e930 {
    unsigned fields_0[326];
    BaseMethod action_1304;
    unsigned fields_1312[14];
    BaseMethod action_1368;
    unsigned fields_1376[14];
    BaseMethod action_1432;
    unsigned fields_1440[14];
    BaseMethod action_1496;
    unsigned fields_1504[8];
};
#pragma define_section TABLE_0220e930 ".wwdata.0220e930" abs32 RW
#pragma section TABLE_0220e930 begin
extern "C" { const Event_0220e930 target_0220e930[] = {
    {{0x580010u, 0x3du, 0xe5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x3du, 0xe6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x3du, 0xe7u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x3du, 0xe8u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x3du, 0xe5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x3du, 0xe6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x3du, 0xe7u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x3du, 0xe8u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8du, 0xe5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8du, 0xe6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8du, 0xe7u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8du, 0xe8u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x8du, 0xe5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x8du, 0xe6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x8du, 0xe7u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x8du, 0xe8u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x5d0010u, 0x3du, 0x73u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xae0010u, 0x3du, 0x73u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x5d0010u, 0x8du, 0x73u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xae0010u, 0x8du, 0x73u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x2025003du, 0x75u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bcb0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x2025003du, 0x75u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bca8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x2025008du, 0x75u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bca0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x2025008du, 0x75u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc98), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220e930 end
struct Event_0220ce70 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[14];
    BaseMethod action_472;
    unsigned fields_480[8];
};
#pragma define_section TABLE_0220ce70 ".wwdata.0220ce70" abs32 RW
#pragma section TABLE_0220ce70 begin
extern "C" { const Event_0220ce70 target_0220ce70[] = {
    {{0x3c0010u, 0x8200048u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc88), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8200048u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc80), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xc40010u, 0x8200048u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc78), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x300010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc70), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc68), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc60), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa80010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc58), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd00010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc50), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220ce70 end
struct Event_0220c430 {
    unsigned fields_0[70];
    BaseMethod action_280;
    BaseMethod action_288;
    unsigned fields_296[6];
};
#pragma define_section TABLE_0220c430 ".wwdata.0220c430" abs32 RW
#pragma section TABLE_0220c430 begin
extern "C" { const Event_0220c430 target_0220c430[] = {
    {{0x800010u, 0x60u, 0x36u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x2a0010u, 0x82u, 0xb2u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd00010u, 0x82u, 0xb3u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd60010u, 0x3eu, 0xb5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x230010u, 0xa080072u, 0xa1u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc40), static_cast<BaseMethod>(callback_0220bc38), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220c430 end
struct Event_0220c570 {
    unsigned fields_0[70];
    BaseMethod action_280;
    BaseMethod action_288;
    unsigned fields_296[12];
    BaseMethod action_344;
    BaseMethod action_352;
    unsigned fields_360[6];
};
#pragma define_section TABLE_0220c570 ".wwdata.0220c570" abs32 RW
#pragma section TABLE_0220c570 begin
extern "C" { const Event_0220c570 target_0220c570[] = {
    {{0x800010u, 0x60u, 0x36u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x2a0010u, 0x82u, 0xb2u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd00010u, 0x82u, 0xb3u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd60010u, 0x3eu, 0xb5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1e0010u, 0xa080072u, 0x9fu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bc20), static_cast<BaseMethod>(callback_0220bc18), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x230010u, 0xa080072u, 0xa1u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b8b8), static_cast<BaseMethod>(callback_0220bc08), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220c570 end
struct Event_0220c038 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[8];
};
#pragma define_section TABLE_0220c038 ".wwdata.0220c038" abs32 RW
#pragma section TABLE_0220c038 begin
extern "C" { const Event_0220c038 target_0220c038[] = {
    {{0x800010u, 0x60800060u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bbe8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220c038 end
struct Event_0220be70 {
    unsigned fields_0[6];
    BaseMethod action_24;
    BaseMethod action_32;
    unsigned fields_40[6];
};
#pragma define_section TABLE_0220be70 ".wwdata.0220be70" abs32 RW
#pragma section TABLE_0220be70 begin
extern "C" { const Event_0220be70 target_0220be70[] = {
    {{0x800010u, 0x80800060u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bbd8), static_cast<BaseMethod>(callback_0220bbd0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220be70 end
struct Event_0220c6f0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[8];
};
#pragma define_section TABLE_0220c6f0 ".wwdata.0220c6f0" abs32 RW
#pragma section TABLE_0220c6f0 begin
extern "C" { const Event_0220c6f0 target_0220c6f0[] = {
    {{0x280010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bbc0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x540010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bbb8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220b888), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xac0010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bba8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd80010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bba0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220c6f0 end
struct Event_0220d3b0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[14];
    BaseMethod action_472;
    unsigned fields_480[8];
};
#pragma define_section TABLE_0220d3b0 ".wwdata.0220d3b0" abs32 RW
#pragma section TABLE_0220d3b0 begin
extern "C" { const Event_0220d3b0 target_0220d3b0[] = {
    {{0x800010u, 0x8080038u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bb90), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xac0010u, 0x808003cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bb88), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb00010u, 0x8080068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bb80), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xac0010u, 0x8080094u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bb78), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8080098u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bb70), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x540010u, 0x8080094u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bb68), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x8080068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bb60), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x540010u, 0x808003cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220bb58), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d3b0 end
