/* Routines of src/usa/main/lib_network that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_LIB_NETWORK_H
#define WWDIY_DECLS_MAIN_LIB_NETWORK_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
void nonport_closesocket(int socket); /* 0x02050014 */
int nonport_sendto(int socket, const void *data, int length, int flags, const void *address, int addressLength); /* 0x02050140 */
int GSISocketSelect(int socket, int *canRead, int *canWrite, int *hasError); /* 0x02050204 */
void gsiEnterCriticalSection(void *lock); /* 0x0205052c */
void gsiLeaveCriticalSection(void *lock); /* 0x02050538 */
unsigned int current_time(void); /* 0x02050664 */
void *gsimalloc(unsigned int size); /* 0x020511fc */
void gsifree(void *memory); /* 0x0205122c */

int gsXmlWriteStringElement(void *, const char *, const char *, char *); /* 0x02055f18 */
int gsXmlWriteIntElement(void *, const char *, const char *, int); /* 0x020560a0 */

int gpSetCallback(void *, int, void *, int); /* 0x0205d4f0 */

void CloseStatsConnection(); /* 0x0206a830 */ /* closes it */

int CPS_CalmDown(void); /* 0x0207b2a8 */

void CPS_SocUnRegister(); /* 0x0207df4c */ /* ends the socket's use by this thread */
void CPS_SocBind(int, int, int); /* 0x0207df90 */
void CPS_SocUse(); /* 0x0207dff0 */
void CPS_SocRelease(); /* 0x0207e024 */
void CPS_TcpShutdown(); /* 0x0207e1bc */
void CPS_TcpClose(); /* 0x0207e1f8 */
void CPS_SocConsume(unsigned); /* 0x0207e444 */

int WCM_StartupAsync(void *, void *); /* 0x02084c60 */
int WCM_GetPhase(); /* 0x020856c0 */
u8 *WCM_GetApMacAddress(); /* 0x020871c0 */
u8 *WCM_GetApEssid(u16 *); /* 0x02087204 */
int NNS_FndCreateExpHeapEx(unsigned int start, unsigned int size, int options); /* 0x02087e84 */
void NNS_FndDestroyFrmHeap(void *heap); /* 0x020880d0 */
void NNS_G2dFontInitAuto(void *, u32); /* 0x02089fc4 */
// (font, spacing, text): the width of the text in pixels.
int NNSi_G2dFontGetTextWidth(void *, int, const char *); /* 0x0208a1cc */

#ifdef __cplusplus
}
#endif

#endif
