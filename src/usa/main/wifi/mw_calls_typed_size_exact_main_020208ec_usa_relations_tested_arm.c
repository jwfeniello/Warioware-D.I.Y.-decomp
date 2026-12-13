/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelGameInfo main_020208ec_usa_relations_v0
#define WM_SetGameInfo target_020a0924
#define RaiseMpError target_0201ef74
#define Wireless_HandleChannelReplyFlags target_0201ff44
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

#define GAME_INFO_SIZE 0x70
#define WM_ERRCODE_OPERATING 2        /* the request was accepted */
#define CHANNEL_STATE_ERROR 5

/* The wireless session object CMpMgr (MpMgr in wwdiy/multiplayer.h), as
 * far as this routine uses it. */
struct WirelessChannel {
    u8 pad0[0x20];
    s32 ggid;                          /* 0x20 */
    u8 pad24[0x1A5C - 0x24];
    u8 *gameInfoSource;                /* 0x1A5C its halfword at +0xC is the TGID */
    u8 pad1A60;
    u8 acceptingChildren;              /* 0x1A61 */
    u8 entryChanged;                   /* 0x1A62 the entry flag changed */
    u8 pad1A63;
    u8 gameInfo[GAME_INFO_SIZE];       /* 0x1A64 the buffer handed to WM_SetGameInfo */
    u8 stagedGameInfo[GAME_INFO_SIZE]; /* 0x1AD4 */
    u8 stagedChanged;                  /* 0x1B44 new game info waits in stagedGameInfo */
    u8 setInProgress;                  /* 0x1B45 a WM_SetGameInfo call is under way */
    u8 setDone;                        /* 0x1B46 its callback came back */
    u8 setAgain;                       /* 0x1B47 send once more when it is done */
};
s32 WM_SetGameInfo(s32, s32 *, u32, s32, u16, u8);
void RaiseMpError(struct WirelessChannel *, s32);
void Wireless_HandleChannelReplyFlags(void *);
void MemCopyAsm(void *, u32, u32);

/* Sends the channel's beacon game info with WM_SetGameInfo when it has
 * changed, one call at a time: copies the staged info in if new, sets the
 * entry attribute bit from the channel's flag, and passes the GGID and
 * TGID. A refused call puts the channel in its error state. */
void UpdateChannelGameInfo(struct WirelessChannel *channel) {
    u8 attribute;
    u16 tgid;
    u8 flags;
    u8 staged;

    if ((channel->setInProgress != 0) && (channel->setDone != 0)) {
        channel->setInProgress = 0;
        if (channel->setAgain != 0) {
            channel->stagedChanged = 1;
            channel->entryChanged = 1;
        }
    }
    if (channel->setInProgress == 0) {
        staged = channel->stagedChanged;
        if ((staged == 0) && (channel->entryChanged == 0)) {
            return;
        }
        flags = 0;
        if (0 != staged) {
            MemCopyAsm(channel->stagedGameInfo, (u32) channel->gameInfo, GAME_INFO_SIZE);
        }
        if (channel->acceptingChildren != 0) {
            flags |= 1; /* WM_ATTR_FLAG_ENTRY */
        }
        channel->setInProgress = 1;
        channel->setDone = 0;
        channel->setAgain = 0;
        tgid = *(u16 *)(channel->gameInfoSource + 0xC);
        attribute = flags;
        if (WM_SetGameInfo((s32) Wireless_HandleChannelReplyFlags, (s32 *) channel->gameInfo, GAME_INFO_SIZE, channel->ggid, tgid, attribute) == WM_ERRCODE_OPERATING) {
            channel->stagedChanged = 0;
            channel->entryChanged = 0;
            return;
        }
        RaiseMpError(channel, CHANNEL_STATE_ERROR);
        channel->setInProgress = 0;
    }
}
