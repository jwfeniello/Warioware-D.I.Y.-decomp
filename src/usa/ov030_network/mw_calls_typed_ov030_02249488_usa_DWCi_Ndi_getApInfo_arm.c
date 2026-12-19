/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_getApInfo ov030_02249488_usa_DWCi_Ndi_getApInfo
#define gNdApInfo target_02256740_a1
#define str_00_0000000_00 target_0224f104
#define DWC_GetApInfo target_022163b8
#define DWCi_Ndi_intToStr target_0224a758
#define DWCi_Ndi_memcpy target_0224a734
#define gNdApName target_02256748
#define DWCi_Ndi_encodeBASE64 target_02248fcc
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The text "tt:a-nnnnnnnnn" of the access point: its type, and for types 4
 * and 8 (probably the public ones) an area digit and a name. */
typedef struct ApText {
    char text[13];
} ApText;

extern const ApText str_00_0000000_00;
extern ApInfo target_02256740; /* gNdApInfo again: retail holds its address twice */

/* Writes the access point's text as base64. Returns 0 when DWC knows no
 * access point. */
int DWCi_Ndi_getApInfo(char *dest)
{
    ApText apText = str_00_0000000_00;
    if (DWC_GetApInfo(&target_02256740)) {
        int type = gNdApInfo.type;
        if (type >= 0 && type < 10)
            apText.text[1] = type + '0';
        else if (type >= 10 && type < 100)
            DWCi_Ndi_intToStr(apText.text, type);
        if (gNdApInfo.type == 4 || gNdApInfo.type == 8) {
            int areaCode = gNdApInfo.areaCode;
            if (areaCode >= 0 && areaCode < 10)
                apText.text[3] = areaCode + '0';
            DWCi_Ndi_memcpy(apText.text + 4, gNdApName, 9);
        }
        DWCi_Ndi_encodeBASE64(dest, apText.text, 13);
        return 1;
    }
    return 0;
}
