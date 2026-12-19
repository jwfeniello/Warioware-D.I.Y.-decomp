/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GPRecvBuddyMessageCallback ov030_02217e68_usa_RecvBuddyMessage
#define strlen target_020ab40c
#define str_GPCM_02250824 target_02250824
#define RecvBuddyMessage_data_0225082c target_0225082c
#define gDwcControl target_02252874
#define memcmp target_020a8d1c
#define strchr target_020ab6b8
#define strncpy target_020ab4f0
#define strtoul target_020acf44
#define DWCi_MatchGPRecvBuddyMsgCallback target_0221be18
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern char str_GPCM_02250824[], RecvBuddyMessage_data_0225082c[];     /* "GPCM", "MAT" */
extern DwcControl *gDwcControl;
unsigned strlen(const char *);
int memcmp(const char *, const char *, unsigned);
char *strchr(char *, int);
char *strncpy(char *, const char *, unsigned);
long strtoul(char *, char **, int);
void DWCi_MatchGPRecvBuddyMsgCallback(void *, int, char *);
}

struct GpBuddyMessage {
  int profileId;
  unsigned date;
  char *message;
};

/* Takes a buddy message "GPCM3vMAT...": a matchmaking command of version 3.
 * It is handed on while matching, or in a game that others can join. */
extern "C" void DWCi_GPRecvBuddyMessageCallback(void *connection, GpBuddyMessage *notice) {
  char version[12] = {0};
  char *p = notice->message;
  if (memcmp(p, str_GPCM_02250824, strlen(str_GPCM_02250824)))
    return;
  p += strlen(str_GPCM_02250824);
  unsigned length = strchr(p, 'v') - p;
  strncpy(version, p, length);
  if (length > 10)
    return;
  if (strtoul(version, 0, 10) != 3)
    return;
  p += length + 1;
  if (memcmp(p, RecvBuddyMessage_data_0225082c, strlen(RecvBuddyMessage_data_0225082c)))
    return;
  int state = gDwcControl->state;
  if (state != DWC_STATE_MATCHING &&
      (state != DWC_STATE_CONNECTED ||
       (((volatile DwcControl *)gDwcControl)->match.matchType != MATCH_TYPE_SC_SERVER &&
        ((volatile DwcControl *)gDwcControl)->match.matchType != MATCH_TYPE_SC_CLIENT)))
    return;
  DWCi_MatchGPRecvBuddyMsgCallback(connection, notice->profileId, p + strlen(RecvBuddyMessage_data_0225082c));
}
