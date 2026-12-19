/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteMpStep main_0201eef0_usa_m2c
#define DoMpPacketsFit main_0201f358_usa_m2c
#define IsMpBeaconOfGame main_0201f390_usa_m2c
#define IsMpAidConnected main_0201f214_usa_m2c
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* A WM callback reports that the step to `state` was made (MP_ANY_STEP: the
 * step under way); UpdateMpSession then takes the new state. */
void CompleteMpStep(MpMgr *session, int state)
{
    if (session->stepBusy == 0) {
        return;
    }
    if (state != MP_ANY_STEP && state != session->stateQueue[0]) {
        return;
    }
    session->stepDone = 1;
}

/* Whether one exchange of data fits the time WM allows for it: a packet of
 * `parentSize` bytes from the parent and one of `childSize` bytes from each
 * of `children`. The numbers are times in microseconds (4 for a byte), the
 * limit is 5600. */
int DoMpPacketsFit(int parentSize, int childSize, int children)
{
    if (children * ((childSize + 0x20) * 4 + 0x70) + ((parentSize + 0x26) * 4 + 0x14A) <= 5600) {
        return 1;
    }
    return 0;
}

/* The start of the game info in a beacon (WMGameInfo). */
typedef struct MpBeaconInfo {
    unsigned short magicNumber;              /* 1 for a DS game */
    unsigned char version;
    unsigned char platform;
    unsigned ggid;                           /* 0x04 which game it is */
} MpBeaconInfo;
#define MP_BEACON_HEADER_SIZE 0x10

/* Child: whether a beacon is from a DS that runs the same game. */
int IsMpBeaconOfGame(MpMgr *session, const MpBeaconInfo *info, unsigned length)
{
    int valid;

    if (length >= MP_BEACON_HEADER_SIZE && info->magicNumber == 1) {
        valid = 1;
    } else {
        valid = 0;
    }
    if (valid == 0 || info->ggid != session->ggid) {
        return 0;
    }
    return 1;
}

/* Whether system `aid` is connected, as of this frame (the events of the
 * wireless callbacks are taken over once a frame). */
unsigned char IsMpAidConnected(MpMgr *session, unsigned aid)
{
    if (aid >= MP_MAX_PEERS) {
        MpAssertFailed(0x1C6C);
    }
    return session->connections[aid].field0;
}
