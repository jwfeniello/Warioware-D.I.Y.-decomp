#include "wwdiy/dwc_move.h"

#pragma always_inline on

/* The system's frame counter, at a fixed address. */
static inline u32 OS_GetVBlankCount() { return *(volatile u32 *)0x027FFC3C; }

/* Starts the search for a free radio channel: seeds the random choice with
 * the clock and this DS's MAC address, and measures channel 1. */
extern "C" int DWCi_MOV_WH_StartMeasureChannel()
{
    u16 address[3];
    OS_GetMacAddress(address);
    gMovWh.work->seed = OS_GetVBlankCount() + address[0] + address[1] + address[2];
    gMovWh.work->seed = gMovWh.work->seed * 0x10dcd + 12345;
    gMovWh.work->channel = 0;
    gMovWh.work->minBusy = 101;
    DWCi_MOV_WH_ChangeSysState(MOV_WH_BUSY);
    int error = DWCi_MOV_WH_StateInMeasureChannel(1);
    if (error == WM_ERRCODE_NOMORE_CHANNEL) {
        DWCi_MOV_WH_SetError(WM_ERRCODE_NOMORE_CHANNEL);
        DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
        return 0;
    }
    if (error == WM_ERRCODE_OPERATING)
        return 1;
    DWCi_MOV_WH_SetError(error);
    DWCi_MOV_WH_ChangeSysState(MOV_WH_ERROR);
    return 0;
}
