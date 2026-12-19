/* GameSpy common: failure of the UDP engine's socket. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsUdpSocketError main_02053e38_usa_refined
#define gsUdpEngineGetEngine target_02053db0
#define ArrayLength target_0204f800
#define ArrayNth target_0204f808
/* NAMES END */
#include "wwdiy/gamespy.h"

extern GSUdpEngine *gsUdpEngineGetEngine(void);
int ArrayLength(GSArray *array);
void *ArrayNth(GSArray *array, int index);

/* Tells the app and every message handler of a network error. */
void gsUdpSocketError(void)
{
    int i;
    int count;
    GSUdpEngine *engine = gsUdpEngineGetEngine();

    if (engine->networkError != 0)
        engine->networkError(GS_UDP_NETWORK_ERROR, engine->userData);
    count = ArrayLength(engine->messageHandlers);
    for (i = 0; i < count; i++) {
        GSUdpMessageHandler *handler = ArrayNth(engine->messageHandlers, i);
        if (handler->networkError != 0)
            handler->networkError(GS_UDP_NETWORK_ERROR, handler->userData);
    }
}
