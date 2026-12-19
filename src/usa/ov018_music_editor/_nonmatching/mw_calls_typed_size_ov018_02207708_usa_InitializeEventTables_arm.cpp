/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov018_02207708 ov018_02207708_usa_InitializeEventTables
#define gNoCallback target_020bfc00
/* NAMES END */
#include "generated/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" {
extern Callback gNoCallback[];
extern Callback target_0220c3dc[];
extern Callback target_0220c574[];
extern Callback target_0220c634[];
extern Callback target_0220c774[];
extern Callback target_0220c8f4[];
}

/* Static initializer of the overlay: stores the handlers of the song
 * generator's buttons in their layout records, from the generator's handler
 * table. */
extern "C" void __sinit_ov018_02207708() {
  target_0220c574[3] = gNoCallback[0];
  target_0220c634[3] = target_0220c3dc[22];
  target_0220c634[11] = target_0220c3dc[32];
  target_0220c774[3] = target_0220c3dc[5];
  target_0220c774[11] = target_0220c3dc[2];
  target_0220c774[19] = target_0220c3dc[13];
  target_0220c8f4[3] = target_0220c3dc[3];
  target_0220c8f4[11] = target_0220c3dc[6];
  target_0220c8f4[19] = target_0220c3dc[1];
  target_0220c8f4[27] = target_0220c3dc[21];
  target_0220c8f4[35] = target_0220c3dc[8];
  target_0220c8f4[43] = target_0220c3dc[24];
}