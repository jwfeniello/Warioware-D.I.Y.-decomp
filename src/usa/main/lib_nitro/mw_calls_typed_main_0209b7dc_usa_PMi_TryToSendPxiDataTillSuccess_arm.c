/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendPxiCommandWithIrqLock main_0209b7dc_usa_PMi_TryToSendPxiDataTillSuccess
#define SetIrqDisableBit target_02094b80
#define SVC_WaitByLoop target_02094bdc
#define DisableIrq target_02094b6c
#define TryAcquireBusyFlag target_0209b568
#define SendPxiCommandRetry target_0209bce4
#define StoreIfNonNullAndReturn target_0209b674
/* NAMES END */
typedef unsigned int u32;

struct PowerState {
    u32 padding[8];
    void (*callback)(u32, void *);
    volatile int *argument;
};
extern struct PowerState target_021d66cc;
extern int DisableIrq(void), TryAcquireBusyFlag(void);
extern void SetIrqDisableBit(int), SendPxiCommandRetry(u32), SVC_WaitByLoop(u32),
    StoreIfNonNullAndReturn(u32, void *);

void SendPxiCommandWithIrqLock(const u32 *commands, int count) {
    volatile int result;
    int i;
    for (;;) {
        int irq = DisableIrq();
        if (!TryAcquireBusyFlag()) {
            SetIrqDisableBit(irq);
            continue;
        }
        result = -65536;
        target_021d66cc.callback = StoreIfNonNullAndReturn;
        target_021d66cc.argument = &result;
        for (i = 0; i < count; i++)
            SendPxiCommandRetry(commands[i]);
        SetIrqDisableBit(irq);
        while (result == -65536)
            SVC_WaitByLoop(0xa3a47);
        if (!result)
            return;
        SVC_WaitByLoop(0xa3a47);
    }
}
