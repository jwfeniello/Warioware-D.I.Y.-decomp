/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTransferPromptIfIdle ov005_021fc6c4_usa_native_null
#define SetTransferPromptCallback target_021fc004
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" s32 SetTransferPromptCallback(...);
extern "C" s32 MarkTransferPromptRequestAndCheckIdle(...);

extern "C" s32 ClearTransferPromptIfIdle(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x254E) != 0) && (MarkTransferPromptRequestAndCheckIdle(arg0) == 0)) {
        return 1;
    }
    SetTransferPromptCallback(arg0, 0, static_cast<Callback>(0));
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
    return 0;
}

