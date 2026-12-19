/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PMi_CommonCallback main_0209b748_usa_HandleReply
#define PMi_Work target_021d66cc
#define PMi_CallCallbackAndUnlock target_0209b680
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" PMWork PMi_Work;
extern "C" void PMi_CallCallbackAndUnlock(int result);

/* Kinds of message between the CPUs about power management. */
enum PMMessage {
    PM_MESSAGE_SYNC = 0x60,
    PM_MESSAGE_REQUEST = 0x61,     /* the registers of the power chip */
    PM_MESSAGE_SLEEP = 0x62,
    PM_MESSAGE_WOKE_UP = 0x63
};
enum { PM_SUCCESS, PM_BUSY, PM_ERROR };

/* A word from the ARM7: which message it answers in bits 8-14, a value in
 * bits 0-7. Ends the running request. */
extern "C" void PMi_CommonCallback(int tag, u32 data, BOOL error) {
    u16 message = (u16)((data & 0x7F00) >> 8);
    u16 result = data & 0xFF;

    if (error) {
        switch (message) {
        case PM_MESSAGE_REQUEST:
        case PM_MESSAGE_SLEEP:
            result = PM_BUSY;
            break;
        default:
            result = PM_ERROR;
            break;
        }
        PMi_CallCallbackAndUnlock(result);
        return;
    }
    switch (message) {
    case PM_MESSAGE_REQUEST: {
        u16 *reply = PMi_Work.reply;
        if (reply != NULL) {
            *reply = result;
        }
        result = PM_SUCCESS;
        break;
    }
    case PM_MESSAGE_SYNC:
        result = PM_SUCCESS;
        break;
    case PM_MESSAGE_SLEEP:
        break;
    case PM_MESSAGE_WOKE_UP:
        PMi_Work.sleepEnded = TRUE;
        break;
    }
    PMi_CallCallbackAndUnlock(result);
}
