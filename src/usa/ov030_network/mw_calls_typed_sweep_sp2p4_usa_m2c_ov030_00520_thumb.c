/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Get_WLLA_SSID_PARAM ov030_022250fc_usa_m2c_sweep_sp2p4_byte
#define Set_WLLA_LINK_STAT ov030_02225120_usa_m2c_sweep_sp2p4_byte
#define Set_WLLA_BSS_INFO target_02225071
#define MIi_CpuClear16 target_020954c8
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct WllaSsid {
    s32 length;
    u8 ssid[0x20];
} WllaSsid;

typedef struct WllaLinkStatus {
    s32 state;
    u8 bss[4];                 /* 0x04 Set_WLLA_BSS_INFO's */
} WllaLinkStatus;

void MIi_CpuClear16();
void MI_CpuCopy8();
void Set_WLLA_BSS_INFO();

/* Puts an SSID in an access point's description. */
void Get_WLLA_SSID_PARAM(WllaSsid *param, AcBeacon *beacon) {
    MIi_CpuClear16(0, beacon->ssid, 0x20);
    beacon->ssidLength = (u16) param->length;
    MI_CpuCopy8(param->ssid, beacon->ssid, beacon->ssidLength);
}

void Set_WLLA_LINK_STAT(WllaLinkStatus *status, AcBeacon *beacon, s32 state) {
    status->state = state;
    Set_WLLA_BSS_INFO(beacon, status->bss);
}
