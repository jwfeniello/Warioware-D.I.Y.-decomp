/* GameSpy common: upkeep of the UDP engine, and XML tags. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsUdpEngineThink main_02054ae0_usa_m2c
#define gsUdpEngineShutdown main_02054b08_usa_m2c
#define gsUdpEngineGetLocalPort main_02054b48_usa_m2c
#define gsUdpEngineNoMoreMsgHandlers main_02054d1c_usa_m2c
#define gsXmlWriteOpenTag main_02055e04_usa_m2c
#define gsXmlWriteCloseTag main_02055e84_usa_m2c
#define gsXmlWriteUnicodeStringElement main_02055fc0_usa_m2c
#define gsiXmlUtilWriteChar target_02056340
#define gsUdpEngineGetEngine target_02053db0
#define gsiXmlUtilWriteString target_0205638c
#define ArrayFree target_0204f7b8
#define ArrayLength target_0204f800
#define gt2CloseSocket target_0206c62c
#define gt2Think target_0206c644
#define gsUnicodeStringLen target_02054e28
#define gsiXmlUtilWriteUnicodeString target_0205640c
/* NAMES END */
#include "wwdiy/gamespy.h"

void ArrayFree(GSArray *array);
int ArrayLength(GSArray *array);
void gt2CloseSocket(GTI2Socket *socket);
void gt2Think(GTI2Socket *socket);
GSUdpEngine *gsUdpEngineGetEngine(void);
int gsUnicodeStringLen(const unsigned short *text);
int gsiXmlUtilWriteChar(GSXmlWriter *writer, int character);
int gsiXmlUtilWriteString(GSXmlWriter *writer, const char *text);
int gsiXmlUtilWriteUnicodeString(GSXmlWriter *writer, const unsigned short *text);
int target_02055e04(GSXmlWriter *writer, const char *nameSpace, const char *tag);  /* gsXmlWriteOpenTag */
int target_02055e84(GSXmlWriter *writer, const char *nameSpace, const char *tag);  /* gsXmlWriteCloseTag */

/* Return value of the engine's functions while it is not running. */
#define ENGINE_NOT_INITIALIZED GS_UDP_NETWORK_ERROR

/* Receives and answers packets; to be called all the time. */
int gsUdpEngineThink(void)
{
    GSUdpEngine *engine = gsUdpEngineGetEngine();

    if (engine->initialized == 0)
        return ENGINE_NOT_INITIALIZED;
    gt2Think(engine->socket);
    return GS_UDP_NO_ERROR;
}

/* Closes the socket and forgets the peers and the message handlers. */
int gsUdpEngineShutdown(void)
{
    GSUdpEngine *engine = gsUdpEngineGetEngine();

    if (engine->initialized == 0)
        return ENGINE_NOT_INITIALIZED;
    gt2CloseSocket(engine->socket);
    ArrayFree(engine->messageHandlers);
    ArrayFree(engine->remotePeers);
    engine->initialized = 0;
    return GS_UDP_NO_ERROR;
}

unsigned short gsUdpEngineGetLocalPort(void)
{
    GSUdpEngine *engine = gsUdpEngineGetEngine();

    if (engine->initialized != 0)
        return engine->localPort;
    return 0;
}

/* Whether no part of the SDK uses the engine any more. */
int gsUdpEngineNoMoreMsgHandlers(void)
{
    GSUdpEngine *engine = gsUdpEngineGetEngine();

    if (engine->initialized == 0)
        return 1;
    if (ArrayLength(engine->messageHandlers) == 0)
        return 1;
    return 0;
}

/* Writes "<nameSpace:tag>". Like all of the writer's functions it returns 0
 * if the text cannot grow. */
int gsXmlWriteOpenTag(GSXmlWriter *writer, const char *nameSpace, const char *tag)
{
    if (gsiXmlUtilWriteChar(writer, '<') == 0 ||
        gsiXmlUtilWriteString(writer, nameSpace) == 0 ||
        gsiXmlUtilWriteChar(writer, ':') == 0 ||
        gsiXmlUtilWriteString(writer, tag) == 0 ||
        gsiXmlUtilWriteChar(writer, '>') == 0)
        return 0;
    return 1;
}

/* Writes "</nameSpace:tag>". */
int gsXmlWriteCloseTag(GSXmlWriter *writer, const char *nameSpace, const char *tag)
{
    if (gsiXmlUtilWriteChar(writer, '<') == 0 ||
        gsiXmlUtilWriteChar(writer, '/') == 0 ||
        gsiXmlUtilWriteString(writer, nameSpace) == 0 ||
        gsiXmlUtilWriteChar(writer, ':') == 0 ||
        gsiXmlUtilWriteString(writer, tag) == 0 ||
        gsiXmlUtilWriteChar(writer, '>') == 0)
        return 0;
    return 1;
}

/* Writes a 16 bit text as one element; 0 if it holds a character that XML
 * does not allow. */
int gsXmlWriteUnicodeStringElement(GSXmlWriter *writer, const char *nameSpace,
                                   const char *tag, const unsigned short *text)
{
    int length = gsUnicodeStringLen(text);
    int i;

    for (i = 0; i < length; i++) {
        if (text[i] < 0x20) {
            if (text[i] != '\t' && text[i] != '\n' && text[i] != '\r')
                return 0;
        } else if (text[i] > 0xD7FF && text[i] < 0xE000) {
            return 0;
        } else if (text[i] > 0xFFFD) {
            return 0;
        }
    }
    if (target_02055e04(writer, nameSpace, tag) == 0 ||
        gsiXmlUtilWriteUnicodeString(writer, text) == 0 ||
        target_02055e84(writer, nameSpace, tag) == 0)
        return 0;
    return 1;
}
