/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiPostXmlStateDoPosting main_0205afa8_usa_narrow_args
#define gsXmlWriterGetDataLength target_02055200
#define gsXmlWriterGetData target_020551f8
#define ghiAppendDataToBuffer target_02056f1c
#define ghiTrySendThenBuffer target_02057848
#define ghiResetBuffer target_02057304
#define ghiEncryptDataToBuffer target_0205701c
#define ghiSendBufferedData target_02057324
/* NAMES END */
/* GameSpy ghttp: sending the XML part of a post. Draft: the build uses the
 * retail code. */
#include "wwdiy/gamespy.h"

const char *gsXmlWriterGetData(GSXmlWriter *writer);
int gsXmlWriterGetDataLength(GSXmlWriter *writer);
int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int length);
int ghiEncryptDataToBuffer(GHIBuffer *buffer, const char *data, unsigned int length);
int ghiSendBufferedData(GHIConnection *connection);
int ghiTrySendThenBuffer(GHIConnection *connection, const char *data, unsigned int length);
void ghiResetBuffer(GHIBuffer *buffer);

#pragma always_inline on

/* Sends a XML text at once; in a DIME message zero bytes fill it up to a
 * multiple of four. Returns 0 on an error. */
int ghiPostXmlStateDoPosting(GHIPostState *state, GHIConnection *connection)
{
    char zeros[3];
    char *padding = zeros;
    const char *text;
    GSXmlWriter *xml = state->data->xml;
    unsigned int paddingLength = 0;

    padding[0] = 0;
    padding[1] = 0;
    padding[2] = 0;
    if (connection->post->useDIME != 0) {
        paddingLength = 4 - gsXmlWriterGetDataLength(xml) % 4;
        if (paddingLength == 4)
            paddingLength = 0;
    }
    if (connection->encryptor.engine == GHTTPEncryptionEngine_None) {
        text = gsXmlWriterGetData(xml);
        if (ghiTrySendThenBuffer(connection, text, gsXmlWriterGetDataLength(xml)) == 0)
            return 0;
        return !!ghiTrySendThenBuffer(connection, zeros, paddingLength);
    }
    text = gsXmlWriterGetData(xml);
    if (ghiAppendDataToBuffer(&connection->encodeBuffer, text,
                              gsXmlWriterGetDataLength(xml)) == 0 ||
        ghiAppendDataToBuffer(&connection->encodeBuffer, zeros, paddingLength) == 0 ||
        ghiEncryptDataToBuffer(&connection->sendBuffer, connection->encodeBuffer.data,
                               connection->encodeBuffer.length) == 0)
        return 0;
    ghiResetBuffer(&connection->encodeBuffer);
    if (ghiSendBufferedData(connection) == 0)
        return 0;
    if (connection->sendBuffer.position == connection->sendBuffer.length)
        ghiResetBuffer(&connection->sendBuffer);
    return 1;
}
