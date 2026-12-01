struct FirstBase { char reserved[56]; };
struct Base { int state;  };
struct Owner : FirstBase, Base { int state; void method_021df270(); void method_021df354(); void method_021df380(); };
typedef void (Base::*BaseMethod)();
typedef void (Owner::*OwnerMethod)();
#pragma force_active on
static const OwnerMethod callback_021dfa68 = &Owner::method_021df354;
static const OwnerMethod callback_021dfa78 = &Owner::method_021df270;
static const OwnerMethod callback_021dfa70 = &Owner::method_021df380;
#pragma force_active reset
struct Event_24 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[8];
};
#pragma define_section TABLE_021dfb20 ".wwdata.021dfb20" abs32 RW
#pragma section TABLE_021dfb20 begin
extern "C" { const Event_24 target_021dfb20[] = {
    {{0x320010u, 0xa2800afu, 0x6u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_021dfa68), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
    {{0xcc0010u, 0xa2800afu, 0x4u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_021dfa70), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_021dfb20 end
#pragma define_section TABLE_021dfae0 ".wwdata.021dfae0" abs32 RW
#pragma section TABLE_021dfae0 begin
extern "C" { const Event_24 target_021dfae0[] = {
    {{0x800010u, 0x60800060u, 0xffffu, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_021dfa78), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_021dfae0 end
