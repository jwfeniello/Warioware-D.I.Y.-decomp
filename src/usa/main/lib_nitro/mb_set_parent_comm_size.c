#include "wwdiy/nitro_libs.h"

extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern BOOL MBi_IsCommSizeValid(int sendSize, int receiveSize, int children);
extern MBWork gMBWork;

#define MB_RECEIVE_SIZE 8

/* Sets how many bytes the parent sends at a time and how many children can
 * join. FALSE when the session runs already or a round would take too long. */
BOOL MB_SetParentCommSize(int sendSize, u16 children) {
    u32 state = OS_DisableInterrupts();

    if (gMBWork.param->started) {
        OS_RestoreInterrupts(state);
        return FALSE;
    }
    if (!MBi_IsCommSizeValid(sendSize, MB_RECEIVE_SIZE, children)) {
        OS_RestoreInterrupts(state);
        return FALSE;
    }
    gMBWork.param->parent.maxEntry = children;
    gMBWork.param->sendSize = sendSize;
    gMBWork.param->receiveSize = MB_RECEIVE_SIZE;
    OS_RestoreInterrupts(state);
    return TRUE;
}
