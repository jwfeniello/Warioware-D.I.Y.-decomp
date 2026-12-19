/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Destroy ov030_02211974_usa_ghidra
#define DWCi_Http_FreeBuffer target_02211dbc
#define str_FREE_http_lowrecvbuf target_0224f530
#define str_FREE_http_lowsendbuf target_0224f548
#define MI_CpuFill8 target_0209561c
#define DWCi_Http_DestroyResult target_022124d8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern char str_FREE_http_lowrecvbuf[];
extern char str_FREE_http_lowsendbuf[];
extern void MI_CpuFill8();
extern void DWCi_Http_FreeBuffer();
extern void DWCi_Http_DestroyResult();

/* Frees everything of a request (not the HttpWork itself) and clears it. */
void DWC_Http_Destroy(HttpWork *http)
{
  DwcFree release;

  release = http->param.release;
  if (http == 0) {
    return;
  }
  DWCi_Http_DestroyResult(http,http->results,0x20);
  DWCi_Http_FreeBuffer(http,&http->response);
  DWCi_Http_FreeBuffer(http,&http->request);
  if (http->lowRecvBuffer != 0) {
    release(str_FREE_http_lowrecvbuf,http->lowRecvBuffer,0);
    http->lowRecvBuffer = 0;
  }
  if (http->lowSendBuffer != 0) {
    release(str_FREE_http_lowsendbuf,http->lowSendBuffer,0);
    http->lowSendBuffer = 0;
  }
  MI_CpuFill8(http,0,sizeof(HttpWork));
  return;
}
