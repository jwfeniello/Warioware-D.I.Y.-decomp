/* GameSpy sake: the lists inside a request's XML. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeiFillSoapRequestFieldNames main_02077458_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s
#define sakeiFillSoapRequestRecordIds main_020774cc_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s
#define sakeiFillSoapRequestOwnerIds main_02077540_usa_m2c_consensus_access_sweep_sp2p4_deref_s32_s
#define str_ns1_020c77c0 target_020c77c0
#define gsXmlWriteOpenTag target_02055e04
#define gsXmlWriteCloseTag target_02055e84
#define str_fields target_020c77c4
#define str_recordids target_020c77d4
#define str_int target_020c77e0
#define str_ownerids target_020c77e4
#define gsXmlWriteIntElement target_020560a0
#define str_string target_020c77cc
#define gsXmlWriteStringElement target_02055f18
/* NAMES END */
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
