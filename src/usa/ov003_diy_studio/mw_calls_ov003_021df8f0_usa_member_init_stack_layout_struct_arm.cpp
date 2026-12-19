/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov003_021df8f0 ov003_021df8f0_usa_member_init
#define gStudioCallbacks target_021dfa00
/* NAMES END */
/* The studio scene as a C++ class, enough for member pointers: the control
 * at 0x38 is its second base, which the callbacks of the layout records
 * run on. */
struct StudioBytes {
    char padding[56];
};

struct StudioControlBase {
    int state;
};

struct StudioScene : StudioBytes, StudioControlBase {
    int state;
};

typedef void (StudioScene::*StudioMethod)();
typedef void (StudioControlBase::*ControlMethod)();

/* data_ov003_021dfa00, the scene's callback table (enum StudioCallback in
 * wwdiy/diy_studio.h); only the entries copied here are named. */
struct StudioCallbackTable {
    StudioMethod select0;
    char reserved_8[24];
    StudioMethod select4;
    StudioMethod open;
    StudioMethod back;
    StudioMethod select7;
    char reserved_40[8];
    StudioMethod select9;
    char reserved_50[8];
    StudioMethod select11;
    StudioMethod select12;
};

extern "C" StudioCallbackTable gStudioCallbacks;

/* gStudioButtonLayouts, the layout records of the buttons (enum StudioButton),
 * 64 bytes each with the callback run when the button is pressed at +0x18. */
struct StudioButtonLayouts {
    char reserved_0[24];
    ControlMethod object0;
    char reserved_20[56];
    ControlMethod object1;
    char reserved_60[56];
    ControlMethod object2;
    char reserved_a0[56];
    ControlMethod highlight0;
    char reserved_e0[56];
    ControlMethod highlight1;
    char reserved_120[56];
    ControlMethod highlight2;
    char reserved_160[120];
    ControlMethod open;
    char reserved_1e0[56];
    ControlMethod back;
};

extern "C" StudioButtonLayouts target_021dfda8;

/* Static initializer of ov003: gives the buttons their callbacks. The
 * objects and their highlights select their option (all copies of
 * HandleCalendarButtonAnimation), the open and back buttons get
 * STUDIO_CALLBACK_OPEN and STUDIO_CALLBACK_BACK. The cast to the base adds
 * the receiver's adjustment, as the retail code does. */
extern "C" void __sinit_ov003_021df8f0() {
    target_021dfda8.object0 = static_cast<ControlMethod>(gStudioCallbacks.select9);
    target_021dfda8.object1 = static_cast<ControlMethod>(gStudioCallbacks.select4);
    target_021dfda8.object2 = static_cast<ControlMethod>(gStudioCallbacks.select11);
    target_021dfda8.highlight0 = static_cast<ControlMethod>(gStudioCallbacks.select7);
    target_021dfda8.highlight1 = static_cast<ControlMethod>(gStudioCallbacks.select12);
    target_021dfda8.highlight2 = static_cast<ControlMethod>(gStudioCallbacks.select0);
    target_021dfda8.open = static_cast<ControlMethod>(gStudioCallbacks.open);
    target_021dfda8.back = static_cast<ControlMethod>(gStudioCallbacks.back);
}
