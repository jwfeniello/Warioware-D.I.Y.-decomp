/* Routines of src/usa/main/wireless that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_WIRELESS_H
#define WWDIY_DECLS_MAIN_WIRELESS_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
/* The entry `age` steps back from the newest of a ring (0 the newest). */
u8 *GetRingBufferEntry(void *ring, unsigned age); /* 0x02018080 */
void StartMicInputSampling(u8 *mic); /* 0x020183a4 */
void StopMicInputSampling(u8 *mic); /* 0x020183dc */
/* MpAssertFailed (0x0201856c) is the multiplayer code's assertion failure:
 * it takes the source line and never returns. */
void MpAssertFailed(int line); /* 0x0201856c */
void ResetMpHandle(void *handle); /* 0x020186dc */
/* asserts that the handle's busy state (REGISTERED or ACTIVE) is `busy` */
void AssertMpHandleBusy(void *handle, int busy); /* 0x02018744 */
u16 ByteSwap16(u16 value); /* 0x02019234 */

void *GetMpSRMgr(unsigned char *session); /* 0x0201d91c */ /* the send/receive manager */
int AreMpBuffersAllocated(unsigned char *session); /* 0x0201daf4 */
void ShutDownMpSession(unsigned char *session); /* 0x0201db08 */
int IsMpSessionOff(unsigned char *session); /* 0x0201dc28 */
unsigned char StartMpChildSearch(void *manager, int kind); /* 0x0201de8c */
int ChooseMpParent(void *manager, unsigned int parent); /* 0x0201dffc */

#ifdef __cplusplus
}
#endif

#endif
