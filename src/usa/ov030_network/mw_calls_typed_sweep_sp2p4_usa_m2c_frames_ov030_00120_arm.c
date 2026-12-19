/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Add_PostBase64Item target_02211bc4
#define Strlen_020ab40c target_020ab40c
#define OS_SNPrintf target_02092cfc
#define DWC_Http_Add_HeaderItem target_02211ae8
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
#define Wcslen target_020ad12c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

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
s32 Wcslen();
s32 DWC_Http_Add_HeaderItem();
s32 DWC_Http_Add_PostBase64Item();
u32 Strlen_020ab40c();

s32 ov030_02210e74_usa_m2c_sweep_sp2p4_frame_28(s8 *arg0, s8 *arg1, s32 arg2) {
    struct {
        s8 sp4;
        u8 pad_5[35];
    } frame;

    OS_SNPrintf(&frame.sp4, 0x21, &str_03d_03d, 3U, (s8 *)1);
    if (DWC_Http_Add_PostBase64Item(arg0, &str_sdkver, &frame.sp4, Strlen_020ab40c(&frame.sp4)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_userid_0224f3ec, arg1, Strlen_020ab40c(arg1)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_passwd_0224f3f4, arg1 + 0xE, Strlen_020ab40c(arg1 + 0xE)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_bssid, arg1 + 0x41, Strlen_020ab40c(arg1 + 0x41)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_apinfo_0224f404, arg1 + 0x6F, Strlen_020ab40c(arg1 + 0x6F)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_gamecd_0224f40c, arg1 + 0x15, Strlen_020ab40c(arg1 + 0x15)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_makercd, arg1 + 0x1A, Strlen_020ab40c(arg1 + 0x1A)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_unitcd, arg1 + 0x1D, Strlen_020ab40c(arg1 + 0x1D)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_macadr_0224f424, arg1 + 0x1F, Strlen_020ab40c(arg1 + 0x1F)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_lang, arg1 + 0x2C, Strlen_020ab40c(arg1 + 0x2C)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_birth, arg1 + 0x2F, Strlen_020ab40c(arg1 + 0x2F)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_devtime, arg1 + 0x34, Strlen_020ab40c(arg1 + 0x34)) != 0) {
        return 0;
    }
    if (DWC_Http_Add_PostBase64Item(arg0, &str_devname, arg1 + 0x7E, Wcslen(arg1 + 0x7E) * 2) != 0) {
        return 0;
    }
    if ((arg2 == 1) && (DWC_Http_Add_PostBase64Item(arg0, &str_ssid, arg1 + 0x4E, Strlen_020ab40c(arg1 + 0x4E)) != 0)) {
        return 0;
    }
    OS_SNPrintf(&frame.sp4, 0x21, &str_Nitro_WiFi_SDK_d_d_0224f454, 3U, (s8 *)1);
    if (DWC_Http_Add_HeaderItem(arg0, &str_User_Agent_0224f46c, &frame.sp4) != 0) {
        return 0;
    }
    if (DWC_Http_Add_HeaderItem(arg0, &str_HTTP_X_GAMECD, arg1 + 0x15) == 0) {
        return 1;
    }
    return 0;
}

