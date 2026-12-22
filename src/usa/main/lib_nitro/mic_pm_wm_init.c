#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern int WmInitCore(void *buffer, int dmaChannel, u32 size);

typedef struct MicWork {
    u8 unused00[0x10];
    s32 result;                    /* 0x10 */
} MicWork;

typedef struct WmWork {
    u16 initialized;               /* 0x00 */
    struct WmSystemWork *system;   /* 0x04 */
} WmWork;

typedef struct WmSystemWork {
    u8 unused00[0x16];
    u16 unk16;                     /* 0x16 */
} WmSystemWork;

extern MicWork gMicWork;
extern PMWork PMi_Work;
extern WmWork gWmWork;

/* Keeps the answer of the ARM7 for a function that waits for it. */
void MicGetResultCallback(int result) {
    gMicWork.result = result;
}

/* Switches the microphone's amplifier on or off. The setting is remembered
 * for when the screens come on again. */
int PM_SetAmp(int on) {
    PMi_Work.amp = on;
    return PMi_SetAmp(on);
}

#define WM_SYSTEM_BUFFER_SIZE 0xF00

/* Starts the wireless manager on a buffer of WM_SYSTEM_BUFFER_SIZE bytes. */
int WM_Init(void *buffer, u8 dmaChannel) {
    int result = WmInitCore(buffer, dmaChannel, WM_SYSTEM_BUFFER_SIZE);

    if (result == WM_ERRCODE_SUCCESS) {
        gWmWork.system->unk16 = 0;
    }
    return result;
}

/* Reserves the line to the ARM7's power management. FALSE while another
 * request runs. */
BOOL PMi_Lock(void) {
    if (PMi_Work.lock) {
        return FALSE;
    }
    PMi_Work.lock = TRUE;
    return TRUE;
}
