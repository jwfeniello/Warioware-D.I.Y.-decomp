/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WM_EndKeySharing main_020a0828_usa_m2c
#define MBi_CommChangeParentState main_020a0ce4_usa_m2c
#define WM_SetBeaconIndication main_020a09dc_usa_m2c
#define MBi_ReadSegmentHeader main_020a23d8_usa_m2c
#define MBi_CommCallParentError main_020a1ec8_usa_m2c
#define IsChildAidValid main_020a1eac_usa_m2c
#define MBi_CommChangeParentStateCallbackOnly target_020a0d30
#define MI_CpuFill8 target_0209561c
#define MI_CpuCopy8 target_020956d8
#define WMi_SetCallbackTable target_0209e060
#define WMi_SendCommand target_0209e0d0
#define WMi_CheckIdle target_0209e218
#define WM_EndDataSharing target_0209fee0
#define gMBParentWork target_021dd62c
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define IsChildAidValid_call target_020a1eac

extern void MI_CpuFill8(void *destination, int value, u32 size);
extern void MI_CpuCopy8(const void *source, void *destination, u32 size);
extern void WMi_SetCallbackTable(int api, void (*callback)());
extern int WMi_SendCommand(int api, int argumentCount, ...);
extern int WMi_CheckIdle(void);
extern int WM_EndDataSharing(void *info);
extern void MBi_CommChangeParentStateCallbackOnly(u16 child, int state, void *arg);
extern MBParentWork *gMBParentWork;

int WM_EndKeySharing(void *info) {
    return WM_EndDataSharing(info);
}

BOOL IsChildAidValid_call(u16 child);

/* Download play: a child came to another state. Remembers it and tells the
 * program. */
void MBi_CommChangeParentState(u16 child, int state, void *arg) {
    if (IsChildAidValid_call(child)) {
        gMBParentWork->childStates[child - 1] = state;
    }
    MBi_CommChangeParentStateCallbackOnly(child, state, arg);
}

/* Whether beacons of other sessions are reported while connected. */
int WM_SetBeaconIndication(void (*callback)(), u32 on) {
    int result = WMi_CheckIdle();

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (on != 0 && on != 1) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    WMi_SetCallbackTable(WM_APIID_SET_BEACON_IND, callback);
    result = WMi_SendCommand(WM_APIID_SET_BEACON_IND, 1, on);
    if (result == WM_ERRCODE_SUCCESS) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}

/* A piece of the program to send, in memory. Addresses are offsets in the ROM
 * added to `source` and `destination`. */
typedef struct MBSegmentHeaderInfo {
    u32 start;                     /* 0x00 ROM offset of the piece */
    u32 source;                    /* 0x04 */
    u32 destination;               /* 0x08 */
    u32 size;                      /* 0x0C */
} MBSegmentHeaderInfo;

/* The part of the ROM that cannot be read from the card like the rest. */
#define MB_SEGMENT_HEADER_MIN 0x4000
#define MB_SEGMENT_HEADER_MAX 0x8000

/* Copies (or with `clear` zeroes) what [top, bottom), the piece and that part
 * of the ROM have in common. */
void MBi_ReadSegmentHeader(MBSegmentHeaderInfo *info, u32 top, u32 bottom, BOOL clear) {
    u32 start = info->start;
    u32 end;

    if (top < MB_SEGMENT_HEADER_MIN) {
        top = MB_SEGMENT_HEADER_MIN;
    }
    if (bottom > MB_SEGMENT_HEADER_MAX) {
        bottom = MB_SEGMENT_HEADER_MAX;
    }
    end = start + info->size;
    if (top < start) {
        top = start;
    }
    if (bottom > end) {
        bottom = end;
    }
    if (top >= bottom) {
        return;
    }
    if (clear) {
        MI_CpuFill8((void *)(info->destination + top), 0, bottom - top);
        return;
    }
    MI_CpuCopy8((void *)(info->source + top), (void *)(info->destination + top), bottom - top);
}

#define MB_CHILD_STATE_ERROR 13

/* Reports an error of a child. */
void MBi_CommCallParentError(u16 child, u16 error) {
    u16 status = error;

    MBi_CommChangeParentStateCallbackOnly(child, MB_CHILD_STATE_ERROR, &status);
}

BOOL IsChildAidValid(u16 child) {
    if (child >= 1 && child <= MB_CHILDREN) {
        return TRUE;
    }
    return FALSE;
}
