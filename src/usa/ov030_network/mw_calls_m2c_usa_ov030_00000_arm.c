/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_Process ov030_0220c4a8_usa_m2c
#define DWCi_AC_ConnectAP ov030_0220d25c_usa_m2c
#define DWC_AC_GetApType ov030_0220c5e4_usa_m2c
#define DWCi_AC_GetError ov030_0220cab0_usa_m2c
#define GetPowerMode ov030_0220d670_usa_m2c
#define DWCi_AC_FreeDisused ov030_0220cb7c_usa_m2c
#define gAcBlocks target_02252720
#define DWCi_AC_GetPhase target_0220ca70
#define DWCi_AC_Free target_0220c830
#define DWCi_AC_SetPhase target_0220ca10
#define CheckDuplicate target_0220cbb4
#define OS_RestoreInterrupts target_02094b80
#define DWCi_AC_GetMemPtr target_0220c9b8
#define OS_DisableInterrupts target_02094b6c
#define ConnectStart target_0220d2a0
#define ConnectAP target_0220d398
#define DWCi_AC_Error target_0220d8f4
#define DWCi_AC_ConnectRetryAP target_0220dee8
#define DWCi_AC_SearchAP target_0220dfc4
#define DWCi_AC_Start target_0220e794
#define DWCi_AC_ConnectTest target_0220e81c
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Functions of this file are called by address: the check against the
 * retail code needs it. */
#define Call_DWCi_AC_FreeDisused target_0220cb7c
#define Call_DWCi_AC_ConnectAP target_0220d25c

extern AcBlocks gAcBlocks;
void OS_RestoreInterrupts();
void DWCi_AC_Free();
void *DWCi_AC_GetMemPtr();
void DWCi_AC_SetPhase();
void Call_DWCi_AC_FreeDisused();
s32 OS_DisableInterrupts();
s32 CheckDuplicate();
u32 DWCi_AC_GetPhase();
u32 Call_DWCi_AC_ConnectAP();
u32 ConnectStart();
u32 ConnectAP();
u32 DWCi_AC_Error();
u32 DWCi_AC_ConnectRetryAP();
u32 DWCi_AC_SearchAP();
u32 DWCi_AC_Start();
u32 DWCi_AC_ConnectTest();

/* Runs one step of auto-connect. Returns 0 while it goes on, -1 when it
 * failed, else CheckDuplicate's result for the finished connection. */
s32 DWC_AC_Process(void) {
    s32 result;
    s32 irq;
    u32 phase;

    phase = DWCi_AC_GetPhase();
    if (phase == AC_PHASE_START) {
        phase = DWCi_AC_Start();
    } else if (phase < AC_PHASE_CONNECT_START) {
        irq = OS_DisableInterrupts();
        phase = DWCi_AC_SearchAP();
        DWCi_AC_SetPhase();
        OS_RestoreInterrupts(irq);
    } else if (phase < AC_PHASE_CONNECT_RETRY) {
        phase = Call_DWCi_AC_ConnectAP();
    } else if (phase < AC_PHASE_TEST_START) {
        phase = DWCi_AC_ConnectRetryAP();
    } else if (phase < AC_PHASE_COMPLETE) {
        phase = DWCi_AC_ConnectTest();
    } else if (phase == AC_PHASE_ERROR) {
        phase = DWCi_AC_Error();
    }
    DWCi_AC_SetPhase(phase);
    if (phase == AC_PHASE_COMPLETE) {
        result = CheckDuplicate();
        Call_DWCi_AC_FreeDisused();
        return result;
    }
    if (phase != AC_PHASE_FAILED) {
        return 0;
    }
    Call_DWCi_AC_FreeDisused();
    return -1;
}

/* The phases that join the access point chosen; returns the next phase. */
u32 DWCi_AC_ConnectAP(void) {
    u32 phase;

    phase = DWCi_AC_GetPhase();
    DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
    switch (phase) {
    case AC_PHASE_CONNECT_START:
        phase = ConnectStart();
        break;
    case AC_PHASE_CONNECT:
        phase = ConnectAP();
        break;
    }
    return phase;
}

/* The kind of access point connected to, 0xFF if there is none. */
u8 DWC_AC_GetApType(void) {
    u32 phase;
    u8 type;

    type = 0xFF;
    phase = DWCi_AC_GetPhase();
    if ((phase >= AC_PHASE_TEST_START) && (phase <= AC_PHASE_COMPLETE)) {
        type = gAcBlocks.control->apType;
    }
    return type;
}

s32 DWCi_AC_GetError(void) {
    return gAcBlocks.control->error;
}

/* The power mode option for WCM_ConnectAsync. */
s32 GetPowerMode(AcSearchWork *search) {
    if (search->powerMode == 1) {
        return 0x30000;
    }
    return 0x20000;
}

/* Frees the blocks that only the search and the connection test need. */
void DWCi_AC_FreeDisused(void) {
    DWCi_AC_Free(AC_MEM_NETCHECK, gAcBlocks.netcheck, sizeof(AcNetcheckParam));
    DWCi_AC_Free(AC_MEM_SEARCH, gAcBlocks.search, sizeof(AcSearchWork));
}
