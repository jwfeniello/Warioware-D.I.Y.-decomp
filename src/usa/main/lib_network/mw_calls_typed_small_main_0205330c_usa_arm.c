/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SHA1Reset main_0205330c_usa_call
#define gsiSoapTaskThink main_02053980_usa_call
#define gsiSoapTaskCancel main_02053a40_usa_call
#define gsiSoapTaskCallback main_02053a78_usa_call
#define gsiSoapTaskCleanup main_02053a9c_usa_call
#define UTF8ToUCS2String main_02053c58_usa_call
#define gsUdpEngineGetEngine main_02053db0_usa
#define gsUdpEngineIsInitialized main_02054564_usa_call
#define gsUnicodeStringLen main_02054e28_usa_body
#define gsXmlFreeWriter main_02055188_usa_call
#define gsXmlFreeReader main_020551a4_usa_call
#define gsXmlCloseWriter main_020551c8_usa_call
#define gsiXmlUtilElementFree main_020551f0_usa_call
#define gsiXmlUtilAttributeFree main_020551f4_usa_call
#define gsXmlWriterGetData main_020551f8_usa_call
#define gsXmlWriterGetDataLength main_02055200_usa
#define gsifree target_0205122c
#define ArrayFree target_0204f7b8
#define gUdpEngine target_021ccd28
#define str_SOAP_ENV_Body_SOAP_ENV_Envelope target_020c432c
#define UTF8ToUCS2StringLen target_02053d30
#define gsiXmlUtilWriteString target_0205638c
#define ghttpRequestThink target_0205a3dc
#define ghttpCancelRequest target_0205a3fc
#define ghttpFreePost target_0205a474
#define strlen target_020ab40c
/* NAMES END */
/* GameSpy common: SHA-1 start, the callbacks of a SOAP task, text helpers and
 * the XML stream objects. */
#include "wwdiy/gamespy.h"

extern GSUdpEngine gUdpEngine;
extern char str_SOAP_ENV_Body_SOAP_ENV_Envelope[];

extern void ArrayFree(GSArray *array);
extern void gsifree(void *memory);
extern int UTF8ToUCS2StringLen(const char *text, unsigned short *wide, int length);
extern GSUdpEngine *target_02053db0(void);  /* gsUdpEngineGetEngine */
extern void target_020551a4(GSXmlReader *reader);  /* gsXmlFreeReader */
extern int gsiXmlUtilWriteString(GSXmlWriter *writer, const char *text);
extern int ghttpRequestThink(int request);
extern void ghttpCancelRequest(int request);
extern void ghttpFreePost(GHIPost *post);
extern int strlen(const char *text);

/* Starts a SHA-1; returns 1 without a context, 0 on success. */
int SHA1Reset(GSSHA1Context *context)
{
    if (context == 0)
        return 1;
    context->lengthLow = 0;
    context->lengthHigh = 0;
    context->blockIndex = 0;
    context->hash[0] = 0x67452301;
    context->hash[1] = 0xefcdab89;
    context->hash[2] = 0x98badcfe;
    context->hash[3] = 0x10325476;
    context->hash[4] = 0xc3d2e1f0;
    context->computed = 0;
    context->corrupted = 0;
    return 0;
}

/* A SOAP task lives until its HTTP request has ended. */
int gsiSoapTaskThink(GSSoapTask *soap)
{
    if (soap->completed != 0)
        return GSTaskResult_Finished;
    ghttpRequestThink(soap->httpRequest);
    return GSTaskResult_InProgress;
}

/* Cancels the HTTP request of a SOAP task that is not done yet. */
int gsiSoapTaskCancel(GSSoapTask *soap)
{
    int isCompleted = soap->completed;

    if (isCompleted == 0) {
        if (soap->httpRequest >= 0)
            ghttpCancelRequest(soap->httpRequest);
        soap->httpResult = GHTTPRequestCancelled;
        soap->completed = 1;
        return 1;
    }
    return isCompleted;
}

/* Hands the result of a SOAP request to whoever made it. */
void gsiSoapTaskCallback(GSSoapTask *soap)
{
    soap->callback(soap->httpResult, soap->request, soap->response, soap->userData);
}

/* Frees a SOAP task with its answer. */
int gsiSoapTaskCleanup(GSSoapTask *soap)
{
    if (soap->response != 0)
        target_020551a4(soap->response);
    if (soap->responseText != 0)
        gsifree(soap->responseText);
    if (soap->post != 0)
        ghttpFreePost(soap->post);
    gsifree(soap);
    return 1;
}

/* Converts a whole text; returns the number of 16 bit characters. */
int UTF8ToUCS2String(const char *text, unsigned short *wide)
{
    return UTF8ToUCS2StringLen(text, wide, strlen(text));
}

GSUdpEngine *gsUdpEngineGetEngine(void)
{
    return &gUdpEngine;
}

int gsUdpEngineIsInitialized(void)
{
    return target_02053db0()->initialized;
}

/* Length of a text of 16 bit characters. */
int gsUnicodeStringLen(unsigned short *text)
{
    unsigned short *end = text;

    while (*end++ != 0) {
    }
    return end - text - 1;
}

void gsXmlFreeWriter(GSXmlWriter *writer)
{
    gsifree(writer->buffer);
    gsifree(writer);
}

void gsXmlFreeReader(GSXmlReader *reader)
{
    ArrayFree(reader->attributes);
    ArrayFree(reader->elements);
    gsifree(reader);
}

/* Ends the SOAP envelope of a request; 0 if the text cannot grow. */
int gsXmlCloseWriter(GSXmlWriter *writer)
{
    if (gsiXmlUtilWriteString(writer, str_SOAP_ENV_Body_SOAP_ENV_Envelope) == 0)
        return 0;
    writer->closed = 1;
    return 1;
}

/* Elements and attributes point into the text, so there is nothing to free. */
void gsiXmlUtilElementFree(void *element)
{
}

void gsiXmlUtilAttributeFree(void *attribute)
{
}

const char *gsXmlWriterGetData(GSXmlWriter *writer)
{
    return writer->buffer;
}

int gsXmlWriterGetDataLength(GSXmlWriter *writer)
{
    return writer->length;
}
