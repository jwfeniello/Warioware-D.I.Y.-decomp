/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_getDSdesc ov030_02249588_usa_compiler_versions
#define DWCi_Ndi_encodeBASE64 target_02248fcc
#define DWCi_Ndi_memclr target_0224a720
#define DWCi_BM_GetWiFiInfo target_02214378
#define DWCi_Ndi_intToStrFigure target_0224a764
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* What identifies this DS to the server, as base64: the game code of the card
 * and the Wi-Fi user ID with 13 digits. Returns 0 without a user ID. */
int DWCi_Ndi_getDSdesc(char *romCode, char *userId)
{
    char digits[16];
    union {
        u64 userId;
        u32 words[5];
    } info;

    DWCi_Ndi_memclr(&info, 20);
    DWCi_BM_GetWiFiInfo(&info);
    if (info.userId != 0) {
        if (DWCi_Ndi_intToStrFigure(digits, *(u64 *)info.words, 13) >= 0) {
            DWCi_Ndi_encodeBASE64(userId, digits, 13);
            DWCi_Ndi_encodeBASE64(romCode, (void *)0x027FFE0C /* in the ROM's header */, 4);
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}
