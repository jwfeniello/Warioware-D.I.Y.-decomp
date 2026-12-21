#include "wwdiy/nitro_libs.h"

extern PMWork PMi_Work;
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern BOOL PMi_Lock(void);
extern void PMi_SendPxiData(u32 data);

#define PM_REQUEST_WORD 0x02006100 /* first word, message 0x61 */
#define PM_PARAMETER_WORD 0x01010000 /* last word */

/* Sends a request with a parameter to the ARM7. Returns 1 when another one
 * runs, else 0: `callback` then gets the result, `reply` what was read. */
u32 PM_SendUtilityCommandAsync(u32 request, u32 parameter, u16 *reply, void (*callback)(u32, void *), void *arg) {
    int state = OS_DisableInterrupts();

    if (!PMi_Lock()) {
        OS_RestoreInterrupts(state);
        return 1;
    }
    PMi_Work.callback = callback;
    PMi_Work.arg = arg;
    PMi_Work.reply = reply;
    PMi_SendPxiData(request & 0xFF | PM_REQUEST_WORD);
    PMi_SendPxiData(parameter & 0xFFFF | PM_PARAMETER_WORD);
    OS_RestoreInterrupts(state);
    return 0;
}
