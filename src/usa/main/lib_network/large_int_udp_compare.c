/* GameSpy common: division of big numbers, and the search order of the UDP
 * engine's message handlers by header. */
#include "wwdiy/gamespy.h"

extern int gsiLargeIntDiv(const unsigned int *dividend, unsigned int length,
                          const GSLargeInt *divisor, GSLargeInt *quotient,
                          GSLargeInt *remainder);
extern int memcmp(const void *a, const void *b, unsigned int size);

int gsLargeIntDiv(const GSLargeInt *dividend, const GSLargeInt *divisor,
                  GSLargeInt *quotient, GSLargeInt *remainder)
{
    return gsiLargeIntDiv(dividend->data, dividend->length, divisor, quotient,
                          remainder);
}

int gsUdpMsgHandlerCompare2(const GSUdpMessageHandler *a,
                            const GSUdpMessageHandler *b)
{
    return memcmp(a->header, b->header, GS_UDP_HEADER_LENGTH);
}
