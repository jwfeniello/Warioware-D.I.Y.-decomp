/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov003_021df8f0 ov003_021df8f0_usa_member_profile
#define LoadSceneTilesWithAnimation target_021dfa00
/* NAMES END */
struct FirstBase { char padding[56]; };
struct CallbackBase { int state; };
struct CallbackOwner : FirstBase, CallbackBase { int state; };
typedef void (CallbackOwner::*OwnerMethod)();
typedef void (CallbackBase::*BaseMethod)();
struct Table_021dfa00 { OwnerMethod method_0; char reserved_8[24]; OwnerMethod method_20; OwnerMethod method_28; OwnerMethod method_30; OwnerMethod method_38; char reserved_40[8]; OwnerMethod method_48; char reserved_50[8]; OwnerMethod method_58; OwnerMethod method_60; };
extern "C" Table_021dfa00 LoadSceneTilesWithAnimation;
struct Table_021dfda8 { char reserved_0[24]; BaseMethod method_18; char reserved_20[56]; BaseMethod method_58; char reserved_60[56]; BaseMethod method_98; char reserved_a0[56]; BaseMethod method_d8; char reserved_e0[56]; BaseMethod method_118; char reserved_120[56]; BaseMethod method_158; char reserved_160[120]; BaseMethod method_1d8; char reserved_1e0[56]; BaseMethod method_218; };
extern "C" Table_021dfda8 target_021dfda8;
extern "C" void __sinit_ov003_021df8f0() {
    target_021dfda8.method_18 = static_cast<BaseMethod>(LoadSceneTilesWithAnimation.method_48);
    target_021dfda8.method_58 = static_cast<BaseMethod>(LoadSceneTilesWithAnimation.method_20);
    target_021dfda8.method_98 = static_cast<BaseMethod>(LoadSceneTilesWithAnimation.method_58);
    target_021dfda8.method_d8 = static_cast<BaseMethod>(LoadSceneTilesWithAnimation.method_38);
    target_021dfda8.method_118 = static_cast<BaseMethod>(LoadSceneTilesWithAnimation.method_60);
    target_021dfda8.method_158 = static_cast<BaseMethod>(LoadSceneTilesWithAnimation.method_0);
    target_021dfda8.method_1d8 = static_cast<BaseMethod>(LoadSceneTilesWithAnimation.method_28);
    target_021dfda8.method_218 = static_cast<BaseMethod>(LoadSceneTilesWithAnimation.method_30);
}
