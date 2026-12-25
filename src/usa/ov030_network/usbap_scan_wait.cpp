#include "wwdiy/dwc_move.h"

/* While the USB Connector is not ready to take this DS yet: looks through the
 * next scan for one that was seen before, and tells the caller when it has
 * become ready ("NWCUSBAP" in its name, then a byte whose bit 0 says so). A
 * result that no callback took is kept in `pending`. */
extern "C" void usbap_scanWait(WmScanResult *result)
{
    WmBssDesc *desc;
    int i;
    int j;

    if (gDwcUtilUsbAp->pending) {
        if (gDwcUtilUsbAp->callback)
            gDwcUtilUsbAp->callback(gDwcUtilUsbAp->pending);
        return;
    }
    DC_InvalidateRange(gDwcUtilUsbAp->scanBuffer, sizeof(gDwcUtilUsbAp->scanBuffer));
    for (i = 0; i < result->bssDescCount; i++) {
        desc = result->bssDesc[i];
        if (memcmp(desc->ssid, str_NWCUSBAP_0224eed4, 8) || !(desc->ssid[9] & 1))
            continue;
        for (j = 0; j < 16; j++) {
            if (memcmp(desc->bssid, &gDwcUtilUsbAp->connectors[j], 6))
                continue;
            if (!gDwcUtilUsbAp->connectors[j].ready) {
                if (gDwcUtilUsbAp->callback)
                    gDwcUtilUsbAp->callback(1);
                else
                    gDwcUtilUsbAp->pending = 1;
                return;
            }
            break;
        }
    }
}
