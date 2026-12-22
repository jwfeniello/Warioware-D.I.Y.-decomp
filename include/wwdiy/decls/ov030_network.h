/* Routines and globals of ov030_network that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV030_NETWORK_H
#define WWDIY_DECLS_OV030_NETWORK_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern char str_FREE_buf_buffer[]; /* 0x0224f604 */

extern u8 gAossPeerMac[]; /* 0x02253f08 */
extern s32 gAtermEvents[]; /* 0x022541b4 */
extern volatile u8 gDwcUtilCommentShown; /* 0x0225566c */
extern void *gDwcUtilHeadline; /* 0x022556b4 */
extern void *gDwcUtilMessageFile; /* 0x022556f8 */

/* Routines, by address. */
int DWC_AC_Destroy(void); /* 0x0220c66c */
void *DWCi_AC_GetMemPtr(int); /* 0x0220c9b8 */
int DWCi_AC_GetPhase(); /* 0x0220ca70 */
u8 DWCi_AC_MakeSearchList(s32 kind); /* 0x0220dae0 */
s8 DWCi_AC_GetStealthChannel(u8 index); /* 0x0220e0bc */
void SearchChannelAsync(void *bssid, void *ssid, int channel, int options); /* 0x0220e770 */

int DWCi_IsError(); /* 0x02215b50 */
void DWCi_SetError(int, int); /* 0x02215b6c */
void DWC_Free(int, void *, int); /* 0x02215c0c */
void DWCi_SetState(int state); /* 0x02217b48 */
int dwc_main_DWCi_HandleGPError(int); /* 0x02217bc8 */
void *DWCi_GetUserData(); /* 0x02218530 */
void DWCi_StopLogin(int, int); /* 0x0221854c */
s32 DWCi_GetFriendListIndex(s32); /* 0x02219704 */
void DWCi_EndUpdateServers(); /* 0x02219c7c */

int DWCs_GetSendState(int aid); /* 0x02222310 */
int DWCs_GetOutgoingBufferFreeSize(int aid); /* 0x0222272c */

void keyboard10_disp(int row, int y); /* 0x0222d038 */

void scenesetaossbutton_button(void); /* 0x02231b0c */
void scenesetaossbutton_endScene(void); /* 0x02231b58 */

void scenesetrakubutton1_endScene(void); /* 0x0223808c */
void DWCUtilApSearch_DisableButtons(void); /* 0x02238ce8 */

void scenesetusbready1_endScene(void); /* 0x0223b494 */

#ifdef __cplusplus
}
#endif

#endif
