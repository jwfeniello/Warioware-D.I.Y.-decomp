/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Ndi_response_list ov030_0224a32c_usa_DownloadResponseList
#define DWCi_Ndi_memcpy target_0224a734
#define DWCi_Ndi_strToInt target_0224a74c
#define DWCi_Ndi_memclr target_0224a720
#define NHTTP_GetHeaderField target_02246ebc
#define str_Content_Length_022521b8 target_022521b8
#define NHTTP_GetBodyAll target_02246fc0
#define DWCi_Ndi_getDecodeLenBASE64 target_02248fa4
#define DWCi_Ndi_decodeBASE64 target_022490c4
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The answer to "list": one line for each file with its name, description
 * (base64 of 16-bit text), three attributes and size, with tabs between
 * them. Returns 0 when a field is too long or a line too short. */
extern "C" int DWCi_Ndi_response_list(HttpResponse *response, NdRequest *request)
{
    char *body, *header;
    int ok = 0;
    DWCi_Ndi_memclr(request->u.list.files, request->u.list.count * sizeof(NdFileInfo));
    if (NHTTP_GetHeaderField(response, str_Content_Length_022521b8, &header) > 0 && header[0] == '0' &&
        !header[1])
        return 1;
    int length = NHTTP_GetBodyAll(response, &body);
    if (length > 0) {
        int pos = 0;
        for (int row = 0; row < request->u.list.count; row++) {
            if (pos >= length) {
                ok = 1;
                break;
            }
            int field;
            int start;
            int afterReturn;
            NdFileInfo *file;
            file = &request->u.list.files[row];
            field = 0;
            start = pos;
            afterReturn = 0;
            ok = 0;
            for (; pos < length; pos++) {
                if (body[pos] == '\r') {
                    afterReturn = 1;
                    continue;
                }
                if (afterReturn) {
                    if (body[pos] == '\n') {
                        if (field == 5) {
                            int digits = (pos - 1) - start;
                            if (digits > 8)
                                goto done;
                            int size = DWCi_Ndi_strToInt(body + start, digits);
                            if (size < 0)
                                goto done;
                            file->size = size;
                        }
                        ++pos;
                        ok = field >= 5;
                        break;
                    }
                } else if (body[pos] == '\t') {
                    switch (field) {
                    case 0:
                        if ((u32)(pos - start) > 32)
                            goto done;
                        DWCi_Ndi_memcpy(file->name, body + start, (pos - start));
                        break;
                    case 1:
                        if ((u32)DWCi_Ndi_getDecodeLenBASE64((pos - start)) > 102)
                            goto done;
                        DWCi_Ndi_decodeBASE64(file->description, body + start, (pos - start));
                        file->description[50] = 0;
                        break;
                    case 2:
                        if ((u32)(pos - start) > 10)
                            goto done;
                        DWCi_Ndi_memcpy(file->attr1, body + start, (pos - start));
                        break;
                    case 3:
                        if ((u32)(pos - start) > 10)
                            goto done;
                        DWCi_Ndi_memcpy(file->attr2, body + start, (pos - start));
                        break;
                    case 4:
                        if ((u32)(pos - start) > 10)
                            goto done;
                        DWCi_Ndi_memcpy(file->attr3, body + start, (pos - start));
                        break;
                    case 5:
                        if ((pos - start) > 8)
                            goto done;
                        {
                            int size = DWCi_Ndi_strToInt(body + start, (pos - start));
                            if (size < 0)
                                goto done;
                            file->size = size;
                        }
                        break;
                    }
                    ++field;
                    start = pos + 1;
                }
                afterReturn = 0;
            }
        }
    }
done:
    return ok;
}
