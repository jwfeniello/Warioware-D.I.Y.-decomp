/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_StartupGetWDSInfo ov030_0220f8b0_usa_typed_bounded
#define DWC_Auth_GetResult ov030_022100c0_usa_typed_bounded
#define DWC_Auth_GetError ov030_02210074_usa_typed_bounded
#define DWC_Auth_Join ov030_02210044_usa_typed_bounded
#define gDwcAuth target_02252744
#define gWdsScan target_02252738
#define DWC_Alloc target_02215bc8
#define MI_CpuFill8 target_0209561c
#define OS_JoinThread target_020933e0
#define WDS_GetWorkAreaSize target_0220f58c
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern int OS_JoinThread();
extern int WDS_GetWorkAreaSize();
extern WdsScan gWdsScan;
extern DwcAuth gDwcAuth;
extern void *DWC_Alloc();
extern void OS_LockMutex();
extern void OS_UnlockMutex();
extern void MI_CpuFill8();
extern void MI_CpuCopy8();

/* Prepares the search for a Nintendo hotspot whose beacon carries its data;
 * DWC_AC_ProcessGetWDSInfo runs it and fills in the result. */
int DWC_AC_StartupGetWDSInfo(WdsFoundAp *out, int dmaNo)
{
  unsigned int size;

  size = WDS_GetWorkAreaSize();
  gWdsScan.wds = DWC_Alloc(1, size);
  gWdsScan.work = DWC_Alloc(1, sizeof(WdsScanWork));
  MI_CpuFill8(gWdsScan.work, 0, sizeof(WdsScanWork));
  gWdsScan.work->out = out;
  gWdsScan.work->dmaNo = dmaNo;
  gWdsScan.step = WDS_SCAN_INITIALIZE;
  return 1;
}

/* Copies the server's answer. An error (code 20100 and up, or one that is
 * no server code) is made negative. */
int DWC_Auth_GetResult(AuthResult *out)
{
  int code;
  int result;

  if ( gDwcAuth.work == 0 )
    MI_CpuFill8(out, 0, sizeof(AuthResult));
  MI_CpuCopy8(&gDwcAuth.work->result, out, sizeof(AuthResult));
  if ( out->code < 20000 || out->code >= 30000 )
    out->code = 20998;
  code = out->code;
  result = 20100;
  if ( out->code >= 20100 )
  {
    out->code = -code;
    return -code;
  }
  return result;
}

/* 0 while the authentication runs, 21 when it succeeded, 22 without one. */
int DWC_Auth_GetError(void)
{
  int error;

  if ( gDwcAuth.work == 0 )
    return 22;
  OS_LockMutex(gDwcAuth.work->mutex);
  error = gDwcAuth.work->error;
  OS_UnlockMutex(gDwcAuth.work->mutex);
  return error;
}

/* Waits for the authentication's thread to end. */
int DWC_Auth_Join(void)
{
  int threadId;

  threadId = THREAD_ID(gDwcAuth.work->thread);
  if ( threadId != 0 )
    return OS_JoinThread(gDwcAuth.work->thread);
  return threadId;
}
