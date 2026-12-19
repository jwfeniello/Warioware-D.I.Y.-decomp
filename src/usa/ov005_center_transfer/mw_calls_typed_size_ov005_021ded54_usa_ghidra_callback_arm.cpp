/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCenterWork ov005_021ded54_usa_ghidra_callback
#define MI_CpuFill8 target_0209561c_a3
/* NAMES END */
#include "wwdiy/center.h"
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" void MI_CpuFill8(void *destination, int value, unsigned size);

/* The start of CenterWork whose callbacks have their C++ type: clearing
 * one compiles to a copy of the null member pointer. */
struct WorkStart {
  unsigned char flags[4];
  int mode;                      /* what StartWifiDialogue asked for: 0 connect, 1 and 2 disconnect */
  int lastMode;
  Callback onDone;
  Callback onFailed;
};

/* Constructor of CenterWork, the 0x15DCC bytes of downloaded data behind
 * gCenterWork (CreateCenterNetwork): no friends, nothing loaded, the date
 * 2000-01-01. */
extern "C" void *ConstructCenterWork(CenterWork *work)
{
  int i;
  int next;
  work->failed = '\0';
  work->ownCrateChecked = '\0';
  work->friendCratesChecked = '\0';
  ((WorkStart *)work)->mode = 3;
  ((WorkStart *)work)->lastMode = 3;
  ((WorkStart *)work)->onDone = 0;
  ((WorkStart *)work)->onFailed = 0;
  *(int *)&((unsigned char *)work)[0x744] = 0;
  *(int *)&((unsigned char *)work)[0x748] = 0;
  *(int *)&((unsigned char *)work)[0x74C] = 0;
  *(int *)&((unsigned char *)work)[0x750] = 0;
  MI_CpuFill8(work->userData, 0, 0x40);          /* DWCUserData */
  MI_CpuFill8(work->userData + 0x40, 0, 0xc);
  MI_CpuFill8(work->userData + 0x4c, 0, 0xc);
  MI_CpuFill8(work->friends, 0, sizeof(work->friends));
  i = 0;
  do {
    work->friendNames[i][0] = '\0';
    work->friendFlag1[i] = '\0';
    work->friendMutual[i] = '\0';
    next = i + 1;
    work->friendValid[i] = '\0';
    i = next;
  } while (next < CENTER_FRIENDS);
  work->pad730[0] = '\0';
  work->year = 0;
  work->month = 1;
  work->day = 1;
  work->hour = 0;
  work->minute = 0;
  work->second = 0;
  return work;
}
