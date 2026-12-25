/* GameSpy ghttp: sending the XML part of a post. */
#include "wwdiy/gamespy.h"

const char *gsXmlWriterGetData(GSXmlWriter *writer);
int gsXmlWriterGetDataLength(GSXmlWriter *writer);
int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int length);
int ghiEncryptDataToBuffer(GHIBuffer *buffer, const char *data, unsigned int length);
int ghiSendBufferedData(GHIConnection *connection);
int ghiTrySendThenBuffer(GHIConnection *connection, const char *data, unsigned int length);
void ghiResetBuffer(GHIBuffer *buffer);

/* Sends a XML text at once; in a DIME message zero bytes fill it up to a
 * multiple of four. */
GHIPostingResult ghiPostXmlStateDoPosting(GHIPostState *state, GHIConnection *connection)
{
    const char *text;
    GSXmlWriter *xml = state->data->xml;
    const char padding[3] = { '\0', '\0', '\0' };
    unsigned int paddingLength = 0;

    if (connection->post->useDIME != 0) {
        paddingLength = 4 - gsXmlWriterGetDataLength(xml) % 4;
        if (paddingLength == 4)
            paddingLength = 0;
    }
    if (connection->encryptor.engine == GHTTPEncryptionEngine_None) {
        text = gsXmlWriterGetData(xml);
        if (ghiTrySendThenBuffer(connection, text, gsXmlWriterGetDataLength(xml)) == 0)
            return GHIPostingError;
        if (ghiTrySendThenBuffer(connection, padding, paddingLength) == 0)
            return GHIPostingError;
        return GHIPostingDone;
    }
    text = gsXmlWriterGetData(xml);
    if (ghiAppendDataToBuffer(&connection->encodeBuffer, text,
                              gsXmlWriterGetDataLength(xml)) == 0 ||
        ghiAppendDataToBuffer(&connection->encodeBuffer, padding, paddingLength) == 0 ||
        ghiEncryptDataToBuffer(&connection->sendBuffer, connection->encodeBuffer.data,
                               connection->encodeBuffer.length) == 0)
        return GHIPostingError;
    ghiResetBuffer(&connection->encodeBuffer);
    if (ghiSendBufferedData(connection) == 0)
        return GHIPostingError;
    if (connection->sendBuffer.position == connection->sendBuffer.length)
        ghiResetBuffer(&connection->sendBuffer);
    return GHIPostingDone;
}
