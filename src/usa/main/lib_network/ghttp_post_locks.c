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
