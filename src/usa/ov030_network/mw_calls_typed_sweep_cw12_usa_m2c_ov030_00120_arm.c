/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_FinishHeader ov030_022112dc_usa_m2c_sweep_cw12_natural
#define DWC_Http_Add_HeaderItem target_02211ae8
#define OS_SNPrintf target_02092cfc
#define str_Connection_0224f4e8 target_0224f4e8
#define str_close_ov030 target_0224f4f4
#define gHttpBlankLine target_0224f4fc
#define gHttpDecimalFormat target_0224f504
#define str_Content_Length_0224f508 target_0224f508
#define strstr target_020ab7b4
#define strlen target_020ab40c
/* NAMES END */
#include "wwdiy/dwc_core.h"

void OS_SNPrintf();
extern s8 str_Connection_0224f4e8;
extern s8 str_close_ov030;
extern s8 gHttpBlankLine;
extern s8 gHttpDecimalFormat;
extern s8 str_Content_Length_0224f508;
s32 DWC_Http_Add_HeaderItem();
char *strstr();
u32 strlen();

/* Ends the request's header with "Connection: close" and the length of the
 * body. Returns 0, or 1 if it does not fit. */
s32 DWC_Http_FinishHeader(HttpWork *http) {
    s8 text;                   /* the start of 7 bytes on the stack */
    u32 length;

    if (DWC_Http_Add_HeaderItem(http, &str_Connection_0224f4e8, &str_close_ov030) != 0) {
        return 1;
    }
    length = strlen(strstr(http->request.base, &gHttpBlankLine) + 4);
    if (length != 0) {
        OS_SNPrintf(&text, 7, &gHttpDecimalFormat, length);
        if (DWC_Http_Add_HeaderItem(http, &str_Content_Length_0224f508, &text) != 0) {
            return 1;
        }
    }
    return 0;
}
