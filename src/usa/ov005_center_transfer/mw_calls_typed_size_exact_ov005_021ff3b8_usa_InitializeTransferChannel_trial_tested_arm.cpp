/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenLink ov005_021ff3b8_usa_InitializeTransferChannel_v0
#define GetMpConfig target_0201eb90
#define gMpMgr target_021a2b34
#define IsChannelIdle target_0201dc28
#define AllocateSceneMemory target_02027ae0
#define FreeSceneMemory target_02027b5c
#define ShutDownMpSession target_0201db08
#define InitDefaultChannelConfig target_0201d7d0
#define SelectMpPacketDataSize target_0201d820
#define StoreWordPairAt4 target_0201d94c
#define AllocMpWmBuffers target_0201d954
#define RequestChannelTransitionIfIdle target_0201dba4
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
/* MpMgr from its ggid on (GetMpConfig). */
struct SessionSettings {
    int ggid;
    u8 field24, foundParentSlots, pad[2];   /* MpMgr.field24 ... */
    int perPeerSize;
    u8 reserved[9], dmaChannel;
};
/* gSaveManager.record.playerName */
#define gPlayerName target_021a2d5f
extern "C" {
extern u8 *gMpMgr;
extern u8 gPlayerName[];
int IsChannelIdle(u8 *);
SessionSettings *GetMpConfig(u8 *);
void AllocateSceneMemory(), FreeSceneMemory(), ShutDownMpSession(u8 *),
    InitDefaultChannelConfig(u8 *), SelectMpPacketDataSize(u8 *),
    StoreWordPairAt4(u8 *, void (*)(), void (*)()), AllocMpWmBuffers(u8 *),
    RequestChannelTransitionIfIdle(u8 *);
}
/* MpMgr.gameInfo, what a host's beacon says: the session key, then the name
 * the others see in their list. */
struct BeaconInfo {
    int sessionKey;
    u8 name[SAVE_NAME_BYTES];
};
#define GAME_INFO 0x1758

/* Opens the wireless link: once the hardware is off, sets up a session with
 * the GGID of the screen (one for the Wii, one for other DS systems), at most
 * one partner and the largest packets, turns the wireless on, and puts the
 * player's name in the beacon a host will send. Does nothing while the link is
 * open. */
extern "C" void OpenLink(CenterScene *scene) {
    unsigned i;
    if (scene->link->connected)
        return;
    u8 *session = gMpMgr;
    if (!IsChannelIdle(session))
        return;
    ShutDownMpSession(session);
    InitDefaultChannelConfig(session);
    int connection = scene->connection;
    if (connection == CENTER_CONNECTION_DS || connection == CENTER_CONNECTION_WFC)
        GetMpConfig(session)->ggid = CENTER_GGID_DS;
    else if (!connection)
        GetMpConfig(session)->ggid = CENTER_GGID_WII;
    GetMpConfig(session)->field24 = 1;
    GetMpConfig(session)->foundParentSlots = 3;
    GetMpConfig(session)->perPeerSize = 0;
    SelectMpPacketDataSize(session);
    GetMpConfig(session)->dmaChannel = 1;
    StoreWordPairAt4(session, AllocateSceneMemory, FreeSceneMemory);
    AllocMpWmBuffers(session);
    RequestChannelTransitionIfIdle(session);
    u8 *name = ((BeaconInfo *)(session + GAME_INFO))->name;
    int valid = 0;
    int nonzero = 0;
    if (name)
        nonzero = 1;
    if (nonzero)
        valid = 1;
    if (valid) {
        for (i = 0; i < SAVE_NAME_BYTES; i++)
            name[i] = gPlayerName[i];
    }
    scene->link->connected = 1;
}
