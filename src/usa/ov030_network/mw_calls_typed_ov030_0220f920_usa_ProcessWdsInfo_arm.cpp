/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_ProcessGetWDSInfo ov030_0220f920_usa_ProcessWdsInfo
#define gWdsScan target_02252738
#define MI_CpuCopy8 target_020956d8
#define WDS_End target_0220f630
#define OS_GetTick target_02094654
#define WDS_Initialize_CB target_0220fd04
#define WDS_StartScan_CB target_0220fd18
#define WDS_EndScan_CB target_0220fd2c
#define WDS_End_CB target_0220fd40
#define WDS_Error_End_CB target_0220fd54
#define WDS_Initialize target_0220f598
#define WDS_StartScan target_0220f670
#define WDS_EndScan target_0220f738
#define WDS_GetApInfoAll target_0220f80c
#define WDS_IsValidSpotInfo target_0220fcd0
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern WdsScan gWdsScan;
extern char WDS_Initialize_CB[], WDS_StartScan_CB[], WDS_EndScan_CB[],
    WDS_End_CB[], WDS_Error_End_CB[];
int WDS_Initialize(void *, char *, int, int), WDS_StartScan(char *),
    WDS_EndScan(char *), WDS_GetApInfoAll(void *), WDS_IsValidSpotInfo(void *),
    WDS_End(char *);
u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
void MI_CpuCopy8(void *, void *, int);
}

/* Offsets from the work, as the code adds them; with the index after them. */
#define WORK_BYTES ((u8 *)gWdsScan.work)
#define INFO_AT(offset) ((WdsApInfo *)(WORK_BYTES + (offset) + 12))
#define START_TICK (gWdsScan.work->startTick)

/* Runs one step of the search for Nintendo hotspots: scans for 3 seconds and
 * takes the strongest with a valid id. Returns 1 while it runs, 2 with the
 * access point found, 3 if there is none or it failed. */
extern "C" int DWC_AC_ProcessGetWDSInfo() {
  int i;
  u16 best;
  int result;
  int offset;
  if (!gWdsScan.wds || !gWdsScan.work)
    return 3;
  result = 1;
  switch (gWdsScan.step) {
  case WDS_SCAN_INITIALIZE:
    gWdsScan.step = WDS_SCAN_INITIALIZE + 1;
    if (WDS_Initialize(gWdsScan.wds, WDS_Initialize_CB, 0, gWdsScan.work->dmaNo))
      gWdsScan.step = WDS_SCAN_FAILED;
    break;
  case WDS_SCAN_START:
    gWdsScan.step = WDS_SCAN_START + 1;
    if (!WDS_StartScan(WDS_StartScan_CB)) {
      if (!START_TICK)
        START_TICK = OS_GetTick();
    } else
      gWdsScan.step = WDS_SCAN_ABORT;
    break;
  case WDS_SCAN_CHECK:
    if (UnsignedLongLongDivide((OS_GetTick() - START_TICK) << 6, DWC_TICKS_PER_MS) < 3000)
      gWdsScan.step = WDS_SCAN_START;
    else
      gWdsScan.step = WDS_SCAN_END_SCAN;
    break;
  case WDS_SCAN_END_SCAN:
    gWdsScan.step = WDS_SCAN_END_SCAN + 1;
    if (WDS_EndScan(WDS_EndScan_CB))
      gWdsScan.step = WDS_SCAN_ABORT;
    break;
  case WDS_SCAN_READ: {
    if (WDS_GetApInfoAll(gWdsScan.work->info))
      gWdsScan.step = WDS_SCAN_ABORT;
    i = 0;
    best = 0;
    gWdsScan.work->best = -1;
    for (; i < 16; i++) {
      offset = i * (int)sizeof(WdsApInfo);
      if (INFO_AT(offset)->valid &&
          ((WORK_BYTES + offset)[0x78] & 2) &&         /* .flags */
          (WORK_BYTES + offset)[0x77] <= 3 &&          /* .wepMode */
          WDS_IsValidSpotInfo(gWdsScan.work->info[0].spotInfo + offset) &&
          INFO_AT(offset)->rssi >= best) {
        gWdsScan.work->best = i;
        best = INFO_AT(offset)->rssi;
      }
    }
    gWdsScan.step = WDS_SCAN_ENDING;
    if (WDS_End(WDS_End_CB))
      gWdsScan.step = WDS_SCAN_FAILED;
    break;
  }
  case WDS_SCAN_DONE:
    if (gWdsScan.work->best < 0) {
      gWdsScan.step = WDS_SCAN_FAILED;
      break;
    }
    MI_CpuCopy8(gWdsScan.work->info[0].ssid + gWdsScan.work->best * sizeof(WdsApInfo),
                    gWdsScan.work->out->ssid, 32);
    MI_CpuCopy8(gWdsScan.work->info[0].wepKey + gWdsScan.work->best * sizeof(WdsApInfo),
                    gWdsScan.work->out->wepKey, 32);
    gWdsScan.work->out->wepMode =
        (WORK_BYTES + gWdsScan.work->best * sizeof(WdsApInfo))[0x77];
    MI_CpuCopy8(gWdsScan.work->info[0].spotInfo + gWdsScan.work->best * sizeof(WdsApInfo),
                    gWdsScan.work->out->spotInfo, 10);
    result = 2;
    break;
  case WDS_SCAN_ABORT:
    gWdsScan.step = WDS_SCAN_ENDING;
    if (WDS_End(WDS_Error_End_CB))
      gWdsScan.step = WDS_SCAN_FAILED;
    break;
  case WDS_SCAN_FAILED:
    result = 3;
    break;
  }
  return result;
}
