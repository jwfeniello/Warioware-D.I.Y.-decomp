/* GameSpy ghttp: the ends of a certificate's fields, and public functions
 * that only pass on to the internal ones. */
#include "wwdiy/gamespy.h"
#include "wwdiy/decls/main_lib_network.h"

extern char *ghiProxyAddress;
extern int ghiReferenceCount;

void ghiFreeLock(void);
void ghiLock(void);
void ghiUnlock(void);
void ghiEnumConnections(int (*function)(GHIConnection *));
void ghiCleanupConnections(void);
int ghiProcessConnection(GHIConnection *connection);
GHIPost *ghiNewPost(void);
int ghiPostAddXml(GHIPost *post, GSXmlWriter *xml);
int ghiEncryptorReadNBOLength(GHIBuffer *data, int *value, int size);
int ghiReadDataFromBuffer(GHIBuffer *data, char *destination, int length);

#define ASN1_SEQUENCE 0x30
#define ASN1_LONG_LENGTH 0x80 /* the rest is the number of length bytes */

/* Reads the head of an ASN.1 sequence (a part of a certificate) and returns
 * its length; 0 if it is none or longer than the data. */
int ghiEncryptorParseASN1Sequence(GHIBuffer *data, int *length)
{
    int longLength;
    signed char byte = 0;

    if (ghiReadDataFromBuffer(data, (char *)&byte, 1) == 0)
        return 0;
    if (byte != ASN1_SEQUENCE)
        return 0;
    if (ghiReadDataFromBuffer(data, (char *)&byte, 1) == 0)
        return 0;
    if ((byte & ASN1_LONG_LENGTH) == ASN1_LONG_LENGTH) {
        byte ^= ASN1_LONG_LENGTH;
        longLength = 0;
        if (ghiEncryptorReadNBOLength(data, &longLength, byte) == 0)
            return 0;
        if (longLength > data->length - data->position)
            return 0;
        *length = longLength;
        return 1;
    }
    if (byte > data->length - data->position)
        return 0;
    *length = byte;
    return 1;
}

/* Gives ghttp up for one user; the last one ends all requests. */
void ghttpCleanup(void)
{
    ghiLock();
    if (--ghiReferenceCount == 0) {
        ghiCleanupConnections();
        if (ghiProxyAddress != 0) {
            gsifree(ghiProxyAddress);
            ghiProxyAddress = 0;
        }
        ghiUnlock();
        ghiFreeLock();
        return;
    }
    ghiUnlock();
}

/* Lets every request work on; to be called all the time. */
void ghttpThink(void)
{
    ghiEnumConnections(ghiProcessConnection);
}

GHIPost *ghttpNewPost(void)
{
    return ghiNewPost();
}

int ghttpPostAddXml(GHIPost *post, GSXmlWriter *xml)
{
    return ghiPostAddXml(post, xml);
}
