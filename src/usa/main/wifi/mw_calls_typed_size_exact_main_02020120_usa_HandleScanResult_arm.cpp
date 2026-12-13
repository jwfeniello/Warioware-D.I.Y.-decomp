/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleScanResult main_02020120_usa_HandleScanResult
#define IsMatchingScanResult target_0201f390
#define memcmp target_020a8d1c
#define MpAssertFailed target_0201856c
#define RaiseMpError target_0201ef74
#define FailMpStep target_0201ef1c
#define CompleteMpStep target_0201eef0
#define DC_InvalidateRange target_02093df0
#define DC_WaitWriteBufferEmpty target_02093e4c
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
#include "wwdiy/transfer_worker.h"

/* Fields of the wireless session object CMpMgr (MpMgr in
 * wwdiy/multiplayer.h, which does not name them yet). */
#define CHANNEL_MAX_PARENTS(c) ((c)[0x25])              /* entries in the parent list */
#define CHANNEL_SCAN_BSS(c) (*(u8 **)((c) + 0x1c30))     /* WMBssDesc the scan fills, 0xC0 bytes */
#define CHANNEL_GAME_KEY(c) (*(u32 *)((c) + 0x1754))     /* compared with the parent's userGameInfo0 */
#define CHANNEL_SCANNING(c) ((c)[0x23c1])
/* The list of parents found: 0xC4-byte entries from +0x1FA4, each a copy of
 * the parent's WMBssDesc and a halfword "in use" flag at +0xC0. */
#define CHANNEL_PARENT(c, i) ((c) + 0x1fa4 + (i) * 0xc4)
#define PARENT_IN_USE(p) (*(u16 *)((p) + 0xc0))
#define BSS_DESC_SIZE 0xc0
#define BSS_BSSID(p) ((p) + 4)                          /* WMBssDesc.bssid */

#define CHANNEL_STATE_ERROR 5
#define CHANNEL_EVENT_SCAN 4

extern "C" void RaiseMpError(u8 *, int);
extern "C" void FailMpStep(u8 *, int);
extern "C" void CompleteMpStep(u8 *, int);
extern "C" void DC_InvalidateRange(void *, u32);
extern "C" void DC_WaitWriteBufferEmpty(void);
extern "C" int IsMatchingScanResult(u8 *, u8 *, u32);
extern "C" int memcmp(const void *, const void *, u32);
extern "C" void MemCopyAsm(const void *, void *, u32);
extern "C" void MpAssertFailed(int);

/* WM_StartScan callback of the wireless channel. On an error the channel
 * goes to its error state. When a parent of this game is found (the game
 * info passes IsMatchingScanResult) it is added to the parent list, or its
 * entry refreshed; a parent that no longer accepts children, is a download
 * play parent, or has another game key is removed from the list. Any state
 * other than PARENT_FOUND / PARENT_NOT_FOUND stops (MpAssertFailed never
 * returns; it is passed the line number). */
extern "C" void HandleScanResult(u8 *channel, TransferWmScanResult *result)
{
    int otherGame = 0;
    int found; u8 *bss; int i; u8 *parent; int count;
    u16 status = result->errcode;
    CHANNEL_SCANNING(channel) = 0;
    if (status != TRANSFER_WM_ERROR_SUCCESS) {
        RaiseMpError(channel, CHANNEL_STATE_ERROR);
        FailMpStep(channel, CHANNEL_EVENT_SCAN);
        return;
    }
    switch (result->state) {
    case TRANSFER_WM_STATE_PARENT_NOT_FOUND:
        break;
    case TRANSFER_WM_STATE_PARENT_FOUND:
        DC_InvalidateRange(CHANNEL_SCAN_BSS(channel), BSS_DESC_SIZE);
        DC_WaitWriteBufferEmpty();
        if (IsMatchingScanResult(channel, (u8 *)&result->magicNumber, result->gameInfoLength)) {
            if (result->userGameInfo0 != CHANNEL_GAME_KEY(channel)) otherGame = 1;
            if ((result->attribute & (TRANSFER_WM_ATTR_ENTRY | TRANSFER_WM_ATTR_MB)) != TRANSFER_WM_ATTR_ENTRY
                || otherGame) {
                /* Drop the parent from the list. */
                i = 0;
                bss = CHANNEL_SCAN_BSS(channel);
                count = CHANNEL_MAX_PARENTS(channel);
                for (; i < count; i++) {
                    parent = CHANNEL_PARENT(channel, i);
                    if (PARENT_IN_USE(parent) != 0 && memcmp(BSS_BSSID(bss), BSS_BSSID(parent), 6) == 0) {
                        PARENT_IN_USE(parent) = 0;
                        break;
                    }
                }
            } else {
                /* Refresh its entry, or take the first free one. */
                bss = CHANNEL_SCAN_BSS(channel);
                found = -1;
                i = 0;
                count = CHANNEL_MAX_PARENTS(channel);
                for (; i < count; i++) {
                    parent = CHANNEL_PARENT(channel, i);
                    if (PARENT_IN_USE(parent) != 0) {
                        if (memcmp(BSS_BSSID(bss), BSS_BSSID(parent), 6) == 0) { found = i; break; }
                    } else if (found == -1) {
                        found = i;
                    }
                }
                if (found != -1) {
                    parent = CHANNEL_PARENT(channel, found);
                    MemCopyAsm(bss, parent, BSS_DESC_SIZE);
                    PARENT_IN_USE(parent) = 1;
                }
            }
        }
        break;
    default:
        MpAssertFailed(0x239e);
        break;
    }
    CompleteMpStep(channel, CHANNEL_EVENT_SCAN);
}
