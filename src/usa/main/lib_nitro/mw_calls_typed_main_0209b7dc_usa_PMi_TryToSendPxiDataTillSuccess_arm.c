/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PMi_TryToSendPxiDataTillSuccess main_0209b7dc_usa_PMi_TryToSendPxiDataTillSuccess
#define PMi_Work target_021d66cc
#define OS_RestoreInterrupts target_02094b80
#define SVC_WaitByLoop target_02094bdc
#define OS_DisableInterrupts target_02094b6c
#define PMi_Lock target_0209b568
#define PMi_SendPxiData target_0209bce4
#define PMi_DummyCallback target_0209b674
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern PMWork PMi_Work;
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern BOOL PMi_Lock(void);
extern void PMi_SendPxiData(u32 data);
extern void PMi_DummyCallback(u32 result, void *arg);
extern void SVC_WaitByLoop(u32 count);

#define PM_RESULT_PENDING (-0x10000)
#define PM_RETRY_WAIT 0xA3A47

/* Sends the words of one message, waits for the answer and starts over until
 * the ARM7 reports success. */
void PMi_TryToSendPxiDataTillSuccess(const u32 *words, int count) {
    volatile int result;
    int i;

    for (;;) {
        int state = OS_DisableInterrupts();

        if (!PMi_Lock()) {
            OS_RestoreInterrupts(state);
            continue;
        }
        result = PM_RESULT_PENDING;
        PMi_Work.callback = PMi_DummyCallback;
        PMi_Work.arg = (void *)&result;
        for (i = 0; i < count; i++) {
            PMi_SendPxiData(words[i]);
        }
        OS_RestoreInterrupts(state);
        while (result == PM_RESULT_PENDING) {
            SVC_WaitByLoop(PM_RETRY_WAIT);
        }
        if (!result) {
            return;
        }
        SVC_WaitByLoop(PM_RETRY_WAIT);
    }
}
