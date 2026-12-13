/* The staff roll's (ov011) member-function tables, filled at start-up
 * by __sinit_ov011_021e5a54. Owner stands for StaffRoll
 * (wwdiy/staff_roll.h) and Base for its control at 0x38; the method
 * names are the link names of the functions.
 *
 * callback_021e5b20..5b60 are gStaffSteps[0..8] (enum StaffStep):
 * ToggleSceneView, the hanging figure's poke (twice),
 * ExitSceneAndCommitSave, ResetSceneSelectionState,
 * ActivateEntryAndResetCursor, StartSceneFadeAndSetCursor,
 * ExitSceneAndCommitSave, ActivateEntryOnceAndResetPos. Entry 9
 * (ExitSceneAndCommitSave) is not set here.
 *
 * The three tables are sprite layouts (MenuLayout in wwdiy/menu_ui.h,
 * 0x40 bytes each, the press handler at +0x18):
 * data_ov011_021e5c84 the pause button (gStaffPauseButtonLayout),
 * data_ov011_021e6084 the stage sprites (gStaffStageLayout; the hanging
 * figure's main-screen parts get the poke) and data_ov011_021e5dcc the
 * pause menu (gStaffPauseLayout: continue and quit). */
struct FirstBase { char reserved[56]; };
struct Base { int state;  };
struct Owner : FirstBase, Base { int state; void method_021e03b4(); void method_021e0464(); void method_021e04c0(); void method_021e0538(); void method_021e0578(); void method_021e05f8(); void method_021e0668(); };
typedef void (Base::*BaseMethod)();
typedef void (Owner::*OwnerMethod)();
#pragma force_active on
static const OwnerMethod callback_021e5b20 = &Owner::method_021e0464;
static const OwnerMethod callback_021e5b28 = &Owner::method_021e03b4;
static const OwnerMethod callback_021e5b60 = &Owner::method_021e04c0;
static const OwnerMethod callback_021e5b58 = &Owner::method_021e0668;
static const OwnerMethod callback_021e5b50 = &Owner::method_021e05f8;
static const OwnerMethod callback_021e5b48 = &Owner::method_021e0578;
static const OwnerMethod callback_021e5b40 = &Owner::method_021e0538;
static const OwnerMethod callback_021e5b38 = &Owner::method_021e0668;
static const OwnerMethod callback_021e5b30 = &Owner::method_021e03b4;
#pragma force_active reset
struct Event_021e5c84 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[8];
};
#pragma define_section TABLE_021e5c84 ".wwdata.021e5c84" abs32 RW
#pragma section TABLE_021e5c84 begin
extern "C" { const Event_021e5c84 target_021e5c84[] = {
    {{0xe30010u, 0x818000eu, 0x1u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_021e5b20), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_021e5c84 end
struct Event_021e6084 {
    unsigned fields_0[118];
    BaseMethod action_472;
    unsigned fields_480[30];
    BaseMethod action_600;
    unsigned fields_608[8];
};
#pragma define_section TABLE_021e6084 ".wwdata.021e6084" abs32 RW
#pragma section TABLE_021e6084 begin
extern "C" { const Event_021e6084 target_021e6084[] = {
    {{0x800020u, 0x5du, 0x12u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x110020u, 0x5eu, 0x14u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xf00020u, 0x5eu, 0x14u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x190020u, 0x90u, 0x15u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe10020u, 0x90u, 0x16u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x190010u, 0xffd0u, 0x15u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x190020u, 0x90u, 0x17u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x190010u, 0x120affd0u, 0x17u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_021e5b30), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x190020u, 0x90u, 0x18u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x190010u, 0x120affd0u, 0x18u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_021e5b28), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_021e6084 end
struct Event_021e5dcc {
    unsigned fields_0[22];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[8];
};
#pragma define_section TABLE_021e5dcc ".wwdata.021e5dcc" abs32 RW
#pragma section TABLE_021e5dcc begin
extern "C" { const Event_021e5dcc target_021e5dcc[] = {
    {{0x800010u, 0x60u, 0x3u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa70010u, 0xa18008cu, 0x4u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_021e5b60), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x5d0010u, 0xa18008cu, 0x6u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_021e5b48), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_021e5dcc end
