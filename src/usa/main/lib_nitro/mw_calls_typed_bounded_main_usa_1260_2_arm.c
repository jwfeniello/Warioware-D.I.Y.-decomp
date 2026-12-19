/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MicGetResultCallback main_0209b540_usa_typed_bounded
#define PM_SetAmp main_0209bc20_usa_typed_bounded
#define WM_Init main_0209dde0_usa_typed_bounded
#define PMi_Lock main_0209b568_usa_typed_bounded
#define PMi_Work target_021d66cc
#define PMi_SetAmp target_0209bc38
#define WmInitCore target_0209de0c
#define gMicWork target_021d66ac
#define gWmWork target_021d7040
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern int PMi_SetAmp(int on);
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
