/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsXmlMoveToStart main_02056620_usa
#define ghiAppendIntToBuffer main_020572cc_usa_call
#define ghiResetBuffer main_02057304_usa_body
#define ghiCallPostCallback main_0205750c_usa_call
#define ghiCreateLock main_0205755c_usa_call
#define ghiFreeLock main_02057560_usa_call
#define ghiLock main_02057564_usa_call
#define ghiUnlock main_02057568_usa_call
#define ghiCertificateChainIsValid main_02058da4_usa
#define ghttpPostA main_0205a244_usa_call
#define ghttpPostSetAutoFree main_0205a460_usa_call
#define ghttpFreePost main_0205a474_usa_call
#define ghiPostSetAutoFree main_0205a610_usa
#define ghiIsPostAutoFree main_0205a618_usa
#define ghiFreePost main_0205a620_usa_call
#define ghiPostAddXml main_0205a718_usa_call
#define ghiPostGetContentLength main_0205ab64_usa_call
#define str_decimal_020c43f4 target_020c43f4
#define ArrayFree target_0204f7b8
#define ArrayLength target_0204f800
#define ArrayAppend target_0204f834
#define gsifree target_0205122c
#define ghiAppendDataToBuffer target_02056f1c
#define ghttpPostExA target_0205a278
#define ghiPostGetNoFilesContentLength target_0205a7b4
#define ghiPostGetHasFilesContentLength target_0205a84c
#define OS_SPrintf target_02092cbc
/* NAMES END */
/* GameSpy: XML reader position, and small parts of ghttp: buffers, the post
 * callback, the (empty) locks and the posts. */
#include "wwdiy/gamespy.h"

extern char str_decimal_020c43f4[];

extern void ArrayFree(GSArray *array);
extern int ArrayLength(GSArray *array);
extern void ArrayAppend(GSArray *array, const void *element);
extern void gsifree(void *memory);
extern int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int length);
extern int ghttpPostExA(const char *url, const char *headers, GHIPost *post,
                        int throttle, int blocking, void *progressCallback,
                        void *completedCallback, void *param);
extern void target_0205a610(GHIPost *post, int autoFree);  /* ghiPostSetAutoFree */
extern void target_0205a620(GHIPost *post);  /* ghiFreePost */
extern int ghiPostGetNoFilesContentLength(GHIConnection *connection);
extern int ghiPostGetHasFilesContentLength(GHIConnection *connection);
extern int OS_SPrintf(char *destination, const char *format, ...);

/* Puts the reader in front of the first element. */
int gsXmlMoveToStart(GSXmlReader *reader)
{
    reader->elementIndex = -1;
    reader->valueIndex = -1;
    return 1;
}

int ghiAppendIntToBuffer(GHIBuffer *buffer, int value)
{
    char text[16];

    OS_SPrintf(text, str_decimal_020c43f4, value);
    return ghiAppendDataToBuffer(buffer, text, 0);
}

/* Empties a buffer but keeps its memory. */
void ghiResetBuffer(GHIBuffer *buffer)
{
    buffer->length = 0;
    buffer->position = 0;
    if (buffer->readOnly == 0)
        buffer->data[0] = 0;
}

/* Tells the user of a request how much of its post is sent. */
void ghiCallPostCallback(GHIConnection *connection)
{
    if (connection->postCallback != 0) {
        int objectCount = ArrayLength(connection->postStates);
        connection->postCallback(connection->request, connection->postBytesPosted,
                                 connection->postTotalBytes, connection->postIndex,
                                 objectCount, connection->callbackParam);
    }
}

/* The requests are only used from one thread here: the locks are empty. */
void ghiCreateLock(void)
{
}

void ghiFreeLock(void)
{
}

void ghiLock(void)
{
}

void ghiUnlock(void)
{
}

/* This version does not check the server's certificates. */
int ghiCertificateChainIsValid(GHISslState *session)
{
    return 1;
}

/* Starts a POST request without own headers, throttle or progress callback;
 * returns the request's number or a negative error. */
int ghttpPostA(const char *url, GHIPost *post, int blocking, void *completedCallback,
               void *param)
{
    return ghttpPostExA(url, 0, post, 0, blocking, 0, completedCallback, param);
}

void ghttpPostSetAutoFree(GHIPost *post, int autoFree)
{
    if (post != 0)
        target_0205a610(post, autoFree);
}

void ghttpFreePost(GHIPost *post)
{
    if (post != 0)
        target_0205a620(post);
}

void ghiPostSetAutoFree(GHIPost *post, int autoFree)
{
    post->autoFree = autoFree;
}

int ghiIsPostAutoFree(GHIPost *post)
{
    return post->autoFree;
}

void ghiFreePost(GHIPost *post)
{
    ArrayFree(post->data);
    gsifree(post);
}

/* Adds the text of an XML writer to a post. Together with files the post
 * becomes a DIME message. */
int ghiPostAddXml(GHIPost *post, GSXmlWriter *xml)
{
    GHIPostData data;

    data.xml = xml;
    data.type = GHIXmlData;
    ArrayAppend(post->data, &data);
    post->hasSoap = 1;
    if (post->hasFiles == 1)
        post->useDIME = 1;
    return 1;
}

int ghiPostGetContentLength(GHIConnection *connection)
{
    if (connection->post == 0)
        return 0;
    if (connection->post->hasFiles != 0)
        return ghiPostGetHasFilesContentLength(connection);
    return ghiPostGetNoFilesContentLength(connection);
}
