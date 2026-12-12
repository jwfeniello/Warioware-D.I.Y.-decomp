/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetBgScrollAndCallbacks ov002_021e5458_usa_native_null
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK gScreens;

extern "C" void ResetBgScrollAndCallbacks(void *arg0, s32 arg1) {
    M2C_FIELD(&gScreens, s32 *, 0x1E4) = 0;
    M2C_FIELD(&gScreens, s32 *, 0x1E8) = 0;
    M2C_FIELD(&gScreens, s32 *, 0x23C) = 0;
    M2C_FIELD(arg1, Callback *, 0x5C) = 0;
    M2C_FIELD(arg1, Callback *, 0xAC) = 0;
    M2C_FIELD(arg1, Callback *, 0xB4) = 0;
}

