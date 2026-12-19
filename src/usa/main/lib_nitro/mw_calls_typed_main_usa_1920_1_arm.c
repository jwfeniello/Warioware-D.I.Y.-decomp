/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CTRDG_IsOptionCartridge main_020a59b4_usa_typed
#define PM_SetAmpGain main_0209bc68_usa_typed
#define PMi_SendLEDPatternCommand main_0209c270_usa_typed
#define WMi_CheckInitialized main_0209e1fc_usa_typed
#define WmGetCommandBuffer4Arm7 main_0209e078_usa_typed
#define PMi_DummyCallback main_0209b674_usa_typed
#define MBi_IsTaskAvailable main_020a5474_usa_typed
#define PM_SendUtilityCommand target_0209b9ac
#define gWmCommandQueue target_021d7048
#define OS_ReceiveMessage target_02093a10
#define OS_JamMessage target_02093ab4
#define CTRDGi_IsAgbCartridgeAtInit target_020a59dc
#define CTRDG_IsExisting target_020a59f4
#define DC_InvalidateRange target_02093df0
#define gWmWork target_021d7040
#define gMBTaskWork target_021dd660
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern BOOL OS_ReceiveMessage(void *queue, void *message, u32 flags);
extern BOOL OS_JamMessage(void *queue, void *message, u32 flags);
extern u32 PM_SendUtilityCommand(u32 request, u16 parameter, u16 *reply);
extern BOOL CTRDGi_IsAgbCartridgeAtInit(void);
extern BOOL CTRDG_IsExisting(void);
extern void DC_InvalidateRange(void *start, u32 size);

extern u16 gWmWork;                /* its first field: initialized */
extern u8 gWmCommandQueue[];
extern void *gMBTaskWork;

/* Whether slot 2 holds something other than a game: a Rumble Pak or the like. */
BOOL CTRDG_IsOptionCartridge(void) {
    return CTRDG_IsExisting() && !CTRDGi_IsAgbCartridgeAtInit();
}

/* Requests of PM_SendUtilityCommand. */
#define PM_REQUEST_AMP_GAIN 17
#define PM_REQUEST_LED_PATTERN 18

/* Amplification of the microphone: 20, 40, 80 or 160 times (0 to 3). */
u32 PM_SetAmpGain(u32 gain) {
    return PM_SendUtilityCommand(PM_REQUEST_AMP_GAIN, gain, NULL);
}

/* How the power light blinks. */
u32 PMi_SendLEDPatternCommand(u32 pattern) {
    return PM_SendUtilityCommand(PM_REQUEST_LED_PATTERN, pattern, NULL);
}

int WMi_CheckInitialized(void) {
    if (gWmWork) {
        return WM_ERRCODE_SUCCESS;
    }
    return WM_ERRCODE_ILLEGAL_STATE;
}

#define WM_COMMAND_DONE 0x8000     /* the ARM7 has read the command */

/* Takes the oldest command buffer if the ARM7 is done with it; NULL when all
 * of them are on their way. */
u16 *WmGetCommandBuffer4Arm7(void) {
    u16 *buffer;

    if (!OS_ReceiveMessage(gWmCommandQueue, &buffer, 0)) {
        return NULL;
    }
    DC_InvalidateRange(buffer, 2);
    if (*buffer & WM_COMMAND_DONE) {
        return buffer;
    }
    OS_JamMessage(gWmCommandQueue, buffer, 1);
    return NULL;
}

/* Callback for requests that are waited for: passes the result on to the
 * waiting function's variable. */
void PMi_DummyCallback(u32 result, void *arg) {
    if (arg != NULL) {
        *(u32 *)arg = result;
    }
}

/* Whether the download-play file thread runs. */
BOOL MBi_IsTaskAvailable(void) {
    return gMBTaskWork != NULL;
}
