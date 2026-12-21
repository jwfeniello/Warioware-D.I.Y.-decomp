/* GameSpy common: one character to UTF-8, and how the UDP engine finds and
 * frees its list entries (0 = equal). */
#include "wwdiy/gamespy.h"

void ArrayFree(GSArray *array);
int memcmp(const void *a, const void *b, unsigned int size);

/* Writes a 16 bit character as 1 to 3 bytes; returns how many. */
int _UCS2CharToUTF8String(unsigned int character, char *text)
{
    if (character <= 0x7F) {
        text[0] = character;
        return 1;
    }
    if (character <= 0x7FF) {
        text[0] = ((int)character >> 6) | 0xC0;
        text[1] = (character & 0x3F) | 0x80;
        return 2;
    }
    text[0] = ((int)character >> 12) | 0xE0;
    text[1] = (((int)character >> 6) & 0x3F) | 0x80;
    text[2] = (character & 0x3F) | 0x80;
    return 3;
}

void gsUdpMsgHandlerFree(GSUdpMessageHandler *handler)
{
    ArrayFree(handler->pendingConnections);
}

/* By the message a connection attempt starts with. */
int gsUdpMsgHandlerCompare(const GSUdpMessageHandler *a, const GSUdpMessageHandler *b)
{
    return memcmp(a->initialMessage, b->initialMessage, GS_UDP_HEADER_LENGTH);
}

/* By address. */
int gsUdpRemotePeerCompare(const GSUdpRemotePeer *a, const GSUdpRemotePeer *b)
{
    if (a->ip != b->ip)
        return 1;
    if (a->port != b->port)
        return 1;
    return 0;
}

/* By connection. */
int gsUdpRemotePeerCompare2(const GSUdpRemotePeer *a, const GSUdpRemotePeer *b)
{
    if (a->connection != b->connection)
        return 1;
    return 0;
}
