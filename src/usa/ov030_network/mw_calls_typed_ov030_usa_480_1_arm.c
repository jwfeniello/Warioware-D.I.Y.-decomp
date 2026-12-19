/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SETTINGlSetDnsP ov030_0223c834_usa_typed
#define DWCi_SETTINGlInit ov030_0223c580_usa_typed
#define DWCi_SETTINGlSetNetMask ov030_0223c7f8_usa_typed
#define DWCi_SETTINGlSetIp ov030_0223c7dc_usa_typed
#define scenesetusbready1_procBoth ov030_0223b74c_usa_typed
#define DWCi_SETTINGlSetDnsS ov030_0223c854_usa_typed
#define DWCi_SETTINGlSetGateway ov030_0223c814_usa_typed
#define search_startScan ov030_0223c21c_usa_typed
#define gDwcUtilSettings target_022557a8
#define DWCi_SETTINGlConvAddress target_0223d040
#define gDwcUtilUsbState target_02255790
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_HEAPlAllocEx target_022438b4
#define MATHi_CRC16InitTableRev target_020a6238
#define DWCi_BACKUPlRead target_02214570
#define DWCi_WINlGet target_0223e804
#define DWCi_WINlEnd target_0223e7c0
#define DWCi_ChangeScene target_0222de28
#define scenesetusbready1_procBoth1 target_0223b7a8
#define WM_StartScanEx target_0209f354
#define search_callback target_0223c348
#define gDwcUtilApScan target_022557a4
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The settings being edited: an address field's twelve digits go into the
 * setting as four bytes. */
void DWCi_SETTINGlSetDnsP(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, gDwcUtilSettings->edit.dnsPrimary);
}

/* Reads the saved connections from the DS's flash memory. */
void DWCi_SETTINGlInit(void)
{
    gDwcUtilSettings = DWCi_HEAPlAllocEx(sizeof(SettingWork), 32);
    MATHi_CRC16InitTableRev(gDwcUtilSettings->crcTable, 0xA001);
    DWCi_BACKUPlRead(gDwcUtilSettings);
}

void DWCi_SETTINGlSetNetMask(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, gDwcUtilSettings->netmask);
}

void DWCi_SETTINGlSetIp(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, gDwcUtilSettings->edit.ip);
}

/* The USB Connector screen's question while a connector is found but not
 * ready: waits for the dialog's button, notes the answer and goes on. */
void scenesetusbready1_procBoth(void)
{
    int button;

    button = DWCi_WINlGet();
    if (button != DIALOG_BUTTON_FIRST) {
        if (button != DIALOG_BUTTON_SECOND)
            return;
        gDwcUtilUsbState = 3;
        DWCi_SNDlPlay(UTIL_SOUND_CANCEL);
    } else {
        gDwcUtilUsbState = 1;
        DWCi_SNDlPlay(UTIL_SOUND_DECIDE);
    }
    DWCi_WINlEnd();
    DWCi_ChangeScene(scenesetusbready1_procBoth1);
}

void DWCi_SETTINGlSetDnsS(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, gDwcUtilSettings->edit.dnsSecondary);
}

void DWCi_SETTINGlSetGateway(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, gDwcUtilSettings->edit.gateway);
}

/* Starts one scan for access points. */
int search_startScan(void)
{
    return WM_StartScanEx(search_callback, gDwcUtilApScan->param) == WM_ERRCODE_OPERATING;
}
