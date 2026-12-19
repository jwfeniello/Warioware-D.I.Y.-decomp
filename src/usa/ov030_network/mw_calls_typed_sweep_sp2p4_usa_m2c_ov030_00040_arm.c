/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_MakeSearchList ov030_0220dae0_usa_m2c_sweep_sp2p4_byte
#define DWCi_AC_ConnectRetryAP ov030_0220dee8_usa_m2c_sweep_sp2p4_natural
#define DWCi_AC_ConnectTest ov030_0220e81c_usa_m2c_sweep_sp2p4_natural
#define ConnectTestProcess ov030_0220ea38_usa_m2c_sweep_sp2p4_natural
#define DWCi_AC_GetMemPtr target_0220c9b8
#define MIi_CpuClear32 target_02095524
#define DWCi_AC_SetError target_0220ca8c
#define DWC_Netcheck_Destroy target_02212640
#define WCM_GetPhase target_020856c0
#define ConnectTestEnd target_0220eaa4
#define ConnectTestRetry target_0220eab8
#define WCM_EndSearchAsync target_020850ec
#define WCM_DisconnectAsync target_02085394
#define WCM_TerminateAsync target_020854b0
#define DWCi_AC_SearchReStart target_0220e124
#define DWC_Netcheck_Abort target_02212738
#define DWCi_ConvConnectAPType target_0220cb6c
#define DWC_Netcheck_GetError target_022127a0
#define DWC_Netcheck_GetReturnCode target_022127e0
#define DWCi_AC_GetPhase target_0220ca70
#define MakeAroundList target_0220dbc0
#define MakeStealthList target_0220dc20
#define MakeDifferChannelList target_0220de14
#define CheckDifferChannelStart target_0220dea4
#define ConnectTestStart target_0220e918
#define GetIPAddress target_0220e97c
#define ConnectTestCreate target_0220ea0c
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Functions of this file are called by address: the check against the
 * retail code needs it. */
#define Call_ConnectTestProcess target_0220ea38

void WCM_EndSearchAsync();
void WCM_DisconnectAsync();
void WCM_TerminateAsync();
void MIi_CpuClear32();
void *DWCi_AC_GetMemPtr();
void DWCi_AC_SetError();
void DWCi_AC_SearchReStart();
void DWC_Netcheck_Destroy();
void DWC_Netcheck_Abort();
s32 DWCi_ConvConnectAPType();
s32 DWC_Netcheck_GetError();
s32 DWC_Netcheck_GetReturnCode();
u32 WCM_GetPhase();
u8 DWCi_AC_GetPhase();
u8 MakeAroundList();
u8 MakeStealthList();
u8 MakeDifferChannelList();
u8 CheckDifferChannelStart();
u8 ConnectTestStart();
u8 GetIPAddress();
u8 ConnectTestCreate();
u8 Call_ConnectTestProcess();
u8 ConnectTestEnd();
u8 ConnectTestRetry();

/* Lists what to search for: 0 the access points to hear, 1 the candidates
 * heard on a channel that is not their own, 2 the hidden ones to call by
 * name. Returns how many there are. */
u8 DWCi_AC_MakeSearchList(s32 kind) {
    AcSearchWork *search;

    search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    switch (kind) {
    case 0:
        MIi_CpuClear32(0, search->targets, sizeof(search->targets));
        search->targetCount = MakeAroundList(search);
        break;
    case 1:
        search->targetCount = MakeDifferChannelList();
        search->targetNo = CheckDifferChannelStart(search);
        break;
    case 2:
        MIi_CpuClear32(0, search->targets, sizeof(search->targets));
        search->targetNo = 0U;
        search->targetCount = MakeStealthList(search);
        break;
    }
    return search->targetCount;
}

/* After a connection that failed: brings the wireless manager back to idle
 * and goes on with the search, or tries the same one with its next setting. */
u8 DWCi_AC_ConnectRetryAP(void) {
    u32 wcmPhase;
    u8 phase;
    AcSearchWork *search;

    search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    phase = AC_PHASE_CONNECT_RETRY;
    wcmPhase = WCM_GetPhase();
    switch (wcmPhase) {
    default:
        break;
    case 3:
        phase = search->resumePhase;
        if (search->sameSsid == 1) {
            phase = AC_PHASE_CONNECT_START;
            search->candidates[search->candidateNo].state = AC_RESULT_NONE;
        } else if (((u32) phase >= AC_PHASE_SEARCH_AROUND) && ((u32) phase <= AC_PHASE_SEARCH_STEALTH)) {
            DWCi_AC_SearchReStart(phase);
        }
        break;
    case 6:
        WCM_EndSearchAsync();
        break;
    case 9:
        WCM_DisconnectAsync();
        break;
    case 12:
        WCM_TerminateAsync();
        DWCi_AC_SetError(AC_ERROR_IRREGULAR);
        phase = AC_PHASE_ERROR;
        break;
    case 11:
        DWCi_AC_SetError(AC_ERROR_WCM);
        phase = AC_PHASE_ERROR;
        break;
    }
    return phase;
}

/* The phases that test the connection to the internet; if the access point
 * is lost meanwhile, the next one is tried. */
u8 DWCi_AC_ConnectTest(void) {
    u32 step;
    u8 phase;
    AcSearchWork *search;

    phase = DWCi_AC_GetPhase();
    search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    if (WCM_GetPhase() == 9) {
        step = phase - AC_PHASE_TEST_START;
        switch (step) {
        default:
            break;
        case AC_PHASE_TEST_START - AC_PHASE_TEST_START:
            phase = ConnectTestStart(search);
            break;
        case AC_PHASE_TEST_ADDRESS - AC_PHASE_TEST_START:
            phase = GetIPAddress(search);
            break;
        case AC_PHASE_TEST_CREATE - AC_PHASE_TEST_START:
            phase = ConnectTestCreate();
            break;
        case AC_PHASE_TEST_PROCESS - AC_PHASE_TEST_START:
            phase = Call_ConnectTestProcess(search);
            break;
        case AC_PHASE_TEST_END - AC_PHASE_TEST_START:
            phase = ConnectTestEnd(search);
            break;
        case AC_PHASE_TEST_RETRY - AC_PHASE_TEST_START:
            phase = ConnectTestRetry();
            break;
        }
    } else {
        switch (phase) {
        case AC_PHASE_TEST_END:
            phase = ConnectTestEnd(search);
            break;
        case AC_PHASE_TEST_RETRY:
            phase = ConnectTestRetry();
            break;
        case AC_PHASE_TEST_PROCESS:
            DWC_Netcheck_Abort();
            DWC_Netcheck_Destroy();

        default:
            phase = AC_PHASE_TEST_RETRY;
            search->candidates[search->candidateNo].state = AC_RESULT_LOST;
            break;
        }
    }
    return phase;
}

/* Waits for the HTTP check. 11 is its success; any other result gives the
 * access point up and is kept for the error code. */
u8 ConnectTestProcess(AcSearchWork *search) {
    s32 error;
    AcControl *control;

    control = DWCi_AC_GetMemPtr(AC_MEM_CONTROL);
    error = DWC_Netcheck_GetError();
    if (error != 0) {
        if (control->endType == DWCi_ConvConnectAPType(search->connectType)) {
            control->testError = DWC_Netcheck_GetReturnCode();
        }
        DWC_Netcheck_Destroy();
        if (error == 0xB) {
            return AC_PHASE_TEST_END;
        }
        search->candidates[search->candidateNo].state = AC_RESULT_GAVE_UP;
        return AC_PHASE_TEST_RETRY;
    }
    return AC_PHASE_TEST_PROCESS;
}
