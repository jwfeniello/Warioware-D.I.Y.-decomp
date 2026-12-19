/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Create ov030_022111c0_usa_DWC_Http_Create
#define str_ALLOC_http_lowrecvbuf target_0224f4b8
#define str_ALLOC_http_lowsendbuf target_0224f4d0
#define MI_CpuFill8 target_0209561c
#define DWCi_Http_AllocBuffer target_02211d64
#define DWCi_Http_SetHostinfo target_02211ea4
#define DWCi_Http_WriteBasicHeader target_02211a28
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" char str_ALLOC_http_lowrecvbuf[], str_ALLOC_http_lowsendbuf[];
extern "C" void MI_CpuFill8(void *, int, unsigned);
extern "C" int DWCi_Http_AllocBuffer(HttpWork *, HttpBuffer *, int),
    DWCi_Http_SetHostinfo(HttpWork *, const char *), DWCi_Http_WriteBasicHeader(HttpWork *);

struct ParamWords {            /* copied as words */
  int words[7];
};

/* Prepares an HTTP request for a URL: its buffers, the host and the first
 * lines. Returns 0 or an error. */
extern "C" int DWC_Http_Create(HttpWork *http, HttpParam *param) {
  DwcAlloc alloc = param->alloc;
  MI_CpuFill8(http, 0, sizeof(HttpWork));
  http->contentLength = -1;
  http->received = -1;
  *(ParamWords *)&http->param = *(ParamWords *)param;
  if (!(http->lowRecvBuffer = (char *)alloc(str_ALLOC_http_lowrecvbuf, HTTP_LOW_RECV_SIZE))) {
    http->error = HTTP_ERROR_MEMORY;
    return HTTP_ERROR_MEMORY;
  }
  if (!(http->lowSendBuffer = (char *)alloc(str_ALLOC_http_lowsendbuf, HTTP_LOW_SEND_SIZE))) {
    http->error = HTTP_ERROR_MEMORY;
    return HTTP_ERROR_MEMORY;
  }
  if (!DWCi_Http_AllocBuffer(http, &http->response, http->param.responseSize)) {
    http->error = HTTP_ERROR_MEMORY;
    return HTTP_ERROR_MEMORY;
  }
  if (!DWCi_Http_SetHostinfo(http, param->url)) {
    http->error = HTTP_ERROR_MEMORY;
    return HTTP_ERROR_MEMORY;
  }
  if (!(http->error = DWCi_Http_WriteBasicHeader(http)))
    http->ready = 255;
  return http->error;
}
