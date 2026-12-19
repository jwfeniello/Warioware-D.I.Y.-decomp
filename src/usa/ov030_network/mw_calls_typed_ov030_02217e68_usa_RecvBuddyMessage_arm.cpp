/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecvBuddyMessage ov030_02217e68_usa_RecvBuddyMessage
#define Strlen_020ab40c target_020ab40c
#define str_GPCM_02250824 target_02250824
#define RecvBuddyMessage_data_0225082c target_0225082c
#define memcmp target_020a8d1c
#define strchr target_020ab6b8
#define strncpy target_020ab4f0
#define strtoul target_020acf44
#define DWCi_MatchGPRecvBuddyMsgCallback target_0221be18
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern char str_GPCM_02250824[], RecvBuddyMessage_data_0225082c[];
extern u8 *target_02252874;
unsigned Strlen_020ab40c(const char *);
int memcmp(const char *, const char *, unsigned);
char *strchr(char *, int);
char *strncpy(char *, const char *, unsigned);
long strtoul(char *, char **, int);
void DWCi_MatchGPRecvBuddyMsgCallback(void *, int, char *);
}
extern "C" void RecvBuddyMessage(void *conn, u8 *msg) {
  char version[12] = {0};
  char *p = *(char **)(msg + 8);
  if (memcmp(p, str_GPCM_02250824, Strlen_020ab40c(str_GPCM_02250824)))
    return;
  p += Strlen_020ab40c(str_GPCM_02250824);
  unsigned n = strchr(p, 'v') - p;
  strncpy(version, p, n);
  if (n > 10)
    return;
  if (strtoul(version, 0, 10) != 3)
    return;
  p += n + 1;
  if (memcmp(p, RecvBuddyMessage_data_0225082c, Strlen_020ab40c(RecvBuddyMessage_data_0225082c)))
    return;
  int state = *(int *)(target_02252874 + 0x24);
  if (state != 5 &&
      (state != 6 || (*(volatile u8 *)(target_02252874 + 0x38d) != 2 &&
                      *(volatile u8 *)(target_02252874 + 0x38d) != 3)))
    return;
  DWCi_MatchGPRecvBuddyMsgCallback(conn, *(int *)msg, p + Strlen_020ab40c(RecvBuddyMessage_data_0225082c));
}
