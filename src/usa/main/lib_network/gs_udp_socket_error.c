/* GameSpy common: failure of the UDP engine's socket. */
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
