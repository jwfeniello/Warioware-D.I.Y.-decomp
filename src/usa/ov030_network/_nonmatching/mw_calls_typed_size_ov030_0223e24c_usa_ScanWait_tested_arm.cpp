/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define usbap_scanWait ov030_0223e24c_usa_ScanWait
#define gDwcUtilUsbAp target_022557b8
#define memcmp target_020a8d1c
#define DC_InvalidateRange target_02093df0
#define str_NWCUSBAP_0224eed4 target_0224eed4
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* While the USB Connector is not ready to take this DS yet: looks through the
 * next scan for one that was seen before, and tells the caller when it has
 * become ready ("NWCUSBAP" in its name, then a byte whose bit 0 says so). A
 * result that no callback took is kept in `pending`. */
extern "C" void usbap_scanWait(WmScanResult *result)
{
    UsbScan *scan = gDwcUtilUsbAp;
    if (scan->pending) {
        void (*callback)(int) = scan->callback;
        if (callback)
            callback(scan->pending);
        return;
    }
    DC_InvalidateRange(scan->scanBuffer, sizeof(scan->scanBuffer));
    int count = result->bssDescCount;
    if (count <= 0)
        return;
    scan = *(UsbScan *volatile *)&gDwcUtilUsbAp;
    int i = 0;
    do {
        WmBssDesc *desc = result->bssDesc[i];
        if (!memcmp(desc->ssid, str_NWCUSBAP_0224eed4, 8) && (desc->ssid[9] & 1)) {
            UsbConnector *connector = scan->connectors;
            int j = 0;
            do {
                if (!memcmp(desc->bssid, connector, 6)) {
                    if (!scan->connectors[j].ready) {
                        void (*callback)(int) = scan->callback;
                        if (callback)
                            callback(1);
                        else
                            scan->pending = 1;
                        return;
                    }
                    break;
                }
                j++;
                connector++;
            } while (j < 16);
        }
        i++;
    } while (i < count);
}
