/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Auth_SetCalInfoToHttp ov030_02210e74_usa_m2c_sweep_sp2p4_frame_28
#define DWC_Http_Add_PostBase64Item target_02211bc4
#define OS_SNPrintf target_02092cfc
#define DWC_Http_Add_HeaderItem target_02211ae8
#define strlen target_020ab40c
#define str_03d_03d target_0224f3d8
#define str_sdkver target_0224f3e4
#define str_userid_0224f3ec target_0224f3ec
#define str_passwd_0224f3f4 target_0224f3f4
#define str_bssid target_0224f3fc
#define str_apinfo_0224f404 target_0224f404
#define str_gamecd_0224f40c target_0224f40c
#define str_makercd target_0224f414
#define str_unitcd target_0224f41c
#define str_macadr_0224f424 target_0224f424
#define str_lang target_0224f42c
#define str_birth target_0224f434
#define str_devtime target_0224f43c
#define str_devname target_0224f444
#define str_ssid target_0224f44c
#define str_Nitro_WiFi_SDK_d_d_0224f454 target_0224f454
#define str_User_Agent_0224f46c target_0224f46c
#define str_HTTP_X_GAMECD target_0224f478
#define wcslen target_020ad12c
/* NAMES END */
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
