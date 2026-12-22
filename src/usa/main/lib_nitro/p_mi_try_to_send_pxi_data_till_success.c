#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern PMWork PMi_Work;
extern BOOL PMi_Lock(void);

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
