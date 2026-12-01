struct FirstBase { char reserved[56]; };
struct Base { int state;  };
struct Owner : FirstBase, Base { int state; void method_021dff70(); void method_021e0054(); void method_021e0080(); };
typedef void (Base::*BaseMethod)();
typedef void (Owner::*OwnerMethod)();
#pragma force_active on
static const OwnerMethod callback_021e0768 = &Owner::method_021e0054;
static const OwnerMethod callback_021e0778 = &Owner::method_021dff70;
static const OwnerMethod callback_021e0770 = &Owner::method_021e0080;
#pragma force_active reset
struct Event_021e0820 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[8];
};
#pragma define_section TABLE_021e0820 ".wwdata.021e0820" abs32 RW
#pragma section TABLE_021e0820 begin
extern "C" { const Event_021e0820 target_021e0820[] = {
    {{0x320010u, 0xa2800afu, 0x6u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_021e0768), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xcc0010u, 0xa2800afu, 0x4u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_021e0770), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_021e0820 end
struct Event_021e07e0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[8];
};
#pragma define_section TABLE_021e07e0 ".wwdata.021e07e0" abs32 RW
#pragma section TABLE_021e07e0 begin
extern "C" { const Event_021e07e0 target_021e07e0[] = {
    {{0x800010u, 0x60800060u, 0xffffu, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_021e0778), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_021e07e0 end
