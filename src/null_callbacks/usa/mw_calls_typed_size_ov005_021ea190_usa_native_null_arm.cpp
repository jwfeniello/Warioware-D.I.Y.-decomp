/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelTransferPromptAndRefreshList ov005_021ea190_usa_native_null
#define HideTransferPromptControls target_020387d4
#define ConfigureTransferSceneLayers target_021fa5b0
#define SetTransferPromptCallback target_021fc004
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" s32 HideTransferPromptControls(...);
extern "C" s32 ConfigureTransferSceneLayers(...);
extern "C" s32 SetTransferPromptCallback(...);
extern "C" s32 target_021fcbf4(...);

extern "C" void CancelTransferPromptAndRefreshList(void *arg0) {
    HideTransferPromptControls(arg0);
    SetTransferPromptCallback(arg0, 0, static_cast<Callback>(0));
    ConfigureTransferSceneLayers(arg0, 1);
    target_021fcbf4(arg0, 0U, 1, M2C_FIELD(arg0, s32 *, 0x25B8), -1);
}

