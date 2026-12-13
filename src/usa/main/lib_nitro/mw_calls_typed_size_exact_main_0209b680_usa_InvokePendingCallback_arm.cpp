/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokePendingCallback main_0209b680_usa_InvokePendingCallback
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef void (*Callback)(int, u32);

extern "C" u8 target_021d66cc[];

// Clears the busy word and fires the one-shot completion callback, if any.
extern "C" void InvokePendingCallback(int result) {
    Callback cb = *(Callback *)(target_021d66cc + 0x20);
    u32 arg = *(u32 *)(target_021d66cc + 0x24);
    *(u32 *)(target_021d66cc + 0x1c) = 0;
    if (cb == 0)
        return;
    *(u32 *)(target_021d66cc + 0x20) = 0;
    cb(result, arg);
}
