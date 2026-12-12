/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunWithSwappedHandler main_0209bb98_usa_recovered_types
#define StoreIfNonNullAndReturn target_0209b674
#define CallWithTempHandler target_0209bb44
#define WaitForPendingCardOps target_0209b588
#define WaitForPendingInterrupts target_0209b5c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

extern M2C_UNK StoreIfNonNullAndReturn;
extern u32 target_020c7fb4[];
s32 CallWithTempHandler();
void WaitForPendingCardOps();
void WaitForPendingInterrupts();

s32 RunWithSwappedHandler(void) {
    s32 sp0;
    s32 temp_r0;

    temp_r0 = CallWithTempHandler(&StoreIfNonNullAndReturn, &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    *target_020c7fb4 = (u32) WaitForPendingInterrupts;
    ((void (*)(void))*target_020c7fb4)();
    *target_020c7fb4 = (u32) WaitForPendingCardOps;
    return sp0;
}
