/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilAddressSettings_WaitFadeOut ov030_02236060_usa_narrow_args
#define gDwcUtilSettingsList target_0225574c
#define DWCi_SetParam_ target_0222de38
#define DWCi_ChangeScene target_0222de28
#define MI_CpuFill8 target_0209561c
#define DWCi_SetParam2_ target_0222de74
#define DWCUtilAddressSettings_WaitFadeOut_bss_02255754 target_02255754
#define DWCi_BACKUPlConvMaskCidr target_022146d0
#define str_char_ybObjMain_ncl_l_0225144c target_0225144c
#define DWCi_EFFlCheck target_022429bc
#define DWCi_TSKlDeleteEx target_02244c48
#define DWCi_OBJlDelete target_022443c0
#define DWCi_ARClRelease target_02242078
#define DWCi_GXlInvisible target_02243524
#define DWCi_SETTINGlGet target_0223c5d8
#define DWCi_SBlEnd target_0223bafc
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_FOCUSlDelete target_0222a254
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SCREENlEnd target_0223b870
#define DWCi_CMNlLoadResource target_02229e60
#define GX_LoadOBJPltt target_020918d8
#define DWCi_SceneSetEdit32 target_02233548
#define DWCi_SceneSetEditAddress target_02234088
#define DWCi_SceneSetTest target_0223a368
#define DWCi_SceneSetListSave target_02237868
#define DWCi_SceneSetSelectAp target_02238e70
#define DWCi_SETTINGlSetSetting target_0223c9fc
#define DWCi_SceneSetSelectWay target_02239bb0
#define DWCi_HEAPlFree_ target_022438d8
/* NAMES END */
#include "wwdiy/dwc_util.h"

extern DwcUtilSettingsList *DWCUtilAddressSettings_WaitFadeOut_bss_02255754;           /* gDwcUtilSettingsList.list */
s8 DWCi_BACKUPlConvMaskCidr(const u8 *netMask);
void MI_CpuFill8(void *data, int value, u32 size);

extern const char str_char_ybObjMain_ncl_l_0225144c[];

/* Once it is faded out: frees the list and starts the scene that belongs to
 * what was chosen, the entry of a setting, the test, saving, or the scene
 * before the list. */
void DWCUtilAddressSettings_WaitFadeOut(void) {
    DwcUtilSprite *setupIcon;
    s32 field;
    s32 i;
    u8 chosen;
    DwcUtilSettingsEdit *settings;

    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_TSKlDeleteEx(DWC_UTIL_TASKS_FRAME, gDwcUtilSettingsList.list->task);
    DWCi_TSKlDeleteEx(DWC_UTIL_TASKS_VBLANK, gDwcUtilSettingsList.list->vblankTask);
    for (i = 0; i < 7; i++) {
        DWCi_OBJlDelete(gDwcUtilSettingsList.list->marks[i]);
    }
    setupIcon = gDwcUtilSettingsList.list->setupIcon;
    if (setupIcon != NULL) {
        DWCi_OBJlDelete(setupIcon);
    }
    DWCi_SBlEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    DWCi_FOCUSlDelete();
    if (gDwcUtilSettingsList.list->chosen != DWC_UTIL_ITEM_SAVE) {
        DWCi_COMMENTlDelete();
    }
    DWCi_SCREENlEnd();
    DWCi_ARClRelease(gDwcUtilSettingsList.list->backScreen);
    for (i = 0; i < 2; i++) {
        DWCi_ARClRelease(gDwcUtilSettingsList.list->palettes[i]);
    }
    DWCi_CMNlLoadResource(str_char_ybObjMain_ncl_l_0225144c, GX_LoadOBJPltt);
    DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS);
    DWC_UTIL_MAIN_BG0OFS = 0;
    DWC_UTIL_MAIN_BG2OFS = 0;
    DWC_UTIL_REG16(DWC_UTIL_MAIN_BG2CNT) = (DWC_UTIL_REG16(DWC_UTIL_MAIN_BG2CNT) & 0x43) | 0xE10;
    chosen = gDwcUtilSettingsList.list->chosen;
    switch (chosen) {
    default:
        break;
    case DWC_UTIL_ITEM_SSID:
    case DWC_UTIL_ITEM_KEY:
        DWCi_SetParam2_(chosen, 0);
        DWCi_SetParam_(2, 0);
        DWCi_ChangeScene(DWCi_SceneSetEdit32);
        break;
    case DWC_UTIL_ITEM_IP:
    case DWC_UTIL_ITEM_NET_MASK:
    case DWC_UTIL_ITEM_GATEWAY:
    case DWC_UTIL_ITEM_DNS1:
    case DWC_UTIL_ITEM_DNS2:
        field = chosen - DWC_UTIL_ITEM_IP;          /* 0-4 without the gap before the DNS servers */
        if (chosen >= DWC_UTIL_ITEM_DNS1) {
            field -= 2;
        }
        DWCi_SetParam_(2, 0);
        DWCi_SetParam2_(field, 0);
        DWCi_ChangeScene(DWCi_SceneSetEditAddress);
        break;
    case DWC_UTIL_ITEM_TEST:
        settings = DWCi_SETTINGlGet();
        settings->maskBits = DWCi_BACKUPlConvMaskCidr(settings->netMask);
        if (settings->autoIp != 0) {
            MI_CpuFill8(settings->ip, 0, 4);
            MI_CpuFill8(settings->gateway, 0, 4);
            MI_CpuFill8(settings->netMask, 0, 4);
            settings->maskBits = 0;
        }
        if (settings->autoDns != 0) {
            MI_CpuFill8(settings->dns, 0, 8);
        }
        DWCi_SetParam_(2, 0);
        DWCi_SetParam2_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetTest);
        break;
    case DWC_UTIL_ITEM_SAVE:
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetListSave);
        break;
    case DWC_UTIL_ITEM_BACK:
        if ((u8)gDwcUtilSettingsList.returnTo == 0) {
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        } else {
            DWCi_SETTINGlSetSetting(DWCi_SETTINGlGet()->connection);
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        }
        break;
    }
    DWCi_HEAPlFree_(&DWCUtilAddressSettings_WaitFadeOut_bss_02255754);
}
