/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov020_021e773c ov020_021e773c_usa_member_profile
#define CallWithStoredByte_021e7a94 target_021e7a94
/* NAMES END */
struct FirstBase { char padding[56]; };
struct CallbackBase { int state; };
struct CallbackOwner : FirstBase, CallbackBase { int state; };
typedef void (CallbackOwner::*OwnerMethod)();
typedef void (CallbackBase::*BaseMethod)();
struct Table_021e77e0 { char reserved_0[56]; OwnerMethod method_38; char reserved_40[16]; OwnerMethod method_50; char reserved_58[24]; OwnerMethod method_70; char reserved_78[8]; OwnerMethod method_80; };
extern "C" Table_021e77e0 target_021e77e0;
struct Table_021e790c { char reserved_0[24]; BaseMethod method_18; char reserved_20[56]; BaseMethod method_58; };
extern "C" Table_021e790c target_021e790c;
struct Table_021e7a94 { char reserved_0[88]; BaseMethod method_58; char reserved_60[56]; BaseMethod method_98; };
extern "C" Table_021e7a94 CallWithStoredByte_021e7a94;
extern "C" void __sinit_ov020_021e773c() {
    CallWithStoredByte_021e7a94.method_58 = static_cast<BaseMethod>(target_021e77e0.method_38);
    CallWithStoredByte_021e7a94.method_98 = static_cast<BaseMethod>(target_021e77e0.method_80);
    target_021e790c.method_18 = static_cast<BaseMethod>(target_021e77e0.method_70);
    target_021e790c.method_58 = static_cast<BaseMethod>(target_021e77e0.method_50);
}
