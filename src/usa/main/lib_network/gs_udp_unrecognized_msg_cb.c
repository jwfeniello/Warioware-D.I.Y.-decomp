/* GameSpy common: packets on the UDP engine's socket that are not gt2's. */
#include "wwdiy/gamespy.h"

GSUdpEngine *gsUdpEngineGetEngine(void);

/* Passes such a packet to the app; returns 1 if the app used it. */
int gsUdpUnrecognizedMsgCB(GTI2Socket *socket, unsigned int ip, int port,
                           char *message, int length)
{
    GSUdpEngine *engine = gsUdpEngineGetEngine();

    if (engine->unknownMessage != 0)
        return engine->unknownMessage(ip, port, message, length, engine->userData)
                   ? 1
                   : 0;
    return 0;
}
