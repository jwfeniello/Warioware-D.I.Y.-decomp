/* GameSpy sake: the lists inside a request's XML. */
#include "wwdiy/net_stack.h"

extern const char str_ns1_020c77c0[];
extern const char str_fields[];
extern const char str_string[];
extern const char str_recordids[];
extern const char str_int[];
extern const char str_ownerids[];
int gsXmlWriteOpenTag();
int gsXmlWriteCloseTag();
int gsXmlWriteStringElement();
int gsXmlWriteIntElement();

/* Each writes one list: the names of the fields wanted, the records wanted,
 * or the profiles whose records are wanted. */
void sakeiFillSoapRequestFieldNames(SakeRequest *request, char **names, int count) {
    int i;

    gsXmlWriteOpenTag(request->soapRequest, str_ns1_020c77c0, str_fields);
    i = 0;
    if (count > 0) {
        do {
            gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_string, names[i]);
            i += 1;
        } while (i < count);
    }
    gsXmlWriteCloseTag(request->soapRequest, str_ns1_020c77c0, str_fields);
}

void sakeiFillSoapRequestRecordIds(SakeRequest *request, int *recordIds, int count) {
    int i;

    gsXmlWriteOpenTag(request->soapRequest, str_ns1_020c77c0, str_recordids);
    i = 0;
    if (count > 0) {
        do {
            gsXmlWriteIntElement(request->soapRequest, str_ns1_020c77c0, str_int, recordIds[i]);
            i += 1;
        } while (i < count);
    }
    gsXmlWriteCloseTag(request->soapRequest, str_ns1_020c77c0, str_recordids);
}

void sakeiFillSoapRequestOwnerIds(SakeRequest *request, int *ownerIds, int count) {
    int i;

    gsXmlWriteOpenTag(request->soapRequest, str_ns1_020c77c0, str_ownerids);
    i = 0;
    if (count > 0) {
        do {
            gsXmlWriteIntElement(request->soapRequest, str_ns1_020c77c0, str_int, ownerIds[i]);
            i += 1;
        } while (i < count);
    }
    gsXmlWriteCloseTag(request->soapRequest, str_ns1_020c77c0, str_ownerids);
}
