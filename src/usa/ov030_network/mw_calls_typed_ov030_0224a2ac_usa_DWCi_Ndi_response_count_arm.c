/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_response_count ov030_0224a2ac_usa_DWCi_Ndi_response_count
#define NHTTP_GetBodyAll target_02246fc0
#define DWCi_Ndi_strToInt target_0224a74c
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The answer to "count": a number. Returns 0 when it makes no sense. */
int DWCi_Ndi_response_count(HttpResponse *response, NdRequest *request)
{
    char *body;
    int size = NHTTP_GetBodyAll(response, &body);
    if (size >= 0) {
        *request->u.count = DWCi_Ndi_strToInt(body, size);
        return *request->u.count >= 0;
    }
    return 0;
}
