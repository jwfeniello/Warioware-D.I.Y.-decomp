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
