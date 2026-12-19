/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_GetFriendStatusData ov030_02218e7c_usa_m2c_records_interproc_sweep_sp2p4_natural
#define strtoul target_020acf44
#define DWC_GetCommonValueString target_02216d20
#define gScMaxKey target_02250834
#define gScCountKey target_02250838
#define DWCi_GetFriendBuddyStatus target_02219f50
#define strcpy target_020ab428
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern char gScMaxKey[];       /* "SCM" */
extern char gScCountKey[];     /* "SCN" */
s32 strtoul(u8 *, u32 *, s32);
s32 DWCi_GetFriendBuddyStatus(DwcFriendData *, GpBuddyStatus *);
u32 DWC_GetCommonValueString(char *, u8 *, char *, s32);
void strcpy(char *, char *);

/* What a friend is doing (FRIEND_STATUS_*); if others can join his game also
 * how many players it takes and has, and the string that his game set. Any
 * of the outputs may be left out. */
u8 DWC_GetFriendStatusData(DwcFriendData *friendData, u8 *maxPlayers, u8 *players, char *statusString) {
    GpBuddyStatus status;
    u8 value;                  /* the start of a short string */

    if (DWCi_GetFriendBuddyStatus(friendData, &status) != 0) {
        if (status.status == FRIEND_STATUS_MATCH_SC_SERVER) {
            if (maxPlayers != NULL) {
                if ((s32) DWC_GetCommonValueString(gScMaxKey, &value, status.statusString, '/') <= 0) {
                    *maxPlayers = 0;
                } else {
                    *maxPlayers = (u8) strtoul(&value, NULL, 0xA);
                }
            }
            if (players != NULL) {
                if ((s32) DWC_GetCommonValueString(gScCountKey, &value, status.statusString, '/') <= 0) {
                    *players = 0;
                } else {
                    *players = (u8) strtoul(&value, NULL, 0xA);
                }
            }
        } else {
            if (maxPlayers != NULL) {
                *maxPlayers = 0;
            }
            if (players != NULL) {
                *players = 0;
            }
        }
        if (statusString != NULL) {
            strcpy(statusString, status.locationString);
        }
        return (u8) status.status;
    }
    if (maxPlayers != NULL) {
        *maxPlayers = 0;
    }
    if (players != NULL) {
        *players = 0;
    }
    return 0U;
}
