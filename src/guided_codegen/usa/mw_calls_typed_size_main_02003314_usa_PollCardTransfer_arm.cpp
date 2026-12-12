/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PollCardTransfer main_02003314_usa_PollCardTransfer
#define SendCardCommand8B target_020030b4
#define WaitCardReadStatus target_02003274
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_020c94a8[];
int SendCardCommand8B(int), WaitCardReadStatus(int);
}

extern "C" int PollCardTransfer() {
  switch (target_020c94a8[15]) {
  case 0:
    return 1;
  case 1:
    if (!SendCardCommand8B(target_020c94a8[17]))
      return 0;
    break;
  default:
    return 0;
  }
  target_020c94a8[15] = 0;
  return WaitCardReadStatus(-1);
}
