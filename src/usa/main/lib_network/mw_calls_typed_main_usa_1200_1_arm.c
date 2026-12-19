/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsLargeIntDiv main_0205218c_usa_typed
#define gsUdpMsgHandlerCompare2 main_02053ddc_usa_typed
#define gsiLargeIntDiv target_020521ac
#define memcmp target_020a8d1c
/* NAMES END */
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
