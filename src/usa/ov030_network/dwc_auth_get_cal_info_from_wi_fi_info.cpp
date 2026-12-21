#include "wwdiy/dwc_core.h"

extern "C" {
extern char str_013llu[], str_03u[], str_02x_ov030[], str_02x_02x[],
    str_02d_02d_02d_02d_02d_02d[], str_02d_0000000_00[];
void MI_CpuFill8(void *, int, int);
int OS_SNPrintf(void *, int, char *, ...);
void OS_Terminate();
void MI_CpuCopy8(const void *, void *, int);
void OS_GetMacAddress(u8 *);
int OS_SPrintf(void *, char *, ...);
void OS_GetOwnerInfo(void *);
int RTC_GetDateTime(int *date, int *time);
int OS_DisableInterrupts();
u8 *WCM_GetApMacAddress();
void DC_InvalidateRange(const void *, int);
void OS_RestoreInterrupts(int);
unsigned DWC_AC_GetApType();
u8 *WCM_GetApEssid(u16 *);
void DWC_AC_GetApSpotInfo(void *);
}

struct OwnerInfo {             /* the DS's user settings */
  u8 language, color, birthMonth, birthDay;
  u16 nickname[10];
  u8 unused_18[60];
};

/* The game card's header in memory. */
#define CARD_GAME_CODE 0x27ffe0c
#define CARD_MAKER_CODE 0x27ffe10

#pragma optimize_for_size off

/* Collects as text what the authentication server asks for: user id, game,
 * DS, owner, time and access point. Returns 0 if the clock or the access
 * point cannot be read. */
extern "C" int DWC_Auth_GetCalInfoFromWiFiInfo(DwcCalInfo *out, DwcWifiInfo *wifi) {
    int i;
    OwnerInfo owner;
    int date[4], time[3];
    u8 mac[6];
    u16 length;
    MI_CpuFill8(out, 0, sizeof(DwcCalInfo));
    if (wifi->userId)
        OS_SNPrintf(out->userId, 14, str_013llu, wifi->userId);
    else
        OS_SNPrintf(out->userId, 14, str_013llu, wifi->newUserId);
    OS_SNPrintf(out->password, 7, str_03u, wifi->password);
    if (!*(volatile u8 *)CARD_GAME_CODE)
        OS_Terminate();
    MI_CpuCopy8((void *)CARD_GAME_CODE, out->gameCode, 4);
    if (!*(volatile u8 *)CARD_MAKER_CODE)
        OS_Terminate();
    MI_CpuCopy8((void *)CARD_MAKER_CODE, out->makerCode, 2);
    out->unitCode[0] = '0';
    OS_GetMacAddress(mac);
    u8 *src = mac;
    char *dest = out->macAddress;
    for (i = 0; i < 6; i++, dest += 2, src++)
        OS_SPrintf(dest, str_02x_ov030, *src);
    OS_GetOwnerInfo(&owner);
    if (owner.language >= 8)
        owner.language = 1;
    OS_SNPrintf(out->language, 3, str_02x_ov030, owner.language);
    MI_CpuCopy8(owner.nickname, out->nickname, 20);
    OS_SNPrintf(out->birthday, 5, str_02x_02x, owner.birthMonth, owner.birthDay);
    if (RTC_GetDateTime(date, time))
        return 0;
    OS_SNPrintf(out->time, 13, str_02d_02d_02d_02d_02d_02d, date[0], date[1], date[2], time[0], time[1],
                    time[2]);
    int irq = OS_DisableInterrupts();
    u8 *bssid = WCM_GetApMacAddress();
    DC_InvalidateRange(bssid, 6);
    if (!bssid) {
        OS_RestoreInterrupts(irq);
        return 0;
    }
    dest = out->bssid;
    for (i = 0; i < 6; dest += 2, i++)
        OS_SPrintf(dest, str_02x_ov030, bssid[i]);
    unsigned type = DWC_AC_GetApType();
    if (type == 255 || type > 99)
        type = 99;
    OS_SNPrintf(out->apInfo, 14, str_02d_0000000_00, type);
    u8 *ssid = WCM_GetApEssid(&length);
    DC_InvalidateRange(ssid, 32);
    if (!ssid) {
        OS_RestoreInterrupts(irq);
        return 0;
    }
    MI_CpuCopy8(ssid, out->ssid, 32);
    DWC_AC_GetApSpotInfo(out->spotInfo);
    OS_RestoreInterrupts(irq);
    return 1;
}
