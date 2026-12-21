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
