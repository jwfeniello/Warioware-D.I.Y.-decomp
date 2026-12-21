#include "wwdiy/dwc_core.h"

typedef struct AossState {     /* statics of aoss */
    u32 unused_00;
    void *packet;              /* 0x04 */
    u32 unused_08;
    void *work;                /* 0x0C */
    s32 error;                 /* 0x10 */
} AossState;

void AOSS_FREE();
extern AossState gAossState;

void aoss_aoss_set_error(s32 error) {
    gAossState.error = error;
}

/* Frees the two blocks of memory of an AOSS run. */
void aoss_aoss_release(void) {
    if (gAossState.work != 0) {
        AOSS_FREE();
        gAossState.work = 0;
    }
    if (gAossState.packet != 0) {
        AOSS_FREE();
        gAossState.packet = 0;
    }
}

s32 aoss_aoss_get_error(void) {
    return gAossState.error;
}
