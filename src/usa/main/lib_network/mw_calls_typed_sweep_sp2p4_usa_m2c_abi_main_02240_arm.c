/* GameSpy common: start of a SOAP request, and UTF-8 to 16 bit text. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsiExecuteSoap main_02053858_usa_m2c_abi_sweep_sp2p4_natural
#define _UTF8ToUCS2ConversionLengthOnly main_02053c7c_usa_m2c_abi_sweep_sp2p4_natural
#define UTF8ToUCS2StringAlloc main_02053cf8_usa_m2c_abi_sweep_sp2p4_natural
#define gsimalloc target_020511fc
#define gsifree target_0205122c
#define gsiCoreCreateTask target_02051abc
#define gsiCoreExecuteTask target_020519dc
#define gsiSoapTaskExecute target_020539a4
#define gsiSoapTaskThink target_02053980
#define gsiSoapTaskCancel target_02053a40
#define gsiSoapTaskCallback target_02053a78
#define gsiSoapTaskCleanup target_02053a9c
#define UTF8ToUCS2String target_02053c58
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

void *gsimalloc(unsigned int size);
void gsifree(void *memory);
GSTask *gsiCoreCreateTask(void);
void gsiCoreExecuteTask(GSTask *task, unsigned int timeout);
void gsiSoapTaskExecute(void *soap);
int gsiSoapTaskThink(void *soap);
void gsiSoapTaskCancel(void *soap);
void gsiSoapTaskCallback(void *soap, int result);
int gsiSoapTaskCleanup(void *soap);
int UTF8ToUCS2String(const char *text, unsigned short *wide);
int target_02053c7c(const char *text);  /* _UTF8ToUCS2ConversionLengthOnly */

/* Sends a SOAP request over HTTP as a core task; the callback gets the answer.
 * Returns NULL without memory. */
GSSoapTask *gsiExecuteSoap(const char *url, const char *service,
                           GSXmlWriter *request,
                           void (*callback)(int, GSXmlWriter *, GSXmlReader *, void *),
                           void *userData)
{
    GSSoapTask *soap;
    GSTask *task;

    soap = gsimalloc(sizeof(GSSoapTask));
    if (soap == NULL)
        return NULL;
    soap->callback = callback;
    soap->customCallback = NULL;
    soap->url = url;
    soap->service = service;
    soap->request = request;
    soap->post = NULL;
    soap->response = NULL;
    soap->responseText = NULL;
    soap->userData = userData;
    soap->httpResult = GHTTPSuccess;
    soap->completed = 0;
    task = gsiCoreCreateTask();
    if (task == NULL) {
        gsifree(soap);
        return NULL;
    }
    task->callback = gsiSoapTaskCallback;
    task->execute = gsiSoapTaskExecute;
    task->think = gsiSoapTaskThink;
    task->cleanup = gsiSoapTaskCleanup;
    task->cancel = gsiSoapTaskCancel;
    task->data = soap;
    soap->task = task;
    gsiCoreExecuteTask(task, 0);
    return soap;
}

/* Number of 16 bit characters an UTF-8 text becomes. A broken sequence counts
 * byte by byte. */
int _UTF8ToUCS2ConversionLengthOnly(const char *text)
{
    const unsigned char *next = (const unsigned char *)text;
    int length = 0;

    if (next == NULL)
        return 0;
    while (*(const char *)next != 0) {
        if ((next[0] & 0xE0) == 0xC0 && (next[1] & 0xC0) == 0x80)
            next += 2;
        else if ((next[0] & 0xF0) == 0xE0 && (next[1] & 0xC0) == 0x80 &&
                 (next[2] & 0xC0) == 0x80)
            next += 3;
        else
            next += 1;
        length += 1;
    }
    return length;
}

/* Converts a text into newly allocated memory. */
unsigned short *UTF8ToUCS2StringAlloc(const char *text)
{
    unsigned short *wide;

    if (text == NULL)
        return NULL;
    wide = gsimalloc((target_02053c7c(text) + 1) * 2);
    UTF8ToUCS2String(text, wide);
    return wide;
}
