/* Routines of src/usa/main/wifi that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_WIFI_H
#define WWDIY_DECLS_MAIN_WIFI_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
void TransferAssertFailed(int line); /* 0x02020b8c */

u8 IsTransferIdleState(...); /* 0x02022f04 */
void ClearTransferError(...); /* 0x02023970 */
u32 SetFriendAt(...); /* 0x02024db4 */
void DeleteFriendAt(...); /* 0x02024eac */
void StartUpdateRecord(...); /* 0x020258d0 */
void StartDownload(...); /* 0x02025bb8 */
void *GetTransferWorkerHolder(void); /* 0x020263a8 */
int GetTransferHolder(void); /* 0x020263b8 */ /* the Wi-Fi worker */
int Transfer_IsUserDataDirty(int worker); /* 0x02026428 */
int Transfer_HasError(int worker); /* 0x020264ac */
int Transfer_HasReportedError(int worker); /* 0x020264d8 */
int Transfer_GetErrorState(int worker); /* 0x02026504 */
int Transfer_IsFriendRegistered(int holder, unsigned index); /* 0x02026624 */
int Transfer_RequestOperationCEnabled(int holder, int enable); /* 0x020267d0 */

#ifdef __cplusplus
}
#endif

#endif
