#include "wwdiy/dwc_core.h"

extern s8 str_03d_03d;
extern s8 str_sdkver;
extern s8 str_userid_0224f3ec;
extern s8 str_passwd_0224f3f4;
extern s8 str_bssid;
extern s8 str_apinfo_0224f404;
extern s8 str_gamecd_0224f40c;
extern s8 str_makercd;
extern s8 str_unitcd;
extern s8 str_macadr_0224f424;
extern s8 str_lang;
extern s8 str_birth;
extern s8 str_devtime;
extern s8 str_devname;
extern s8 str_ssid;
extern s8 str_Nitro_WiFi_SDK_d_d_0224f454;
extern s8 str_User_Agent_0224f46c;
extern s8 str_HTTP_X_GAMECD;
s32 OS_SNPrintf();
s32 wcslen();
s32 DWC_Http_Add_HeaderItem();
s32 DWC_Http_Add_PostBase64Item();
u32 strlen();

/* DWC's version, sent as "sdkver" and in the User-Agent. */
#define SDK_VERSION 3U, (s8 *)1

/* Adds a text of the DwcCalInfo to the form; a full buffer ends it with 0. */
#define ADD_TEXT(name, text)                                                              \
    if (DWC_Http_Add_PostBase64Item(http, &name, text, strlen(text)) != 0) {     \
        return 0;                                                                         \
    }

/* Writes the DS's and the owner's data into the HTTP request; the SSID only
 * if it is asked for. Returns 1 if all went in. */
s32 DWC_Auth_SetCalInfoToHttp(HttpWork *http, DwcCalInfo *info, s32 sendSsid) {
    struct {
        s8 text[0x24];
    } frame;

    OS_SNPrintf(frame.text, 0x21, &str_03d_03d, SDK_VERSION);
    ADD_TEXT(str_sdkver, frame.text)
    ADD_TEXT(str_userid_0224f3ec, info->userId)
    ADD_TEXT(str_passwd_0224f3f4, info->password)
    ADD_TEXT(str_bssid, info->bssid)
    ADD_TEXT(str_apinfo_0224f404, info->apInfo)
    ADD_TEXT(str_gamecd_0224f40c, info->gameCode)
    ADD_TEXT(str_makercd, info->makerCode)
    ADD_TEXT(str_unitcd, info->unitCode)
    ADD_TEXT(str_macadr_0224f424, info->macAddress)
    ADD_TEXT(str_lang, info->language)
    ADD_TEXT(str_birth, info->birthday)
    ADD_TEXT(str_devtime, info->time)
    if (DWC_Http_Add_PostBase64Item(http, &str_devname, info->nickname, wcslen(info->nickname) * 2) != 0) {
        return 0;
    }
    if ((sendSsid == 1) && (DWC_Http_Add_PostBase64Item(http, &str_ssid, info->ssid, strlen(info->ssid)) != 0)) {
        return 0;
    }
    OS_SNPrintf(frame.text, 0x21, &str_Nitro_WiFi_SDK_d_d_0224f454, SDK_VERSION);
    if (DWC_Http_Add_HeaderItem(http, &str_User_Agent_0224f46c, frame.text) != 0) {
        return 0;
    }
    if (DWC_Http_Add_HeaderItem(http, &str_HTTP_X_GAMECD, info->gameCode) == 0) {
        return 1;
    }
    return 0;
}
