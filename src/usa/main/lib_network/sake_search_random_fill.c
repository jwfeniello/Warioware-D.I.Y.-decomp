/* GameSpy sake: the XML of the two kinds of search. */
#include "wwdiy/net_stack.h"

extern const char str_ns1_020c77c0[];
extern const char str_tableid_020c78b8[];
extern const char str_filter[];
extern const char str_sort[];
extern const char str_offset[];
extern const char str_max[];
extern const char str_targetfilter[];
extern const char str_surrounding[];
extern const char str_cacheFlag[];
int gsXmlWriteStringElement(void *, const char *, const char *, char *);
int gsXmlWriteIntElement(void *, const char *, const char *, int);
void sakeiFillSoapRequestFieldNames(SakeRequest *, char **, int);
void sakeiFillSoapRequestOwnerIds(SakeRequest *, int *, int);

/* SearchForRecords: filter, order and range of the records wanted. */
int sakeiSearchForRecordsFillSoapRequest(SakeRequest *request) {
    char *filter;
    char *sort;
    char *targetFilter;
    SakeSearchForRecordsInput *input;

    input = (SakeSearchForRecordsInput *)request->input;
    gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_tableid_020c78b8, input->tableId);
    filter = input->filter;
    if (filter != NULL) {
        gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_filter, filter);
    }
    sort = input->sort;
    if (sort != NULL) {
        gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_sort, sort);
    }
    gsXmlWriteIntElement(request->soapRequest, str_ns1_020c77c0, str_offset, input->offset);
    gsXmlWriteIntElement(request->soapRequest, str_ns1_020c77c0, str_max, input->maxRecords);
    targetFilter = input->targetRecordFilter;
    if (targetFilter != NULL) {
        gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_targetfilter, targetFilter);
    }
    gsXmlWriteIntElement(request->soapRequest, str_ns1_020c77c0, str_surrounding, input->surroundingRecordCount);
    sakeiFillSoapRequestOwnerIds(request, input->ownerIds, input->ownerIdCount);
    gsXmlWriteIntElement(request->soapRequest, str_ns1_020c77c0, str_cacheFlag, input->cacheFlag);
    sakeiFillSoapRequestFieldNames(request, input->fieldNames, input->fieldCount);
    return SAKE_START_SUCCESS;
}

/* GetRandomRecords: one record that passes the filter. */
int sakeiGetRandomRecordFillSoapRequest(SakeRequest *request) {
    char *filter;
    SakeGetRandomRecordInput *input;

    input = (SakeGetRandomRecordInput *)request->input;
    gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_tableid_020c78b8, input->tableId);
    filter = input->filter;
    if (filter != NULL) {
        gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_filter, filter);
    }
    gsXmlWriteIntElement(request->soapRequest, str_ns1_020c77c0, str_max, 1);
    sakeiFillSoapRequestFieldNames(request, input->fieldNames, input->fieldCount);
    return SAKE_START_SUCCESS;
}
