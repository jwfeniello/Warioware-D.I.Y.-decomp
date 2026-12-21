#include "wwdiy/nitro_libs.h"

extern int WMi_EnableEx(void (*callback)(), u32 mode);
extern int WMi_InitializeEx(void *buffer, void (*callback)(), u16 dmaChannel, u32 mode);
extern int WMi_StartParentEx(void (*callback)(), BOOL powerSave);

/* Starts the wireless manager on the caller's buffer, ready for a session. */
int WM_Initialize(void *buffer, void (*callback)(), u16 dmaChannel) {
    return WMi_InitializeEx(buffer, callback, dmaChannel, 0);
}

/* The first step of that alone: READY to STOP. */
int WM_Enable(void (*callback)()) {
    return WMi_EnableEx(callback, 0);
}

/* Opens a session with the settings of WM_SetParentParameter. */
int WM_StartParent(void (*callback)()) {
    return WMi_StartParentEx(callback, TRUE);
}

#define WM_GAME_INFO_SIZE 0x70

/* Whether the settings of a session are in their limits. */
BOOL WmCheckParentParameter(WMParentParam *param) {
    u16 period;
    u16 channel;

    if (param->gameInfoLength > WM_GAME_INFO_SIZE) {
        return FALSE;
    }
    period = param->beaconPeriod;
    if (period < 10 || period > 1000) {
        return FALSE;
    }
    channel = param->channel;
    if (channel < 1 || channel > 14) {
        return FALSE;
    }
    return TRUE;
}
