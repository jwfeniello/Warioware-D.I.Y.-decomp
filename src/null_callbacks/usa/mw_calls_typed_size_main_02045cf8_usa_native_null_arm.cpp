/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroyCallbackObject main_02045cf8_usa_native_null
#define SaveWidgetPositionAndReset target_0200ee98
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" s32 SaveWidgetPositionAndReset(...);

extern "C" void DestroyCallbackObject(void *arg0, s32 arg1) {
    SaveWidgetPositionAndReset((void *) arg1);
    M2C_FIELD(arg1, Callback *, 0xB4) = 0;
}

