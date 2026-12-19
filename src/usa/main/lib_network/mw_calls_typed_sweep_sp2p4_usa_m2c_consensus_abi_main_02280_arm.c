/* GameSpy common: packets on the UDP engine's socket that are not gt2's. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsUdpUnrecognizedMsgCB main_020543c4_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define gsUdpEngineGetEngine target_02053db0
/* NAMES END */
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
