/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MpStepStartScan main_0201f840_usa_table_scans
#define RaiseMpError target_0201ef74
#define WM_StartScan target_0209f268
#define MpAssertFailed target_0201856c
#define Wireless_HandleScanResult target_02020104
#define WM_GetDispersionScanPeriod target_0209ebfc
#define IsMpScanning target_0201ef4c
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

/* target_0209eabc (0x0209eabc) is WM_GetAllowedChannel (rename
 * proposed). */
s32 target_0209eabc(void);
s32 WM_StartScan(void (*callback)(void *), MpScanParam *);
u16 WM_GetDispersionScanPeriod(void);
u8 IsMpScanning(MpMgr *);
void MpAssertFailed(s32);
void RaiseMpError(MpMgr *, s32);
void Wireless_HandleScanResult(void *);

#define WM_GET_ALLOWED_CHANNEL_BEFORE_INIT 0x8000
#define WM_ERRCODE_OPERATING 2

/* Step handler for SCANNING -> SCANNING (also called on entering
 * SCANNING): scans the next allowed channel after the last one (1-16,
 * wrapping) with WM_StartScan, results going to
 * Wireless_HandleScanResult. Returns 1 while the scan runs (scanning is
 * set), 2 after raising MP_ERROR_FATAL (no channel allowed) or
 * MP_ERROR_WM_FAILED. A scan must not be running already (assertion). */
s32 MpStepStartScan(MpMgr *session) {
  s32 allowed;
  MpScanParam *param;

  if (IsMpScanning(session) != 0) {
    MpAssertFailed(0x1F47);
  }
  allowed = target_0209eabc();
  if (allowed == WM_GET_ALLOWED_CHANNEL_BEFORE_INIT) {
    MpAssertFailed(0x1F55);
    RaiseMpError(session, MP_ERROR_FATAL);
    return 2;
  }
  if (allowed == 0) {
    RaiseMpError(session, MP_ERROR_FATAL);
    return 2;
  }
  {
    do {
      session->scanParam->channel += 1;
      if ((u32)session->scanParam->channel > 0x10U) {
        session->scanParam->channel = 1;
      }
      param = session->scanParam;
    } while (!(allowed & (1 << (param->channel - 1))));
    param->maxChannelTime = WM_GetDispersionScanPeriod();
    session->scanParam->scanBuffer = session->scanBuffer;
    session->scanning = 1;
    if (WM_StartScan(Wireless_HandleScanResult, session->scanParam) == WM_ERRCODE_OPERATING) {
      return 1;
    }
    session->scanning = 0;
    RaiseMpError(session, MP_ERROR_WM_FAILED);
    return 2;
  }
}
